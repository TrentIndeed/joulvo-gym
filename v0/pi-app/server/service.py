"""Single-owner controller service. The MCU remains the real-time safety boundary."""
import copy
import datetime
import math
import threading
import time
import uuid
from .model import ApiError, DEFAULT_PROFILE, Simulation, ZERO_FIRST, empty_telemetry, plan, profile
from .training_v2 import TrainingV2


# The test limit (owner, Nov 22: "The app can have an off switch for the 3 lb test."; Nov 24: "make a 10 lb limit in the app"). On by
# default and on a fresh install; turning it off needs this confirmation and a disarmed trainer. It lifts only this service's cap: a
# trainer's firmware keeps advertising and enforcing its own limit, and this service never exceeds what the controller advertises.
# The stored key and the confirmation keep their old names.
TEST_LIMIT_LB = 20.   # 20 since Nov 26, 2026 (owner: "all software limits up to 20 lb")
APP_MAX_LB = 200.           # the app's normal maximum (200 lb since Nov 23, 2026): the profile's targetLb range (model.profile) and training_v2.MAX_FORCE
TEST_LIMIT_KEY = 'testLimit3lb'
TEST_LIMIT_CONFIRM = 'turn-off-3lb-test-limit'


def utcnow():
    return datetime.datetime.now(datetime.timezone.utc).isoformat()


# Firmware Find zero faults in plain words. Each one ends Find zero without a zero.
FAULT_TEXT = {
    'home_timeout': 'Find zero ran out of time before the carabiner stopped at the exit. Check the cable path, then clear and Find zero again.',
    'home_travel_limit': 'Find zero reeled in its full travel without stopping. Bring the carabiner within half a metre of the exit, then clear and Find zero again.',
    'home_no_motion': 'Find zero: the cable did not reel in. If the carabiner is already at the exit, pull out about 10 cm, then reset and Find zero again.',
    'home_wrong_direction': 'Find zero: the cable moved out instead of in. Check the payout direction before using the motor again.',
    'home_overspeed': 'Find zero: the cable moved faster than the Find zero speed cap. Keep hands off the cable, then reset and Find zero again.',
    'reference_required': ZERO_FIRST,
    'overspeed': 'The rope moved faster than the speed limit, so the pull was cut. Clear it, then Find zero again.',
    'travel_limit': 'The rope went past the travel limit, or inside the zero. Clear it, then Find zero again.',
    'host_timeout': 'The trainer lost the screen, so the pull was cut. Clear it, then Find zero again.',
    'stale_can': 'The motor drive stopped answering. Is pack B plugged in? Then clear it and Find zero again.',
    'drive_fault': 'The motor drive reports an error. Clear it; if it comes back, stop.',
    'drive_disarmed': 'The motor drive switched itself off. Clear it, then Find zero again.',
    'drive_watchdog': "The motor drive's own cut-off is not set up.",
    'arm_timeout': 'The motor drive did not start in time. Clear it and try again.',
    'bus_voltage': 'The battery voltage is outside its limits.',
    'temperature': 'The motor drive is too warm. Let it cool down.',
    'moving_at_arm': 'The rope was moving at Start. Hold it still and start again.',
}


class Service:
    def __init__(self, store, link=None, clock=time.monotonic):
        self.store, self.link, self.clock = store, link, clock
        self.lock = threading.RLock()
        self.transport = 'serial' if link else 'simulation'
        self.profile = dict(DEFAULT_PROFILE)
        self.sim = Simulation()
        self.telemetry = empty_telemetry()
        self.state, self.fault = 'disarmed', None
        self.owner = None
        self.session_owner = None
        self.lease_until = 0.
        self.last_tick = clock()
        self.last_heartbeat = 0.
        self.state_fence = 0.
        self.session = None
        self.elapsed, self.work = 0., 0.
        self.running = True
        self.thread = None
        self.connected = not link
        self.hardware_enabled = False
        self.test_limit = store.get_setting(TEST_LIMIT_KEY, True) is not False if hasattr(store, 'get_setting') else True
        self.max_force = self.limit_lb() if not link else 0.
        self.homing = False
        self.training = TrainingV2(self)
        if link:
            try:
                link.request('hello')
            except ApiError as exc:
                self.fault, self.state = str(exc), 'fault'

    def start_thread(self):
        self.thread = threading.Thread(target=self._loop, daemon=True)
        self.thread.start()

    def _loop(self):
        while self.running:
            try:
                self.tick()
            except Exception:
                with self.lock:
                    self._trip('Control service error')
            time.sleep(.02)

    def _send(self, op, **fields):
        if self.link:
            result = self.link.request(op, **fields)
            if op in {'arm', 'home', 'stop', 'reset', 'zero'}:
                # CAN/USB telemetry queued before this acknowledgment describes
                # the previous state. Only a newer sample can contradict it.
                self.state_fence = time.monotonic()
            return result

    def _halt(self):
        self.homing = False
        self.owner = None
        self.lease_until = 0.
        self.sim.stop()
        if not self.link:
            self.telemetry.update(forceLb=0., velocityMps=0.)
        try:
            self._send('stop')
        except ApiError as exc:
            self.state, self.fault = 'fault', str(exc)
            return False
        return True

    def _trip(self, reason):
        if self.training.state in {'running','arming'}:
            self.training.stop(reason)
        self._halt()
        self.sim.referenced = False  # as on the MCU, a fault clears the zero
        self.state, self.fault = 'fault', reason

    def zeroed(self):
        """True only when a fresh controller sample (or the simulator) reports a zero."""
        if not self.link:
            return self.sim.referenced
        if not hasattr(self.link, 'snapshot'):
            return False
        sample, received, error = self.link.snapshot()
        return bool(sample) and not error and time.monotonic()-received <= .5 and sample.get('referenced') is True

    def setup_status(self):
        # `fault` is this service's latched fault (for example a Find zero fault), so the
        # v2 studio, whose own state does not carry it, can show it and offer a reset.
        fault = self.fault if self.state == 'fault' else None
        if not self.link:
            return dict(referenced=self.sim.referenced, homing=self.sim.homing, homingEnabled=True,
                        homeTravelM=self.sim.home_travel, feedbackFresh=True, fault=fault)
        sample, received, error = self.link.snapshot() if hasattr(self.link, 'snapshot') else (None, 0, None)
        status = {k: (sample or {}).get(k) for k in ['homing', 'homingEnabled', 'homeTravelM', 'homeNoTravel', 'homeForceLb', 'motorTorqueNm', 'encoderFresh']}
        status['referenced'] = self.zeroed()
        status['feedbackFresh'] = bool(sample) and not error and time.monotonic()-received <= .25
        status['fault'] = fault
        return status

    def tick(self):
        with self.lock:
            now = self.clock()
            dt = max(0., min(.1, now-self.last_tick))
            self.last_tick = now
            self.training.tick(dt)
            if self.link and self.training.run:
                # The v2 orchestrator owns and checks this physical session.
                return
            active = self.state in {'running', 'arming'}
            if active and now >= self.lease_until:
                self._trip('Control connection expired; start again explicitly')
                active = False
            if self.link:
                sample, received, error = self.link.snapshot()
                self.connected = bool(sample) and not error and time.monotonic()-received <= .5
                if error or (active and not self.connected):
                    if self.state != 'fault':
                        self._trip(error or 'Controller telemetry expired')
                    return
                if sample and self.connected:
                    self.hardware_enabled = sample.get('hardwareEnabled') is True
                    self.max_force = min(self.limit_lb(), sample.get('maxForceLb') or 0.)
                    self.telemetry = {k: sample.get(k) for k in empty_telemetry()}
                    reported = sample['state'] if received > self.state_fence else None
                    if reported == 'fault':
                        if self.state != 'fault':
                            code = sample.get('fault')
                            self._trip(FAULT_TEXT.get(code, code) or 'Controller fault')
                        return
                    # A device can stop itself, but it cannot start this service's session.
                    if active and reported == 'running':
                        self.state = 'running'
                    elif active and reported == 'disarmed':
                        self.state = 'disarmed'
                        self.owner = None
                        self.homing = False
                    elif reported in {'running', 'arming'} and self.state not in {'running', 'arming'}:
                        self._trip('Controller active without a control lease')
                        return
                if self.state in {'running', 'arming'} and now-self.last_heartbeat >= .2:
                    try:
                        self._send('heartbeat')
                        self.last_heartbeat = now
                    except ApiError as exc:
                        # One late reply is tolerated; no heartbeat through for 0.6 s trips (the trainer's own limit is 0.75 s).
                        if 'acknowledgment timeout' not in str(exc) or self.clock()-self.last_heartbeat >= .6:
                            self._trip(str(exc))
                            return
            elif self.state == 'running' and self.homing:
                self.telemetry = self.sim.home_step(dt, self.max_force)
                if self.sim.referenced:
                    # Zero set at the exit: zero force, idle, release the lease.
                    self.homing, self.owner, self.lease_until, self.state = False, None, 0., 'disarmed'
            elif self.state == 'running':
                self.telemetry = self.sim.step(dt, self.profile)
                self.telemetry['forceLb']=min(self.max_force,self.telemetry['forceLb'])
            if self.state == 'running' and not self.homing:
                self.elapsed += dt
                self.work += max(0., self.telemetry['forceLb'] * 4.4482216152605 * self.telemetry['velocityMps']) * dt
                if self.profile['repTarget'] and self.telemetry['reps'] >= self.profile['repTarget']:
                    if self._halt():
                        self.state = 'disarmed'

    def snapshot(self):
        with self.lock:
            return copy.deepcopy(dict(protocol=1, transport=self.transport, connected=self.connected,
                 setup=self.setup_status(),
                 state=self.state, fault=self.fault, profile=self.profile, telemetry=self.telemetry,
                 forceSource='torque-estimate' if self.link else 'simulated',
                 session=dict(elapsedSeconds=self.elapsed, workJ=self.work),
                 limits=dict(maxForceLb=self.max_force, hardwareEnabled=self.hardware_enabled, testLimit=self.test_limit,
                             testLimitLb=TEST_LIMIT_LB, appMaxLb=APP_MAX_LB), owner=self.owner))

    def limit_lb(self):
        """This service's own cap: the test limit while it is on, the app's normal maximum when it is off."""
        return TEST_LIMIT_LB if self.test_limit else APP_MAX_LB

    def set_test_limit(self, raw):
        """On: {"on": true}. Off: {"on": false, "confirm": "turn-off-3lb-test-limit"}. Only between sets. Stored until changed."""
        if not isinstance(raw, dict) or not set(raw) <= {'on', 'confirm'} or not isinstance(raw.get('on'), bool):
            raise ApiError('Provide on: true or false')
        on = raw['on']
        if not on and raw.get('confirm') != TEST_LIMIT_CONFIRM:
            raise ApiError(f'Confirm turning off the {TEST_LIMIT_LB:g} lb test limit', 409)
        with self.lock:
            if self.state != 'disarmed' or self.session or self.training.state != 'disarmed' or self.training.run:
                raise ApiError(f'Finish the set and disarm before changing the {TEST_LIMIT_LB:g} lb test limit', 409)
            self.store.set_setting(TEST_LIMIT_KEY, on)
            self.test_limit = on
            # In simulation the cap is the service's own; on a trainer the next sample sets min(cap, advertised).
            self.max_force = self.limit_lb() if not self.link else min(self.max_force, self.limit_lb())
        return self.snapshot()

    def set_home_force(self, raw):
        """Developer setting (owner, Nov 26, 2026): Find zero's pull, {"lb": 1 to 20}. Only while stopped. The trainer's program checks it
        again (never over its force limit or the drive's torque limit) and forgets it at every restart (back to its own default)."""
        lb = raw.get('lb') if isinstance(raw, dict) and set(raw) == {'lb'} else None
        if isinstance(lb, bool) or not isinstance(lb, (int, float)) or not math.isfinite(lb) or not 1 <= lb <= 20:
            raise ApiError('Provide lb from 1 to 20')
        with self.lock:
            if not self.link:
                raise ApiError('The Find zero pull is set on the trainer only', 409)
            if self.state != 'disarmed' or self.homing:
                raise ApiError('Stop first, then change the Find zero pull', 409)
            self._send('home_force', lb=float(lb))
            return self.snapshot()

    def set_profile(self, raw):
        value = profile(raw)
        with self.lock:
            if self.state != 'disarmed':
                raise ApiError('Stop before changing resistance', 409)
            # A paused set may change its resistance and curve, as a running one can (adjust); not its travel or rep target.
            if self.session and any(value[k] != self.profile[k] for k in ('travelM', 'repTarget')):
                raise ApiError('Finish the current set before changing its travel or rep target', 409)
            if self.training.state!='disarmed' or self.training.run:
                raise ApiError('Finish advanced training before changing legacy controls',409)
            if value['targetLb']>self.limit_lb():raise ApiError(f'The test limit is {TEST_LIMIT_LB:g} lb' if self.test_limit else f'Resistance is at most {APP_MAX_LB:g} lb',409)
            self._send('configure', profile=value)
            self.profile = value
            return self.snapshot()

    def adjust(self, raw):
        """Resistance or curve changed on the screen during a set (owner, Nov 24). Only the screen that runs the set; the controller ramps to it."""
        if not isinstance(raw, dict) or set(raw) != {'clientId', 'profile'}:
            raise ApiError('Provide clientId and profile')
        client, value = self.client(raw), profile(raw['profile'])
        with self.lock:
            if self.owner != client or self.state != 'running' or self.homing:
                raise ApiError('Start the set on this screen before changing it live', 409)
            if any(value[k] != self.profile[k] for k in ('travelM', 'repTarget')):
                raise ApiError('Travel and rep target stay the same during a set', 409)
            if value['targetLb'] > min(self.max_force, self.limit_lb()):
                raise ApiError(f'Resistance is at most {min(self.max_force, self.limit_lb()):g} lb', 409)
            self._send('adjust', profile=value)
            self.profile = value
            return self.snapshot()

    @staticmethod
    def client(raw):
        client = raw.get('clientId')
        if not isinstance(client, str) or not 1 <= len(client) <= 128:
            raise ApiError('clientId must contain 1–128 characters')
        return client

    def command(self, raw):
        if not isinstance(raw, dict) or set(raw) != {'action', 'clientId'}:
            raise ApiError('Provide action and clientId')
        client = self.client(raw)
        action = raw['action']
        with self.lock:
            now = self.clock()
            if action == 'start':
                if self.training.state != 'disarmed' or self.training.run:
                    raise ApiError('Finish advanced training before starting a legacy set', 409)
                if self.state != 'disarmed':
                    raise ApiError('Controller must be disarmed before starting', 409)
                if self.session_owner and self.session_owner != client:
                    raise ApiError('Another client owns the unfinished set', 409)
                if not self.connected:
                    raise ApiError('Controller disconnected', 503)
                if self.link and not self.hardware_enabled:
                    raise ApiError('Hardware commissioning is incomplete', 409)
                if not self.zeroed():
                    raise ApiError(ZERO_FIRST, 409)
                if self.profile['targetLb']>self.max_force:raise ApiError('Profile exceeds initial test ceiling',409)
                self._send('configure', profile=self.profile)
                try:
                    self._send('arm')
                except ApiError:
                    self._trip('Controller refused to arm')
                    raise
                if not self.session:
                    self.session = dict(id=str(uuid.uuid4()), startedAt=utcnow())
                self.owner = self.session_owner = client
                self.lease_until = now+1.5
                self.last_heartbeat = now
                self.state = 'arming' if self.link else 'running'
                self.last_tick = now
            elif action == 'home':
                # Find zero: started only by an explicit request, never by opening a page.
                if self.state!='disarmed' or self.session or self.training.state!='disarmed' or self.training.run:
                    raise ApiError('Finish all sets and disarm before Find zero',409)
                if self.link:
                    sample,received,error=self.link.snapshot()
                    if error or not sample or time.monotonic()-received>.25 or sample.get('homingEnabled') is not True:
                        raise ApiError('Find zero is not commissioned on this trainer, or its feedback is stale',409)
                    try:self._send('home')
                    except ApiError:
                        self._trip('Controller refused Find zero');raise
                    self.state='arming'
                else:
                    self.sim.begin_home();self.telemetry=dict(self.sim.telemetry);self.state='running';self.last_tick=now
                self.homing=True;self.owner=client;self.lease_until=now+1.5;self.last_heartbeat=now
            elif action == 'keepalive':
                if self.owner != client or self.state not in {'running', 'arming'}:
                    raise ApiError('This client does not hold the control lease', 409)
                if now >= self.lease_until:
                    self._trip('Control connection expired; start again explicitly')
                    raise ApiError('Control lease expired', 409)
                self.lease_until = now+1.5
            elif action == 'stop':
                self.training.stop()
                faulted = self.state == 'fault'
                if self._halt() and not faulted:
                    self.state = 'disarmed'
            elif action == 'reset':
                if self.state not in {'disarmed', 'fault'}:
                    raise ApiError('Stop before resetting', 409)
                if self.session_owner and self.session_owner != client:
                    raise ApiError('Another client owns the unfinished set', 409)
                self._send('reset')
                self.state, self.fault = 'disarmed', None
                self._clear_session()
            elif action == 'zero':
                # There is no manual zero and no reference button.
                raise ApiError('There is no manual zero. '+ZERO_FIRST, 409)
            else:
                raise ApiError('Unknown command')
            return self.snapshot()

    def _clear_session(self):
        self.session = self.owner = self.session_owner = None
        self.elapsed = self.work = 0.
        self.sim.reset()
        if not self.link:
            self.telemetry = empty_telemetry()

    def finish(self, raw):
        if not isinstance(raw, dict) or set(raw) != {'clientId'}:
            raise ApiError('Provide clientId')
        client = self.client(raw)
        with self.lock:
            if self.session_owner and self.session_owner != client:
                raise ApiError('Another client owns the unfinished set', 409)
            saved = None
            was_fault = self.state == 'fault'
            stopped = self._halt()
            if self.session:
                saved = dict(**self.session, finishedAt=utcnow(), durationSeconds=self.elapsed,
                    reps=self.telemetry['reps'], profile=dict(self.profile), workJ=self.work,
                    peakVelocityMps=self.telemetry['peakVelocityMps'], averageRepM=self.telemetry['averageRepM'],
                    transport=self.transport, forceSource='torque-estimate' if self.link else 'simulated')
                self.store.save_session(saved)
            # Failed device reset must not clear the saved record or imply fault recovery.
            if stopped and not was_fault:
                try:
                    self._send('reset')
                    self.state = 'disarmed'
                except ApiError as exc:
                    self.state, self.fault = 'fault', str(exc)
            self._clear_session()
            return {'saved': saved, 'state': self.snapshot()}

    def get_history(self):
        with self.lock:
            return self.store.history()

    def get_plan(self):
        with self.lock:
            return self.store.get_plan()

    def set_plan(self, raw):
        value = plan(raw)
        with self.lock:
            self.store.set_plan(value)
        return value

    def close(self):
        self.running = False
        if self.thread:
            self.thread.join(timeout=2)
        with self.lock:
            self.training.close()
            self._halt()
            if self.link:
                self.link.close()
            self.store.close()
