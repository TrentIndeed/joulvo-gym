"""The test limit switch (Nov 22, 2026; 10 lb since Nov 24): on by default, off only with its confirmation and between sets, stored until changed;
off lifts only the service's own cap (the controller's advertised limit still applies)."""
import os
import tempfile
import time
import unittest
from server.model import ApiError, DEFAULT_PROFILE, empty_telemetry, plan, profile
from server.profiles_v2 import MAX_FORCE_N
from server.service import APP_MAX_LB, TEST_LIMIT_CONFIRM, Service
from server.training_v2 import MAX_FORCE
from server.store import Store

LBF_N = 4.4482216152605


class Clock:
    def __init__(self): self.value = 100.
    def __call__(self): return self.value


class Link:
    def __init__(self, max_lb):
        self.sample = dict(empty_telemetry(), state='disarmed', fault=None, hardwareEnabled=True, maxForceLb=max_lb, referenced=True)
        self.received = time.monotonic()
        self.error = None
    def snapshot(self): return dict(self.sample), self.received, self.error
    def request(self, op, **fields): return {'ok': True}
    def close(self): pass


OFF = {'on': False, 'confirm': TEST_LIMIT_CONFIRM}


class TestLimitSwitch(unittest.TestCase):
    def service(self, store=None, link=None):
        s = Service(store or Store(':memory:'), link, clock=Clock())
        self.addCleanup(s.close)
        return s

    def test_default_on_fresh_install_caps_at_10_lb(self):
        snap = self.service().snapshot()
        self.assertTrue(snap['limits']['testLimit'])
        self.assertEqual(snap['limits']['maxForceLb'], 20)

    def test_maximum_is_200_lb_and_201_is_rejected(self):
        self.assertEqual(APP_MAX_LB, 200)
        self.assertEqual(profile(dict(DEFAULT_PROFILE, targetLb=200))['targetLb'], 200)
        with self.assertRaises(ApiError):
            profile(dict(DEFAULT_PROFILE, targetLb=201))
        ex = dict(name='Row', sets=3, reps=10, restSeconds=90, loadLb=200)
        self.assertEqual(plan({'exercises': [ex]})['exercises'][0]['loadLb'], 200)
        with self.assertRaises(ApiError):
            plan({'exercises': [dict(ex, loadLb=201)]})
        self.assertEqual(round(MAX_FORCE_N / LBF_N), 200)
        self.assertEqual(round(MAX_FORCE / LBF_N), 200)

    def test_200_lb_is_reached_with_the_switch_off_and_still_capped_at_10_when_on(self):
        s = self.service()
        s.sim.referenced = True
        s.set_test_limit(OFF)
        s.set_profile(dict(DEFAULT_PROFILE, targetLb=200))
        s.command({'action': 'start', 'clientId': 'a'})
        self.assertEqual(s.state, 'running')
        s.command({'action': 'stop', 'clientId': 'a'})
        s.finish({'clientId': 'a'})
        s.set_test_limit({'on': True})
        with self.assertRaises(ApiError):
            s.set_profile(dict(DEFAULT_PROFILE, targetLb=200))       # the switch on: 10 lb
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 20)

    def test_turning_off_needs_the_confirmation(self):
        s = self.service()
        for raw in ({'on': False}, {'on': False, 'confirm': 'yes'}, {'on': 'off'}, {}):
            with self.assertRaises(ApiError):
                s.set_test_limit(raw)
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 20)

    def test_off_lifts_to_the_app_maximum_and_on_restores_10_lb(self):
        s = self.service()
        s.sim.referenced = True
        self.assertEqual(s.set_test_limit(OFF)['limits']['maxForceLb'], APP_MAX_LB)
        s.set_profile(dict(DEFAULT_PROFILE, targetLb=80))
        s.command({'action': 'start', 'clientId': 'a'})
        self.assertEqual(s.state, 'running')
        s.command({'action': 'stop', 'clientId': 'a'})
        s.finish({'clientId': 'a'})
        self.assertEqual(s.set_test_limit({'on': True})['limits']['maxForceLb'], 20)
        with self.assertRaises(ApiError):
            s.command({'action': 'start', 'clientId': 'a'})       # 80 lb is over the restored 10 lb

    def test_setting_is_kept_until_changed(self):
        path = os.path.join(tempfile.mkdtemp(), 'k.sqlite3')
        s = Service(Store(path), clock=Clock())
        s.set_test_limit(OFF)
        s.close()
        s = Service(Store(path), clock=Clock())
        self.assertFalse(s.snapshot()['limits']['testLimit'])
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], APP_MAX_LB)
        s.set_test_limit({'on': True})
        s.close()
        s = Service(Store(path), clock=Clock())
        self.assertTrue(s.snapshot()['limits']['testLimit'])
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 20)
        s.close()

    def test_cannot_change_during_a_set(self):
        s = self.service()
        s.sim.referenced = True
        s.command({'action': 'start', 'clientId': 'a'})
        with self.assertRaises(ApiError):
            s.set_test_limit(OFF)
        self.assertTrue(s.snapshot()['limits']['testLimit'])

    def test_controller_limit_still_applies_when_off(self):
        link = Link(3)                                   # an uncommissioned controller advertises 3 lb
        s = self.service(link=link)
        s.tick()
        s.set_test_limit(OFF)
        s.tick()
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 3)
        link.sample['maxForceLb'] = 20
        link.received = time.monotonic()
        s.tick()
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 20)
        s.set_test_limit({'on': True})
        s.tick()
        self.assertEqual(s.snapshot()['limits']['maxForceLb'], 20)

    def test_v2_hardware_ceiling_follows_the_switch(self):
        link = Link(20)
        s = self.service(link=link)
        s.tick()
        self.assertAlmostEqual(s.training.capabilities()['maxForceN'], 20 * LBF_N)
        s.set_test_limit(OFF)
        link.received = time.monotonic()
        self.assertAlmostEqual(s.training.capabilities()['maxForceN'], 20 * LBF_N)
        self.assertFalse(s.training.capabilities()['testLimitOn'])


if __name__ == '__main__':
    unittest.main()
