import math
import unittest
from server.model import ApiError
from server.profiles_v2 import normalize_profile, evaluate_force, TrainingEngine, MODES_V2


class ProfilesV2Tests(unittest.TestCase):
    def test_validation_rejects_unsafe_or_ambiguous_input(self):
        for value in ({'forceN':math.nan},{'forceN':True},{'slipProtection':1},
                      {'schemaVersion':True},{'curve':[[0,0],[0,1]]},
                      {'curve':[[.1,0],[1,1]]},{'startM':2.9,'travelM':.6},
                      {'inverseChain':True,'mountainPercent':50},{'unknown':0}):
            with self.subTest(value=value),self.assertRaises(ApiError):normalize_profile(value)

    def test_composition_return_and_saturation(self):
        p=normalize_profile({'forceN':100,'chainPercent':100,'eccentricPercent':100})
        self.assertAlmostEqual(evaluate_force(p,.3,.5),150)
        self.assertAlmostEqual(evaluate_force(p,.3,-.5,True),300)
        self.assertEqual(evaluate_force(p,.6,-.5,True,max_force_n=180),180)

    def test_curve_and_band_endpoints(self):
        for curve in ('power','log'):
            p=normalize_profile({'mode':'band','forceN':50,'curveMaxN':150,'bandCurve':curve})
            self.assertAlmostEqual(evaluate_force(p,0,0),50)
            self.assertAlmostEqual(evaluate_force(p,.6,0),150)
        p=normalize_profile({'mode':'custom','minForceN':10,'curveMaxN':110,'curve':[[0,0],[.5,1],[1,0]]})
        self.assertEqual(evaluate_force(p,.3,.5),110)

    def test_return_speed_reduces_torque_when_retracting_too_fast(self):
        p=normalize_profile({'mode':'isokinetic','returnSpeedMps':.5})
        self.assertGreater(evaluate_force(p,.3,-.1,True),evaluate_force(p,.3,-1,True))
        p['returnPolicy']='speed'
        self.assertEqual(evaluate_force(p,.3,-1,True),0)

    def test_every_mode_stays_finite_and_bounded(self):
        for mode in MODES_V2:
            p=normalize_profile({'mode':mode})
            for x in (0,.01,.3,.6):
                for v in (-2,0,2):
                    f=evaluate_force(p,x,v,v<0,120)
                    self.assertTrue(math.isfinite(f) and 0<=f<=120)

    def test_autoload_stability_is_required(self):
        e=TrainingEngine({'autoLoad':True})
        for _ in range(100):r=e.step(.02,.3,.2)
        self.assertEqual(r['forceN'],0)
        for _ in range(151):r=e.step(.02,.3,0)
        self.assertEqual(r['controlState'],'running')
        self.assertGreater(r['forceN'],0)

    def test_slip_latches_and_never_auto_resumes(self):
        e=TrainingEngine({'forceN':200,'curveMaxN':200})
        for _ in range(100):e.step(.02,.4,.1)
        r=e.step(.02,.3,-2)
        self.assertEqual((r['controlState'],r['forceN']),('slip-limited',0))
        self.assertEqual(e.step(.02,.4,.1)['forceN'],0)

    def test_rep_completion_and_rom_learning(self):
        e=TrainingEngine({'repTarget':1,'learnRom':True})
        for i in range(31):e.step(.02,i*.02,1)
        for i in range(30,-1,-1):r=e.step(.02,i*.02,-1)
        self.assertTrue(r['completed']);self.assertEqual(r['reps'],1)
        self.assertAlmostEqual(r['learnedRomM'],.6)
        self.assertEqual(r['forceN'],0)

    def test_isometric_requires_input_and_reports_unqualified(self):
        e=TrainingEngine({'mode':'isometric'})
        for i in range(20):r=e.step(.01,.3,0,20+10*i)
        self.assertIsNotNone(r['isometric']['rfd100Ns'])
        self.assertAlmostEqual(r['isometric']['rfd100Ns'],1000)
        self.assertFalse(r['isometric']['qualified'])

    def test_nonfinite_input_latches_fault(self):
        e=TrainingEngine({});r=e.step(.02,math.nan,0)
        self.assertEqual(r['controlState'],'fault')
        self.assertEqual(e.step(.02,.3,.2)['forceN'],0)

    def test_duration_and_work(self):
        e=TrainingEngine({'durationS':.2})
        for _ in range(11):r=e.step(.02,.3,.2)
        self.assertTrue(r['completed']);self.assertGreater(r['positiveWorkJ'],0)
        self.assertEqual(r['forceN'],0)

    def test_sled_lane_recovery_does_not_count_idle_movement(self):
        e=TrainingEngine({'mode':'sled'})
        e.distance=12.49;e.last_position=.1
        r=e.step(.02,.12,1)
        self.assertEqual(r['sledLane'],1);self.assertEqual(r['forceN'],0)
        distance=r['distanceM']
        r=e.step(.02,.14,1)
        self.assertEqual(r['controlState'],'lane-recovery')
        self.assertEqual(r['distanceM'],distance)


if __name__=='__main__':unittest.main()
