import json
import tempfile
import threading
import time
import unittest
import urllib.error
import urllib.request
from pathlib import Path
from server.model import ApiError
from server.service import Service
from server.store import Store
from server.http import Server
from server.model import empty_telemetry


class Clock:
    def __init__(self):self.t=100.
    def __call__(self):return self.t


class TrainingTests(unittest.TestCase):
    def setUp(self):
        self.clock=Clock();self.s=Service(Store(':memory:'),clock=self.clock);self.v=self.s.training
        self.s.sim.referenced=True # zeroed; Find zero itself is tested in test_setup
        # Existing behavior coverage explicitly opts into higher SIMULATED loads.
        self.v.post('preferences',dict(userLimitN=444.822))
    def tearDown(self):self.s.close()
    def cmd(self,action,who='test'):return self.v.post('command',dict(action=action,clientId=who))
    def move(self,n=150):
        for _ in range(n):
            self.clock.t+=.02;self.cmd('keepalive');self.s.tick()
    def plan(self):
        return dict(id='p',name='Circuit',rounds=2,exercises=[dict(id='e',name='Row',sets=[dict(profile=dict(mode='weight',forceN=50),reps=0,durationS=0,restS=0)])])
    def test_durable_samples_and_csv(self):
        self.v.post('profile',dict(mode='weight',forceN=50));self.cmd('start');self.move()
        result=self.cmd('finish');record=result['saved'];detail=self.v.get('history/'+record['id'])
        self.assertEqual(detail['status'],'completed');self.assertEqual(len(detail['samples']),150)
        self.assertGreater(detail['summary']['elapsedS'],2.9)
        self.assertTrue(detail['repRecords']);self.assertEqual(detail['forceSource'],'simulated')
        export=self.v.get('export/'+record['id']);self.assertIn('forceN',export['csv']);self.assertEqual(len(export['csv'].splitlines()),151)
        self.assertIsNone(self.cmd('finish')['saved'])
    def test_expiry_cannot_resume_and_preserves_data(self):
        self.cmd('start');self.move(10);self.clock.t+=2;self.s.tick()
        self.assertEqual(self.v.state,'fault');self.assertEqual(self.v.telemetry['forceN'],0)
        with self.assertRaises(ApiError):self.cmd('start')
        self.cmd('reset');self.assertEqual(self.v.state,'disarmed');self.assertEqual(self.v.get('history')['sets'][0]['status'],'interrupted')
    def test_ownership_and_cross_version_interlock(self):
        self.cmd('start')
        with self.assertRaises(ApiError):self.s.command(dict(action='start',clientId='legacy'))
        with self.assertRaises(ApiError):self.cmd('finish','other')
        self.cmd('stop','other');self.assertEqual(self.v.state,'disarmed')
        with self.assertRaises(ApiError):self.cmd('start','other')
        self.cmd('finish');self.s.command(dict(action='start',clientId='legacy'))
        with self.assertRaises(ApiError):self.cmd('start')
        self.cmd('stop');self.assertEqual(self.s.state,'disarmed')
    def test_plan_rounds_sharing_and_cursor(self):
        self.v.post('plans',{'plans':[self.plan()]});self.v.post('runner',dict(action='select',planId='p'))
        self.cmd('start');self.move(5);self.cmd('finish')
        self.assertEqual(self.v.runner['roundIndex'],1);self.assertEqual(self.v.state,'disarmed')
        self.cmd('start');self.move(5);self.cmd('finish');self.assertEqual(self.v.runner['status'],'complete')
        with self.assertRaises(ApiError):self.cmd('start')
        self.v.post('runner',dict(action='redo'));self.assertEqual(self.v.runner['roundIndex'],1)
        imported=self.v.post('import',self.v.get('share/p'))['plan']
        self.assertNotEqual(imported['id'],'p');self.assertEqual(imported['exercises'][0]['sets'][0]['profile']['forceN'],50)
    def test_limits_lock_and_validation(self):
        self.v.post('profile',dict(forceN=50))
        self.v.post('preferences',dict(userLimitN=20,childLock=True))
        with self.assertRaises(ApiError):self.cmd('start')
        self.cmd('unlock')
        with self.assertRaises(ApiError):self.cmd('start')
        self.v.post('profile',dict(forceN=10,returnForceN=10));self.cmd('start');self.cmd('finish')
        with self.assertRaises(ApiError):self.cmd('start')
        for bad in [dict(userLimitN=float('nan')),dict(smartPinsN=[1]),dict(childLock='yes'),dict(units='stone'),dict(unknown=1)]:
            with self.assertRaises(ApiError):self.v.post('preferences',bad)
    def test_invalid_plan_and_mutation_during_set(self):
        with self.assertRaises(ApiError):self.v.post('plans',{'plans':[{'id':'a','name':'Bad','exercises':[]}]})
        self.cmd('start')
        with self.assertRaises(ApiError):self.v.post('profile',dict(mode='band'))
        with self.assertRaises(ApiError):self.v.post('history/delete',dict(id=self.v.run['id']))
    def test_serial_cannot_actuate_advanced(self):
        self.s.link=object()
        try:
            with self.assertRaises(ApiError):self.cmd('start')
            self.assertIsNone(self.v.run)
        finally:self.s.link=None
    def test_autoload_simulates_stable_position_then_loads(self):
        self.v.post('profile',dict(autoLoad=True,forceN=50))
        self.cmd('start');self.move(100)
        self.assertEqual(self.v.telemetry['controlState'],'positioning')
        self.assertEqual(self.v.telemetry['forceN'],0)
        self.move(120)
        self.assertTrue(self.v.engine.loaded)
        self.assertGreater(self.v.telemetry['elapsedS'],0)
    def test_twin_is_atomic_and_stores_bilateral_samples(self):
        self.v.post('preferences',dict(topology='twin'))
        self.v.post('profile',dict(forceN=50))
        self.cmd('start');self.move(30)
        t=self.v.telemetry
        self.assertEqual(len(t['axes']),2)
        self.assertAlmostEqual(t['forceN'],sum(a['forceN'] for a in t['axes']))
        self.cmd('stop','other')
        self.assertEqual(self.v.engine.force,0);self.assertEqual(self.v.peer_engine.force,0)
        row=self.cmd('finish')['saved'];self.assertEqual(row['topology'],'twin')
        self.assertIn('forceRightN',self.v.get('history/'+row['id'])['samples'][0])
        self.v.post('profile',dict(mode='custom'))
        with self.assertRaises(ApiError):self.cmd('start')
    def test_recording_limit_does_not_silently_delete_history(self):
        self.v.sample_count=2000000
        with self.assertRaises(ApiError):self.cmd('start')
        self.assertEqual(self.v.state,'disarmed')
    def test_service_restart_marks_interrupted(self):
        with tempfile.TemporaryDirectory() as d:
            path=str(Path(d)/'t.sqlite3');first=Service(Store(path),clock=self.clock);first.sim.referenced=True
            first.training.command(dict(action='start',clientId='x'))
            # Emulate abrupt process loss: persist active row, open same database separately.
            second=Service(Store(path),clock=self.clock)
            try:
                self.assertEqual(second.training.state,'disarmed');self.assertIsNone(second.training.owner)
                self.assertFalse(second.zeroed()) # a restart never keeps the zero
                self.assertEqual(second.training.get('history')['sets'][0]['status'],'interrupted')
            finally:second.close();first.close()


class HTTPTests(unittest.TestCase):
    def test_v2_auth_and_json_routes(self):
        service=Service(Store(':memory:'));server=Server(('127.0.0.1',0),service,token='test-token')
        thread=threading.Thread(target=server.serve_forever,daemon=True);thread.start()
        base='http://127.0.0.1:'+str(server.server_address[1])
        try:
            with self.assertRaises(urllib.error.HTTPError) as e:urllib.request.urlopen(base+'/api/v2/state')
            self.assertEqual(e.exception.code,401)
            req=urllib.request.Request(base+'/api/v2/state',headers={'Authorization':'Bearer test-token'})
            with urllib.request.urlopen(req) as r:data=json.load(r)
            self.assertEqual(data['schemaVersion'],2);self.assertEqual(data['state'],'disarmed')
            self.assertFalse(data['setup']['referenced']);self.assertTrue(data['setup']['homingEnabled'])
            self.assertEqual(len(data['capabilities']['modes']),9)
        finally:server.shutdown();server.server_close();service.close();thread.join()


class AdvancedLink:
    def __init__(self):
        self.mask=1;self.error=None;self.received=time.monotonic();self.commands=[]
        self.sample=dict(empty_telemetry(),state='disarmed',fault=None,hardwareEnabled=True,maxForceLb=10,
            advancedMode='weight',advancedState='idle',advancedReps=0,advancedDistanceM=0,advancedComplete=False,
            referenced=True) # a controller already zeroed by Find zero
    def capabilities(self):return dict(core=2,modeMask=self.mask,maxPowerW=50)
    def snapshot(self):return dict(self.sample),self.received,self.error
    def request(self,op,**fields):self.commands.append((op,fields));return {'ok':True}
    def fresh(self,state='running',**fields):
        self.sample.update(state=state,**fields);self.received=time.monotonic()
    def close(self):pass


class AdvancedSerialTests(unittest.TestCase):
    def setUp(self):
        self.link=AdvancedLink();self.s=Service(Store(':memory:'),self.link);self.v=self.s.training
        self.s.tick();self.v.post('profile',dict(forceN=8))
    def tearDown(self):self.s.close()
    def cmd(self,a):return self.v.command(dict(action=a,clientId='test'))
    def test_capability_mask_and_actual_telemetry(self):
        self.v.post('preferences',dict(userLimitN=80))
        self.cmd('start');self.assertEqual(self.v.state,'arming')
        cfg=next(x for x in self.link.commands if x[0]=='configure_v2')
        self.assertAlmostEqual(cfg[1]['forceLimitN'],10*4.4482216152605)
        self.link.fresh(advancedState='active',forceLb=4,positionM=.2,velocityMps=.1,time=.05)
        self.s.tick();self.assertEqual(self.v.state,'running');self.assertEqual(self.s.state,'disarmed')
        self.assertAlmostEqual(self.v.telemetry['forceN'],4*4.4482216152605)
        self.assertEqual(self.v.telemetry['forceSource'],'torque-estimate')
        self.cmd('stop');self.link.fresh('disarmed',advancedState='idle')
        self.cmd('start');self.assertEqual(len([x for x in self.link.commands if x[0]=='configure_v2']),1)
    def test_uncommissioned_or_isometric_never_arms(self):
        self.link.mask=0
        with self.assertRaises(ApiError):self.cmd('start')
        self.link.mask=511;self.v.post('profile',dict(mode='isometric',forceN=20))
        with self.assertRaises(ApiError):self.cmd('start')
        self.assertFalse(any(op=='arm' for op,_ in self.link.commands))
    def test_stale_or_slipped_controller_stops_and_latches(self):
        self.cmd('start');self.link.fresh('disarmed',advancedState='slip',advancedReason='release')
        self.s.tick();self.assertEqual(self.v.state,'fault')
        self.assertEqual(self.link.commands[-1][0],'stop')
        with self.assertRaises(ApiError):self.cmd('start')
    def test_start_refused_until_zeroed(self):
        self.link.fresh('disarmed',referenced=False)
        with self.assertRaises(ApiError) as e:self.cmd('start')
        self.assertIn('Find zero',str(e.exception));self.assertIsNone(self.v.run)
        self.assertFalse(any(op in {'arm','configure_v2'} for op,_ in self.link.commands))
        self.link.fresh('disarmed',referenced=True);self.cmd('start');self.assertEqual(self.v.state,'arming')
    def test_paused_hardware_is_still_monitored(self):
        self.cmd('start');self.link.fresh(advancedState='active');self.s.tick()
        self.cmd('stop');self.link.fresh('running',advancedState='active');self.s.tick()
        self.assertEqual(self.v.state,'fault')
        self.assertIn('without advanced control lease',self.v.fault)


if __name__=='__main__':unittest.main()
