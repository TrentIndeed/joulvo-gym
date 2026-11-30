import json
import math
import queue
import tempfile
import threading
import time
import unittest
import urllib.error
import urllib.request
from pathlib import Path
from server.http import Server
from server.model import ApiError, DEFAULT_PROFILE, empty_telemetry, force, plan, profile
from server.serial_link import SerialLink
from server.service import Service
from server.store import Store


class Clock:
    def __init__(self): self.value = 100.
    def __call__(self): return self.value
    def advance(self, seconds): self.value += seconds


class ServiceTests(unittest.TestCase):
    def setUp(self):
        self.clock = Clock()
        self.service = Service(Store(':memory:'), clock=self.clock)
        self.find_zero()

    def tearDown(self): self.service.close()

    def command(self, action, client='one'):
        return self.service.command(dict(action=action, clientId=client))

    def find_zero(self):
        # The simulated owner's method: reel in until the stall at the exit sets the zero.
        self.command('home')
        for _ in range(1000):
            if not self.service.homing: break
            self.clock.advance(.02)
            self.command('keepalive')
            self.service.tick()
        self.assertTrue(self.service.zeroed())

    def move(self, seconds):
        for _ in range(round(seconds/.02)):
            self.clock.advance(.02)
            self.command('keepalive')
            self.service.tick()

    def test_idle_has_no_movement_and_no_history(self):
        self.clock.advance(10)
        self.service.tick()
        self.assertEqual(self.service.snapshot()['telemetry']['forceLb'], 0)
        self.assertEqual(self.service.get_history(), {'sessions': []})

    def test_expired_client_latches_fault_and_cannot_reanimate(self):
        self.command('start')
        self.clock.advance(1.6)
        with self.assertRaises(ApiError): self.command('keepalive')
        self.assertEqual(self.service.state, 'fault')
        self.assertEqual(self.service.telemetry['forceLb'], 0)
        with self.assertRaises(ApiError): self.command('start')
        self.command('reset')
        self.assertEqual(self.service.state, 'disarmed')
        self.assertEqual(self.service.telemetry['forceLb'], 0)

    def test_other_client_cannot_own_finish_but_can_stop(self):
        self.command('start')
        for action in ['start', 'keepalive']:
            with self.assertRaises(ApiError): self.command(action, 'two')
        with self.assertRaises(ApiError): self.service.finish({'clientId': 'two'})
        self.command('stop', 'two')
        self.assertEqual(self.service.state, 'disarmed')
        with self.assertRaises(ApiError): self.command('start', 'two')
        self.command('start')

    def test_stop_pause_resume_and_finish_once(self):
        self.command('start')
        self.move(3)
        self.command('stop')
        old = self.service.telemetry['reps']
        self.command('start')
        self.move(3)
        result = self.service.finish({'clientId': 'one'})
        self.assertGreater(result['saved']['reps'], old)
        self.assertGreater(result['saved']['workJ'], 0)
        self.assertEqual(result['saved']['forceSource'], 'simulated')
        self.assertEqual(result['saved']['transport'], 'simulation')
        self.assertEqual(self.service.finish({'clientId': 'one'})['saved'], None)
        self.assertEqual(len(self.service.get_history()['sessions']), 1)
        self.assertEqual(self.service.telemetry['reps'], 0)

    def test_rep_target_stops_and_retains_history_until_finish(self):
        self.service.set_profile(dict(DEFAULT_PROFILE, repTarget=1))
        self.command('start')
        for _ in range(140):
            self.clock.advance(.02)
            if self.service.state == 'running': self.command('keepalive')
            self.service.tick()
        self.assertEqual(self.service.state, 'disarmed')
        self.assertEqual(self.service.telemetry['reps'], 1)
        self.assertEqual(self.service.telemetry['forceLb'], 0)
        self.assertEqual(self.service.finish({'clientId': 'one'})['saved']['reps'], 1)

    def test_no_travel_or_target_change_mid_set(self):
        # Since Nov 24, 2026 a set may change its resistance and curve (adjust while running, the profile while paused; test_adjust.py).
        self.command('start')
        with self.assertRaises(ApiError): self.service.set_profile(DEFAULT_PROFILE)
        self.command('stop')
        with self.assertRaises(ApiError): self.service.set_profile(dict(DEFAULT_PROFILE, travelM=1.))
        with self.assertRaises(ApiError): self.service.set_profile(dict(DEFAULT_PROFILE, repTarget=12))
        self.service.finish({'clientId': 'one'})
        self.service.set_profile(dict(DEFAULT_PROFILE, targetLb=2.5))
        self.assertEqual(self.service.profile['targetLb'], 2.5)

    def test_validation_rejects_nan_boolean_missing_extra(self):
        for value in [math.nan, math.inf, True, '20', -1, 201]:
            with self.assertRaises(ApiError): profile(dict(DEFAULT_PROFILE, targetLb=value))
        with self.assertRaises(ApiError): profile(dict(DEFAULT_PROFILE, unexpected=1))
        with self.assertRaises(ApiError): profile({'mode': 'standard'})
        with self.assertRaises(ApiError): profile(dict(DEFAULT_PROFILE, mode=[]))
        with self.assertRaises(ApiError): plan({'exercises': [{'name': 'X'}]})

    def test_source_profile_math(self):
        p = dict(DEFAULT_PROFILE, targetLb=40, intensityPercent=25, travelM=1)
        self.assertEqual(force(dict(p, mode='chain'), 1, 1), 50)
        self.assertEqual(force(dict(p, mode='reverse-chain'), 0, 1), 50)
        self.assertEqual(force(dict(p, mode='band'), 1, 1), 50)
        self.assertEqual(force(dict(p, mode='eccentric'), .5, 1), 40)
        self.assertEqual(force(dict(p, mode='eccentric'), .5, -1), 50)
        self.assertEqual(force(dict(p, returnMode='eccentric'), .5, -1), 50)

    def test_sqlite_plan_and_history_survive_reopen(self):
        with tempfile.TemporaryDirectory() as folder:
            path = str(Path(folder)/'workouts.db')
            db = Store(path)
            value = plan({'exercises': [dict(name='Cable row', sets=3, reps=10, restSeconds=90, loadLb=20)]})
            db.set_plan(value)
            db.save_session({'id': 'x', 'reps': 2})
            db.save_session({'id': 'x', 'reps': 3})
            db.close()
            db = Store(path)
            self.assertEqual(db.get_plan(), value)
            self.assertEqual(db.history()['sessions'], [{'id': 'x', 'reps': 2}])
            db.close()


class FakeStream:
    def __init__(self, reply=True):
        self.incoming = queue.Queue()
        self.writes = []
        self.reply = reply
    def read(self, size):
        try: return self.incoming.get(timeout=.01)
        except queue.Empty: return b''
    def write(self, frame):
        self.writes.append(json.loads(frame))
        if self.reply:
            seq = self.writes[-1]['seq']
            self.incoming.put(json.dumps(dict(v=1, type='ack', seq=seq, ok=True)).encode()+b'\n')
    def close(self): pass


class FakeLink:
    def __init__(self):
        self.sample = dict(empty_telemetry(), state='disarmed', fault=None, hardwareEnabled=True, maxForceLb=10,
                           referenced=True)  # a controller already zeroed by Find zero
        self.received = time.monotonic()
        self.error = None
        self.commands = []
    def snapshot(self): return dict(self.sample), self.received, self.error
    def request(self, op, **fields):
        self.commands.append(op)
        return {'ok': True}
    def close(self): pass
    def fresh(self, state):
        self.sample['state'] = state
        self.received = time.monotonic()


class HardwareServiceTests(unittest.TestCase):
    def setUp(self):
        self.link = FakeLink()
        self.service = Service(Store(':memory:'), self.link)
        self.service.tick()
    def tearDown(self): self.service.close()
    def command(self, action):
        return self.service.command({'action': action, 'clientId':'one'})

    def test_old_running_sample_after_stop_does_not_false_fault(self):
        self.command('start')
        self.link.fresh('running')
        self.service.tick()
        self.assertEqual(self.service.state, 'running')
        self.command('stop')
        self.service.tick()
        self.assertEqual(self.service.state, 'disarmed')
        self.link.fresh('running')
        self.service.tick()
        self.assertEqual(self.service.state, 'fault')
        self.assertIn('without a control lease', self.service.fault)

    def test_old_fault_sample_after_reset_does_not_false_fault(self):
        self.link.fresh('fault')
        self.service.tick()
        self.assertEqual(self.service.state, 'fault')
        self.command('reset')
        self.service.tick()
        self.assertEqual(self.service.state, 'disarmed')
        self.link.fresh('fault')
        self.service.tick()
        self.assertEqual(self.service.state, 'fault')

    def test_stale_feedback_faults_and_stops(self):
        self.command('start')
        self.link.received -= 1
        self.service.tick()
        self.assertEqual(self.service.state, 'fault')
        self.assertFalse(self.service.connected)
        self.assertEqual(self.link.commands[-1], 'stop')

    def test_disabled_hardware_cannot_start(self):
        self.link.sample['hardwareEnabled'] = False
        self.link.fresh('disarmed')
        self.service.tick()
        with self.assertRaises(ApiError): self.command('start')
        self.assertNotIn('arm', self.link.commands)


class SerialTests(unittest.TestCase):
    def test_sequence_correlated_ack_and_config(self):
        stream = FakeStream()
        link = SerialLink(stream=stream)
        try:
            link.request('hello')
            link.request('configure', profile=DEFAULT_PROFILE)
            self.assertEqual([x['seq'] for x in stream.writes], [1, 2])
            self.assertEqual(stream.writes[-1]['profile'], DEFAULT_PROFILE)
        finally: link.close()

    def test_wrong_sequence_does_not_ack_and_timeout_faults_link(self):
        stream = FakeStream(reply=False)
        stream.incoming.put(b'{"v":1,"type":"ack","seq":999,"ok":true}\n')
        link = SerialLink(stream=stream)
        try:
            with self.assertRaises(ApiError): link.request('arm', timeout=.03)
            self.assertIn('timeout', link.error)
            with self.assertRaises(ApiError): link.request('arm')
        finally: link.close()

    def test_nonfinite_and_oversized_serial_frames_fault(self):
        for payload in [b'{"v":1,"type":"telemetry","positionM":NaN}\n', b'x'*1025]:
            stream = FakeStream()
            link = SerialLink(stream=stream)
            try:
                stream.incoming.put(payload)
                for _ in range(100):
                    if link.error: break
                    time.sleep(.005)
                self.assertIsNotNone(link.error)
            finally: link.close()

    def test_hardware_limit_and_status_validation(self):
        cases = [{'maxForceLb': float('nan')}, {'maxForceLb': 101}, {'maxForceLb': None},
                 {'hardwareEnabled': 'yes'}, {'fault': {}}, {'maxForceLb': True}]
        for fields in cases:
            stream = FakeStream()
            link = SerialLink(stream=stream)
            try:
                message = dict(empty_telemetry(), v=1, type='telemetry', state='disarmed', fault=None,
                               hardwareEnabled=True, maxForceLb=10)
                message.update(fields)
                link._line(json.dumps(message).encode())
                self.assertIsNotNone(link.error, fields)
            finally: link.close()


class HttpTests(unittest.TestCase):
    def setUp(self):
        self.service = Service(Store(':memory:'))
        self.service.sim.referenced = True  # zeroed; Find zero itself is tested in test_setup
        self.server = Server(('127.0.0.1', 0), self.service)
        self.url = f'http://127.0.0.1:{self.server.server_port}'
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()
    def tearDown(self):
        self.server.shutdown()
        self.server.server_close()
        self.thread.join()
        self.service.close()
    def fetch(self, path, body=None, token=None, headers=None):
        h = dict(headers or {})
        if token: h['Authorization'] = 'Bearer '+token
        if body is not None: h['Content-Type'] = 'application/json'
        request = urllib.request.Request(self.url+path, data=json.dumps(body).encode() if body is not None else None, headers=h)
        try:
            with urllib.request.urlopen(request) as response: return response.status, json.load(response)
        except urllib.error.HTTPError as exc: return exc.code, json.load(exc)

    def test_bootstrap_auth_and_cross_origin(self):
        status, bootstrap = self.fetch('/api/bootstrap')
        self.assertEqual(status, 200)
        cmd = dict(action='start', clientId='one')
        self.assertEqual(self.fetch('/api/command', cmd)[0], 401)
        self.assertEqual(self.fetch('/api/history')[0], 401)
        self.assertEqual(self.fetch('/api/command', cmd, bootstrap['token'], {'Origin': 'https://evil.test'})[0], 403)
        self.assertEqual(self.fetch('/api/command', cmd, bootstrap['token'])[0], 200)
        self.assertEqual(self.service.state, 'running')

    def test_dns_rebinding_and_traversal_blocked(self):
        self.assertEqual(self.fetch('/api/bootstrap', headers={'Host': f'evil.test:{self.server.server_port}'})[0], 403)
        self.assertEqual(self.fetch('/%2e%2e/server/__main__.py')[0], 404)

    def test_malformed_json_is_not_success(self):
        request = urllib.request.Request(self.url+'/api/profile', data=b'{"targetLb":NaN}',
            headers={'Authorization':'Bearer '+self.server.token, 'Content-Type':'application/json'})
        with self.assertRaises(urllib.error.HTTPError) as raised: urllib.request.urlopen(request)
        self.assertEqual(raised.exception.code, 400)

    def test_lan_requires_pairing_secret(self):
        with self.assertRaises(ValueError): Server(('0.0.0.0', 0), self.service)

    def test_lan_bind_never_exposes_bootstrap_even_to_local_client(self):
        old = self.server.server_address
        try:
            self.server.server_address = ('0.0.0.0', old[1])
            self.assertEqual(self.fetch('/api/bootstrap')[0], 403)
            self.assertEqual(self.fetch('/api/bootstrap', headers={'Host':f'evil.test:{old[1]}'})[0], 403)
        finally:
            self.server.server_address = old


if __name__ == '__main__': unittest.main()
