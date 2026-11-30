"""Resistance and curve changed on the screen during a set (owner, Nov 24, 2026)."""
import time
import unittest
from server.model import ApiError, DEFAULT_PROFILE, empty_telemetry
from server.service import TEST_LIMIT_LB, Service
from server.store import Store
from server.tests.test_test_limit import Clock


class Link:
    def __init__(self, max_lb=20):
        self.sample = dict(empty_telemetry(), state='disarmed', fault=None, hardwareEnabled=True, maxForceLb=max_lb, referenced=True, homing=False, homingEnabled=True)
        self.sent, self.refuse, self.error = [], None, None

    def snapshot(self):
        return dict(self.sample), time.monotonic(), self.error

    def request(self, op, **fields):
        self.sent.append((op, fields))
        if op == self.refuse:
            raise ApiError('cannot_adjust', 409)
        if op == 'arm':
            self.sample['state'] = 'running'
        if op == 'stop':
            self.sample['state'] = 'disarmed'
        return {'ok': True}

    def close(self):
        pass


class AdjustTests(unittest.TestCase):
    def setUp(self):
        self.link = Link()
        self.s = Service(Store(':memory:'), self.link, clock=Clock())
        self.addCleanup(self.s.close)
        self.s.tick()

    def start(self, lb=5):
        self.s.set_profile(dict(DEFAULT_PROFILE, targetLb=lb))
        self.s.command({'action': 'start', 'clientId': 'a'})
        time.sleep(.01)
        self.s.tick()
        self.assertEqual(self.s.state, 'running')

    def test_limit_is_10_lb(self):
        self.assertEqual(TEST_LIMIT_LB, 20)
        self.assertEqual(self.s.snapshot()['limits']['maxForceLb'], 20)

    def test_changes_resistance_and_curve_while_running(self):
        self.start()
        new = dict(DEFAULT_PROFILE, targetLb=8.5, mode='chain', intensityPercent=60, returnMode='eccentric')
        snap = self.s.adjust({'clientId': 'a', 'profile': new})
        self.assertEqual(snap['profile']['targetLb'], 8.5)
        self.assertEqual(self.link.sent[-1], ('adjust', {'profile': snap['profile']}))
        self.assertEqual(snap['state'], 'running')

    def test_refuses_everything_else(self):
        ok = dict(DEFAULT_PROFILE, targetLb=4)
        with self.assertRaises(ApiError):
            self.s.adjust({'clientId': 'a', 'profile': ok})                                   # nothing running
        self.start()
        for raw in ({'clientId': 'b', 'profile': ok}, {'clientId': 'a', 'profile': dict(ok, targetLb=20.5)}, {'clientId': 'a', 'profile': dict(ok, travelM=1.)},
                    {'clientId': 'a', 'profile': dict(ok, repTarget=3)}, {'clientId': 'a', 'profile': dict(ok, mode='loud')}, {'clientId': 'a'}, {'profile': ok}, []):
            with self.assertRaises(ApiError):
                self.s.adjust(raw)
        self.assertEqual(self.s.profile['targetLb'], 5)
        self.assertFalse([op for op, _ in self.link.sent if op == 'adjust'])

    def test_a_refused_change_leaves_the_set_running_as_it_was(self):
        self.start()
        self.link.refuse = 'adjust'
        with self.assertRaises(ApiError):
            self.s.adjust({'clientId': 'a', 'profile': dict(DEFAULT_PROFILE, targetLb=4)})
        self.assertEqual((self.s.state, self.s.profile['targetLb']), ('running', 5))

    def test_a_paused_set_may_change_resistance_but_not_travel_or_target(self):
        self.start()
        self.s.command({'action': 'stop', 'clientId': 'a'})
        self.assertEqual(self.s.set_profile(dict(DEFAULT_PROFILE, targetLb=7))['profile']['targetLb'], 7)
        for k, v in (('travelM', 1.), ('repTarget', 12)):
            with self.assertRaises(ApiError):
                self.s.set_profile(dict(DEFAULT_PROFILE, targetLb=7, **{k: v}))


if __name__ == '__main__':
    unittest.main()
