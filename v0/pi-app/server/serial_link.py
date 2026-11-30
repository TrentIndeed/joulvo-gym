"""Correlated, bounded NDJSON link. No automatic reconnect or automatic arm."""
import json
import math
import threading
import time
from .model import ApiError


class SerialLink:
    def __init__(self, port=None, *, stream=None):
        if stream is None:
            try:
                import serial
            except ImportError as exc:
                raise RuntimeError('Serial transport requires: pip install -r server/requirements.txt') from exc
            stream = serial.Serial(port, 115200, timeout=.05, write_timeout=.2)
            # The Teensy drops its port for a moment after it opens, and the first line can be half a line: wait, then start at a line end.
            time.sleep(.3)
            stream.reset_input_buffer()
            end = time.monotonic()+1.5
            while time.monotonic() < end and stream.read(1) not in (b'\n',):
                pass
        self.stream = stream
        self.lock = threading.Lock()
        self.write_lock = threading.Lock()
        self.sequence = 0
        self.pending = {}
        self.latest = None
        self.last_rx = 0.
        self.hardware_enabled = False
        self.advanced = dict(core=0,modeMask=0,maxPowerW=0)
        self.closed = False
        self.error = None
        self.thread = threading.Thread(target=self._read, daemon=True)
        self.thread.start()

    def _fail(self, reason):
        with self.lock:
            self.error = reason
            for event, result in self.pending.values():
                result.update(ok=False, error=reason)
                event.set()

    def _read(self):
        buffer = bytearray()
        try:
            while not self.closed:
                data = self.stream.read(256)
                for byte in data:
                    if byte == 10:
                        if buffer:
                            self._line(bytes(buffer))
                        buffer.clear()
                    else:
                        buffer.append(byte)
                        maximum=4096 if self.advanced['core']==2 else 1024
                        if len(buffer) > maximum:
                            raise ValueError('Serial frame exceeds negotiated bound')
        except Exception as exc:
            if not self.closed:
                self._fail(f'Serial receive failed: {type(exc).__name__}')

    def _line(self, line):
        try:
            msg = json.loads(line, parse_constant=lambda _: (_ for _ in ()).throw(ValueError()))
            if not isinstance(msg, dict) or msg.get('v') != 1:
                raise ValueError('Unsupported serial protocol')
            kind = msg.get('type')
            with self.lock:
                if kind == 'ack':
                    seq = msg.get('seq')
                    if type(seq) is not int or type(msg.get('ok')) is not bool:
                        raise ValueError('Invalid acknowledgment')
                    pending = self.pending.get(seq)
                    if pending:
                        event, result = pending
                        result.update(msg)
                        event.set()
                elif kind == 'hello':
                    self.hardware_enabled = msg.get('hardwareEnabled') is True
                    core=msg.get('advancedCore',0);mask=msg.get('advancedModeMask',0);power=msg.get('advancedMaxPowerW',0)
                    if type(core) is not int or core not in {0,2} or type(mask) is not int or not 0<=mask<=511:
                        raise ValueError('Invalid advanced capability')
                    if isinstance(power,bool) or not isinstance(power,(int,float)) or not math.isfinite(power) or not 0<=power<=100000:
                        raise ValueError('Invalid advanced power limit')
                    self.advanced=dict(core=core,modeMask=mask,maxPowerW=power)
                elif kind == 'telemetry':
                    if msg.get('state') not in {'disarmed', 'arming', 'running', 'fault'}:
                        raise ValueError('Invalid state')
                    if type(msg.get('hardwareEnabled')) is not bool:
                        raise ValueError('Invalid hardware status')
                    if msg.get('fault') is not None and not isinstance(msg['fault'], str):
                        raise ValueError('Invalid fault description')
                    limit = msg.get('maxForceLb')
                    if limit is not None and (isinstance(limit, bool) or not isinstance(limit, (int, float)) or not math.isfinite(limit) or not 0 <= limit <= 100):
                        raise ValueError('Invalid hardware force limit')
                    if msg['hardwareEnabled'] and (limit is None or limit <= 0):
                        raise ValueError('Missing commissioned hardware limit')
                    for name in ('positionM', 'velocityMps', 'forceLb', 'reps', 'averageRepM', 'peakVelocityMps', 'time'):
                        value = msg.get(name)
                        if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value):
                            raise ValueError('Invalid telemetry')
                    for name in ('busVoltage', 'motorTempC', 'fetTempC'):
                        value = msg.get(name)
                        if value is not None and (isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value)):
                            raise ValueError('Invalid environmental telemetry')
                    if msg['reps'] < 0 or int(msg['reps']) != msg['reps']:
                        raise ValueError('Invalid repetition count')
                    if 'advancedMode' in msg:
                        if msg['advancedMode'] not in {'weight','band','damper','isokinetic','isometric','custom','row','ski','sled'}:
                            raise ValueError('Invalid advanced mode')
                        if msg.get('advancedState') not in {'idle','waiting','active','assisted','slip','complete','fault','lane-recovery'}:
                            raise ValueError('Invalid advanced state')
                        if type(msg.get('advancedComplete')) is not bool:raise ValueError('Invalid completion status')
                        if msg.get('advancedReason') is not None and not isinstance(msg['advancedReason'],str):raise ValueError('Invalid advanced reason')
                        for key in ['advancedReps','advancedDistanceM','advancedElapsedS','advancedRomM','advancedPowerW','advancedPositiveWorkJ','advancedNegativeWorkJ','advancedSledLane','advancedLaneRecoveryS']:
                            value=msg.get(key,0)
                            if isinstance(value,bool) or not isinstance(value,(int,float)) or not math.isfinite(value):raise ValueError('Invalid advanced telemetry')
                        if msg.get('advancedReps',0)<0 or int(msg.get('advancedReps',0))!=msg.get('advancedReps',0):raise ValueError('Invalid advanced reps')
                    self.hardware_enabled = msg.get('hardwareEnabled') is True
                    self.latest = msg
                    self.last_rx = time.monotonic()
                else:
                    raise ValueError('Unknown serial message')
        except (ValueError, TypeError, UnicodeError):
            self._fail('Malformed serial response')

    def request(self, op, timeout=.35, **fields):
        with self.write_lock:
            with self.lock:
                if self.error or self.closed:
                    raise ApiError(self.error or 'Serial link closed', 503)
                self.sequence += 1
                if self.sequence > 0xffffffff:
                    raise ApiError('Serial sequence exhausted; restart while disarmed', 503)
                seq = self.sequence
                event, result = threading.Event(), {}
                self.pending[seq] = (event, result)
            try:
                frame = json.dumps(dict(v=1, seq=seq, op=op, **fields), allow_nan=False, separators=(',', ':')).encode() + b'\n'
                maximum=4096 if op=='configure_v2' and self.advanced['core']==2 else 1024
                if len(frame) > maximum:
                    raise ApiError('Serial command too large')
                self.stream.write(frame)
                if not event.wait(timeout):
                    # A late or lost heartbeat reply alone does not end the link (Nov 27, 2026: it cut the pull mid-set); the service
                    # trips only when no heartbeat gets through for 0.6 s, and the trainer stops by itself after 0.75 s without one.
                    if op != 'heartbeat':
                        self._fail('Serial acknowledgment timeout')
                    raise ApiError('Serial acknowledgment timeout', 503)
                if not result.get('ok'):
                    raise ApiError(str(result.get('error') or 'Controller rejected command'), 409)
                return result
            except (OSError, ValueError) as exc:
                self._fail('Serial transmit failed')
                raise ApiError('Serial transmit failed', 503) from exc
            finally:
                with self.lock:
                    self.pending.pop(seq, None)

    def snapshot(self):
        with self.lock:
            return dict(self.latest) if self.latest else None, self.last_rx, self.error

    def capabilities(self):
        with self.lock:
            return dict(self.advanced)

    def close(self):
        self.closed = True
        self._fail('Serial link closed')
        self.stream.close()
        self.thread.join(timeout=1)
