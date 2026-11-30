import copy
import time
import unittest
from server.model import ApiError, DEFAULT_PROFILE
from server.service import Service
from server.store import Store
from server.calibration import scale_record
from server.tests.test_training_v2 import AdvancedLink

def readings():
    return dict(rigId='APS test',geometryId='single layer 20 mm',scaleId='reference scale',resolutionLb=.01,appliedScale=1,
                points=[dict(commandLb=x,measuredLb=x*1.1) for x in [.5,.5,1,1,2,2]])

class SetupTests(unittest.TestCase):
    def setUp(self):self.s=Service(Store(':memory:'));self.v=self.s.training
    def tearDown(self):self.s.close()
    def test_low_defaults_and_legacy_ceiling(self):
        self.assertEqual(DEFAULT_PROFILE['targetLb'],2)
        self.assertAlmostEqual(self.v.profile['forceN']/4.4482216152605,2)
        self.assertAlmostEqual(self.v.preferences['userLimitN']/4.4482216152605,3)
        with self.assertRaises(ApiError):self.s.set_profile(dict(DEFAULT_PROFILE,targetLb=20.5))
        self.v.post('profile',dict(forceN=20))
        with self.assertRaises(ApiError):self.v.command(dict(action='start',clientId='test'))
    def test_scale_fit_and_persistence_without_motor_commands(self):
        r=self.v.post('calibration',readings())
        self.assertAlmostEqual(r['proposedForceCalibrationScale'],1/1.1)
        self.assertFalse(r['automaticallyApplied']);self.assertEqual(self.v.get('calibration')['records'][0],r)
        self.assertEqual(self.v.state,'disarmed');self.assertEqual(self.s.state,'disarmed')
        self.assertAlmostEqual(self.v.preferences['userLimitN']/4.4482216152605,3)
    def test_bad_scale_evidence_and_active_rejected(self):
        for field,value in [('resolutionLb',1),('appliedScale',float('nan')),('rigId','')]:
            raw=readings();raw[field]=value
            with self.assertRaises(ApiError):scale_record(raw)
        raw=readings();raw['points'][0]['measuredLb']=3
        with self.assertRaises(ApiError):scale_record(raw)
        raw=readings();raw['points']=raw['points'][:4]
        with self.assertRaises(ApiError):scale_record(raw)
        raw=readings();raw['resolutionLb']=.1
        with self.assertRaises(ApiError):scale_record(raw)
        self.s.sim.referenced=True;self.s.command(dict(action='start',clientId='x'))
        with self.assertRaises(ApiError):self.v.post('calibration',readings())
    def test_correction_accounts_for_existing_factor(self):
        raw=readings();raw['appliedScale']=1.1
        self.assertAlmostEqual(scale_record(raw)['proposedForceCalibrationScale'],1)
    def test_simulation_never_claims_a_physical_encoder_position(self):
        with self.assertRaises(ApiError):self.v.post('capture-start',{})

class Clock:
    def __init__(self):self.t=100.
    def __call__(self):return self.t

class FindZeroSimulationTests(unittest.TestCase):
    """The owner's method in the simulator: reel in; the stall at the exit sets the zero."""
    def setUp(self):self.clock=Clock();self.s=Service(Store(':memory:'),clock=self.clock)
    def tearDown(self):self.s.close()
    def cmd(self,action,who='screen'):return self.s.command(dict(action=action,clientId=who))
    def step(self,seconds,keepalive=True):
        peak=0.
        for _ in range(round(seconds/.02)):
            self.clock.t+=.02
            if keepalive and self.s.owner=='screen' and self.s.state in {'running','arming'}:self.cmd('keepalive')
            self.s.tick();peak=max(peak,self.s.telemetry['forceLb'])
        return peak
    def test_boot_has_no_zero_and_start_is_refused(self):
        self.assertFalse(self.s.snapshot()['setup']['referenced'])
        with self.assertRaises(ApiError) as e:self.cmd('start')
        self.assertIn('Find zero',str(e.exception));self.assertEqual(self.s.state,'disarmed')
        with self.assertRaises(ApiError):self.v2('start')
        self.assertIsNone(self.s.training.run)
    def v2(self,action):return self.s.training.command(dict(action=action,clientId='screen'))
    def test_stall_at_exit_sets_zero_then_zero_force_and_idle(self):
        self.cmd('home');snap=self.s.snapshot()
        self.assertTrue(snap['setup']['homing']);self.assertEqual(snap['owner'],'screen')
        peak=self.step(3);snap=self.s.snapshot()
        self.assertTrue(snap['setup']['homing']);self.assertFalse(snap['setup']['referenced'])
        self.assertLess(snap['telemetry']['velocityMps'],0);self.assertGreater(snap['setup']['homeTravelM'],0)
        peak=max(peak,self.step(10));snap=self.s.snapshot()
        self.assertLessEqual(peak,.5);self.assertLessEqual(peak,snap['limits']['maxForceLb'])
        self.assertTrue(snap['setup']['referenced']);self.assertFalse(snap['setup']['homing'])
        self.assertEqual(snap['state'],'disarmed');self.assertIsNone(snap['owner']);self.assertIsNone(snap['fault'])
        self.assertEqual(snap['telemetry']['forceLb'],0);self.assertEqual(snap['telemetry']['positionM'],0)
        self.assertEqual(snap['session']['elapsedSeconds'],0) # Find zero is not a set
        self.cmd('start');self.assertEqual(self.s.state,'running')
    def test_lost_screen_lease_during_find_zero_faults_without_zero(self):
        self.cmd('home');self.step(1);self.step(2,keepalive=False)
        self.assertEqual(self.s.state,'fault');self.assertFalse(self.s.homing);self.assertFalse(self.s.zeroed())
    def test_stop_during_find_zero_leaves_no_zero(self):
        self.cmd('home');self.step(1);self.cmd('stop','phone')
        self.assertEqual(self.s.state,'disarmed');self.assertFalse(self.s.homing);self.assertFalse(self.s.sim.homing)
        self.step(10);self.assertFalse(self.s.zeroed())
    def test_fault_clears_zero_and_find_zero_is_needed_again(self):
        self.cmd('home');self.step(12);self.assertTrue(self.s.zeroed())
        self.cmd('start');self.clock.t+=2;self.s.tick() # lease expires mid-set
        self.assertEqual(self.s.state,'fault');self.assertFalse(self.s.zeroed())
        self.cmd('reset')
        with self.assertRaises(ApiError):self.cmd('start')
        self.cmd('home');self.step(12);self.cmd('start');self.assertEqual(self.s.state,'running')
    def test_no_manual_zero_and_no_find_zero_during_a_set(self):
        with self.assertRaises(ApiError):self.cmd('zero')
        self.assertFalse(self.s.zeroed())
        self.cmd('home');self.step(12);self.cmd('start')
        with self.assertRaises(ApiError):self.cmd('home')
        self.cmd('stop')
        with self.assertRaises(ApiError):self.cmd('home') # the stopped set is unfinished
        self.assertTrue(self.s.zeroed()) # a normal stop keeps the zero
        self.s.finish({'clientId':'screen'});self.cmd('home');self.assertTrue(self.s.homing)

class HardwareSetupTests(unittest.TestCase):
    def setUp(self):
        self.link=AdvancedLink();self.s=Service(Store(':memory:'),self.link);self.v=self.s.training;self.s.tick()
    def tearDown(self):self.s.close()
    def test_capture_start_requires_fresh_idle_referenced_stationary(self):
        with self.assertRaises(ApiError):self.v.post('capture-start',{})
        self.link.fresh('disarmed',positionM=.4,velocityMps=0,referenced=True,encoderFresh=True)
        self.assertEqual(self.v.post('capture-start',{})['startM'],.4)
        self.link.fresh('disarmed',velocityMps=.1)
        with self.assertRaises(ApiError):self.v.post('capture-start',{})
        self.link.fresh('disarmed',velocityMps=0,positionM=2.9)
        with self.assertRaises(ApiError):self.v.post('capture-start',{})
        self.link.received=time.monotonic()-1
        with self.assertRaises(ApiError):self.v.post('capture-start',{})
    def test_homing_excludes_training_and_requires_advertised_capability(self):
        with self.assertRaises(ApiError):self.s.command(dict(action='home',clientId='setup'))
        self.link.fresh('disarmed',homingEnabled=True)
        self.s.command(dict(action='home',clientId='setup'));self.assertEqual(self.link.commands[-1][0],'home')
        with self.assertRaises(ApiError):self.v.command(dict(action='start',clientId='train'))
        with self.assertRaises(ApiError):self.v.post('calibration',readings())
        self.link.fresh('disarmed',homing=False,referenced=True);self.s.tick()
        self.assertEqual(self.s.state,'disarmed');self.assertFalse(self.s.homing)
        self.assertTrue(self.s.snapshot()['setup']['referenced'])
    def test_find_zero_needs_no_button_and_its_stall_zero_unlocks_start(self):
        self.link.fresh('disarmed',referenced=False)
        with self.assertRaises(ApiError) as e:self.s.command(dict(action='start',clientId='screen'))
        self.assertIn('Find zero',str(e.exception));self.assertNotIn('arm',[op for op,_ in self.link.commands])
        self.link.fresh('disarmed',homingEnabled=True)
        self.s.command(dict(action='home',clientId='screen'))
        self.assertEqual(self.link.commands[-1],('home',{}));self.assertEqual(self.s.state,'arming')
        self.link.fresh('running',homing=True);self.s.tick();self.assertEqual(self.s.state,'running')
        self.assertEqual(self.s.snapshot()['session']['elapsedSeconds'],0)
        # MCU: the stall at the exit set the zero, then zero torque and IDLE.
        self.link.fresh('disarmed',homing=False,referenced=True);self.s.tick()
        snap=self.s.snapshot();self.assertEqual(snap['state'],'disarmed');self.assertIsNone(snap['owner'])
        self.assertTrue(snap['setup']['referenced']);self.assertFalse(self.s.homing)
        self.s.command(dict(action='start',clientId='screen'));self.assertEqual(self.link.commands[-1][0],'arm')
    def test_find_zero_fault_ends_without_zero_in_plain_words(self):
        self.link.fresh('disarmed',homingEnabled=True,referenced=False)
        self.s.command(dict(action='home',clientId='screen'))
        self.link.fresh('fault',fault='home_timeout',homing=False);self.s.tick()
        self.assertEqual(self.s.state,'fault');self.assertFalse(self.s.homing);self.assertIsNone(self.s.owner)
        self.assertIn('ran out of time',self.s.fault);self.assertFalse(self.s.snapshot()['setup']['referenced'])
        self.assertEqual(self.link.commands[-1][0],'stop')
        with self.assertRaises(ApiError):self.s.command(dict(action='start',clientId='screen'))
    def test_stale_feedback_during_find_zero_faults_and_stops(self):
        self.link.fresh('disarmed',homingEnabled=True);self.s.command(dict(action='home',clientId='screen'))
        self.link.received-=1;self.s.tick()
        self.assertEqual(self.s.state,'fault');self.assertFalse(self.s.homing)
        self.assertEqual(self.link.commands[-1][0],'stop');self.assertFalse(self.s.zeroed())
    def test_no_manual_zero_is_sent(self):
        with self.assertRaises(ApiError):self.s.command(dict(action='zero',clientId='setup'))
        self.assertNotIn('zero',[op for op,_ in self.link.commands])
    def test_personal_limit_cannot_bypass_physical_ceiling(self):
        self.v.post('preferences',dict(userLimitN=400));self.v.post('profile',dict(forceN=100))
        with self.assertRaises(ApiError):self.v.command(dict(action='start',clientId='x'))
        self.assertFalse(any(op=='arm' for op,_ in self.link.commands))
    def test_find_zero_blocked_while_advanced_set_paused(self):
        self.v.command(dict(action='start',clientId='x'));self.v.command(dict(action='stop',clientId='x'))
        self.link.fresh('disarmed',homingEnabled=True)
        with self.assertRaises(ApiError):self.s.command(dict(action='home',clientId='setup'))
        self.assertNotIn('home',[op for op,_ in self.link.commands])

if __name__=='__main__':unittest.main()
