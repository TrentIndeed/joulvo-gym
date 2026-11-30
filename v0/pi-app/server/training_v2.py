"""Local-first training orchestration. Advanced hardware remains capability-gated."""
import copy
import csv
import datetime
import io
import math
import time
import uuid
from .model import ApiError, ZERO_FIRST, number
from .profiles_v2 import normalize_profile, TrainingEngine
from .store_v2 import TrainingStore
from .sharing import qr_plan, decode_plan
from .calibration import scale_record

MAX_FORCE = 889.644              # 200 lb
TEST_FORCE_N = 20 * 4.4482216152605      # the test limit (service.TEST_LIMIT_LB): 20 lb since Nov 26, 2026 (10 from Nov 24)
START_FORCE_N = 3 * 4.4482216152605      # a new user's own limit and quick weights start lower
MAX_RUN_SAMPLES = 180000
MAX_STORED_SAMPLES = 2000000
MODES = ['weight', 'band', 'damper', 'isokinetic', 'isometric', 'custom', 'row', 'ski', 'sled']
DEFAULT_PREFS = dict(units='lb', distanceUnit='m', increments=[.5,1,2], smartPinsN=[4.4482216152605,8.896443230521,START_FORCE_N],
    userLimitN=START_FORCE_N, displayName='Joulvo', sound=True, haptics=True, autoSleepS=300, childLock=False,topology='single')


def utc():
    return datetime.datetime.now(datetime.timezone.utc).isoformat()


def text(value, name, length=80):
    if not isinstance(value, str) or not value.strip() or len(value)>length:
        raise ApiError(f'{name} must contain 1–{length} characters')
    return value.strip()


def obj(raw, allowed, required=()):
    if not isinstance(raw,dict) or set(raw)-set(allowed) or set(required)-set(raw):
        raise ApiError('Invalid or missing fields')
    return raw


def collection(raw, key, maximum):
    obj(raw,[key],[key])
    values=raw[key]
    if not isinstance(values,list) or len(values)>maximum:
        raise ApiError(f'{key} must be a list with at most {maximum} entries')
    return values


def distinct(items):
    if len({x['id'] for x in items})!=len(items):
        raise ApiError('IDs must be unique')
    return items


class TrainingV2:
    def __init__(self, parent):
        self.parent=parent
        self.store=TrainingStore(parent.store.db)
        self.preferences={**copy.deepcopy(DEFAULT_PREFS),**self.store.get('preferences',{})}
        self.profile=normalize_profile(self.store.get('profile',{}))
        if not self.store.get('lowForceDefaultsV1',False):
            self.store.put('preLowForcePreferences',self.preferences)
            self.store.put('preLowForceProfile',self.profile)
            self.profile=normalize_profile({})
            self.store.put('profile',self.profile)
            self.preferences['userLimitN']=min(self.preferences['userLimitN'],START_FORCE_N)
            self.preferences['smartPinsN']=copy.deepcopy(DEFAULT_PREFS['smartPinsN'])
            self.preferences['increments']=copy.deepcopy(DEFAULT_PREFS['increments'])
            self.store.put('preferences',self.preferences)
            self.store.put('lowForceDefaultsV1',True)
        self.state='disarmed'; self.fault=None; self.owner=None; self.session_owner=None
        self.run=None; self.telemetry={}; self.engine=None; self.lease=0.; self.unlock_until=0.
        self.peer_engine=None;self.twin_peak_power=0
        self.last_hardware_sample=0.;self.state_fence=0.;self.last_heartbeat=0.
        self.runner=self.store.get('runner',self.empty_runner())
        self.sequence=0; self.last_rep=0; self.rep_start=0.; self.rep_samples=[]; self.sim_time=0.
        self.recovered=0
        self.sample_count=self.store.sample_count()
        # Process restart records the last committed sample, never restores ownership.
        for record in self.store.history():
            if record['status'] in {'running','paused'}:
                record.update(status='interrupted',finishedAt=utc(),interruption='Service restarted; no automatic resume')
                self.store.save(record); self.recovered+=1
        if self.runner['status']=='running':
            self.runner['status']='interrupted'; self.store.put('runner',self.runner)

    @staticmethod
    def empty_runner():
        return dict(planId=None,exerciseIndex=0,setIndex=0,roundIndex=0,status='idle',restUntil=0)

    def capabilities(self):
        link=self.parent.link
        advertised=link.capabilities() if link and hasattr(link,'capabilities') else {}
        sample,received,error=link.snapshot() if link and hasattr(link,'snapshot') else (None,0,None)
        fresh=bool(sample) and not error and time.monotonic()-received<=.5
        enabled=fresh and sample.get('hardwareEnabled') is True and advertised.get('core')==2 and advertised.get('maxPowerW',0)>0
        modes=[m for i,m in enumerate(MODES) if enabled and advertised.get('modeMask',0)&(1<<i) and m!='isometric']
        cap=TEST_FORCE_N if getattr(self.parent,'test_limit',True) else MAX_FORCE      # the test limit switch (service.py)
        maximum=min(cap,(sample.get('maxForceLb',0)*4.4482216152605)) if link and sample else MAX_FORCE if not link else 0
        return dict(schemaVersion=2,modes=MODES,simulation=self.parent.link is None,
            hardwareEnabled=bool(modes),physicalVerified=False,maxForceN=maximum,maxTravelM=3,
            testingCeilingN=TEST_FORCE_N,testLimitOn=getattr(self.parent,'test_limit',True),
            hardwareModes=modes,forceSource='simulated' if not self.parent.link else 'torque-estimate',
            advancedCore=advertised.get('core',0),maxPowerW=advertised.get('maxPowerW',0),
            limitation='Serial modes require device-advertised commissioning; force is not a load-cell measurement.',
            nativeMobile=False,cloud=False,twin=True,twinHardware=False,forceLimitPerAxis=True,
            twinModes=[m for m in MODES if m not in ['custom','sled']])

    def snapshot(self):
        return copy.deepcopy(dict(schemaVersion=2,transport=self.parent.transport,state=self.state,
            owner=self.owner,fault=self.fault,profile=self.profile,telemetry=self.telemetry,
            capabilities=self.capabilities(),run=self.run,preferences=self.preferences,runner=self.runner_info(),
            setup=self.parent.setup_status()))

    def idle(self):
        if self.state!='disarmed' or self.run or self.parent.state!='disarmed' or self.parent.session:
            raise ApiError('Finish the current set before editing',409)

    def runner_info(self):
        result=copy.deepcopy(self.runner)
        plan=next((x for x in self.store.get('plans',[]) if x['id']==self.runner['planId']),None)
        result.update(plan=plan,selectedSet=None,exerciseName=None)
        if plan and self.runner['status']!='complete':
            e=plan['exercises'][min(self.runner['exerciseIndex'],len(plan['exercises'])-1)]
            result['selectedSet']=e['sets'][min(self.runner['setIndex'],len(e['sets'])-1)]
            result['exerciseName']=e['name']
        return result

    def advance(self, rest=0):
        info=self.runner_info(); plan=info['plan']
        if not plan: return
        r=self.runner; e=plan['exercises'][r['exerciseIndex']]
        r['setIndex']+=1
        if r['setIndex']>=len(e['sets']):
            r['setIndex']=0; r['exerciseIndex']+=1
            if r['exerciseIndex']>=len(plan['exercises']):
                r['exerciseIndex']=0; r['roundIndex']+=1
        r['status']='complete' if r['roundIndex']>=plan['rounds'] else 'ready'
        r['restUntil']=time.time()+rest if rest else 0
        self.store.put('runner',r)

    def runner_action(self,raw):
        self.idle(); obj(raw,['action','planId'],['action'])
        action=raw['action']
        if action=='clear': self.runner=self.empty_runner()
        elif action in {'select','restart'}:
            ident=raw.get('planId',self.runner['planId'])
            if not any(p['id']==ident for p in self.store.get('plans',[])):
                raise ApiError('Plan not found',404)
            self.runner={**self.empty_runner(),'planId':ident,'status':'ready'}
        elif action in {'next','skip'}:
            if not self.runner['planId'] or self.runner['status']=='complete':raise ApiError('No pending plan set',409)
            self.advance()
        elif action=='redo':
            info=self.runner_info(); p=info['plan']
            if not p:raise ApiError('No plan selected',409)
            r=self.runner
            if r['status']=='complete':
                r.update(roundIndex=p['rounds']-1,exerciseIndex=len(p['exercises'])-1,setIndex=len(p['exercises'][-1]['sets'])-1)
            elif r['setIndex']>0:r['setIndex']-=1
            elif r['exerciseIndex']>0:
                r['exerciseIndex']-=1;r['setIndex']=len(p['exercises'][r['exerciseIndex']]['sets'])-1
            elif r['roundIndex']>0:
                r['roundIndex']-=1;r['exerciseIndex']=len(p['exercises'])-1;r['setIndex']=len(p['exercises'][-1]['sets'])-1
            r.update(status='ready',restUntil=0)
        else:raise ApiError('Unknown runner action')
        self.store.put('runner',self.runner);return self.runner_info()

    def set_preferences(self,raw):
        self.idle();obj(raw,DEFAULT_PREFS)
        p={**self.preferences,**raw}
        if p['units'] not in ['lb','kg'] or p['distanceUnit'] not in ['m','ft']:raise ApiError('Invalid units')
        if p['topology'] not in ['single','twin']:raise ApiError('Invalid topology')
        for key in ['sound','haptics','childLock']:
            if type(p[key]) is not bool:raise ApiError(f'{key} must be boolean')
        p['displayName']=text(p['displayName'],'displayName')
        p['autoSleepS']=number(p['autoSleepS'],0,86400,'autoSleepS',True)
        p['userLimitN']=number(p['userLimitN'],0,MAX_FORCE,'userLimitN')
        for key,low,high in [('increments',.1,100),('smartPinsN',0,MAX_FORCE)]:
            if not isinstance(p[key],list) or len(p[key])!=3:raise ApiError(f'{key} requires three values')
            p[key]=[number(v,low,high,key) for v in p[key]]
        self.preferences=p;self.store.put('preferences',p);return p

    def validate_plan(self,p):
        obj(p,['id','name','rounds','exercises'],['id','name','exercises'])
        out=dict(id=text(p['id'],'plan id',128),name=text(p['name'],'plan name'),rounds=number(p.get('rounds',1),1,30,'rounds',True),exercises=[])
        if not isinstance(p['exercises'],list) or not 1<=len(p['exercises'])<=50:raise ApiError('Plan needs 1–50 exercises')
        for e in p['exercises']:
            obj(e,['id','name','sets'],['id','name','sets'])
            item=dict(id=text(e['id'],'exercise id',128),name=text(e['name'],'exercise name'),sets=[])
            if not isinstance(e['sets'],list) or not 1<=len(e['sets'])<=50:raise ApiError('Exercise needs 1–50 sets')
            for s in e['sets']:
                obj(s,['profile','reps','durationS','restS'],['profile'])
                prof=normalize_profile(s['profile'])
                reps=number(s.get('reps',prof['repTarget']),0,1000,'reps',True)
                duration=number(s.get('durationS',prof['durationS']),0,7200,'durationS')
                prof.update(repTarget=reps,durationS=duration)
                prof=normalize_profile(prof)
                item['sets'].append(dict(profile=prof,reps=reps,durationS=duration,restS=number(s.get('restS',60),0,3600,'restS')))
            out['exercises'].append(item)
        distinct(out['exercises']);return out

    def command(self,raw):
        obj(raw,['action','clientId'],['action','clientId'])
        client=self.parent.client(raw); action=raw['action'];now=self.parent.clock()
        if action=='start':
            new_run=self.run is None
            if self.parent.state!='disarmed' or self.parent.session:raise ApiError('Finish the legacy set before starting advanced training',409)
            if self.state!='disarmed':raise ApiError('Disarm or clear fault before starting',409)
            if self.session_owner and self.session_owner!=client:raise ApiError('Another client owns this unfinished set',409)
            if self.run and self.telemetry.get('completed'):raise ApiError('Finish the completed set before starting again',409)
            if self.preferences['childLock'] and now>=self.unlock_until:raise ApiError('Child lock: hold Unlock before starting',409)
            # Checked before a run is created, so a refusal leaves no half-started set.
            if not self.parent.zeroed():raise ApiError(ZERO_FIRST,409)
            if not self.run:
                if self.sample_count>=MAX_STORED_SAMPLES:
                    raise ApiError('Sample storage limit reached; export and remove old sets before training',409)
                info=self.runner_info()
                if info['plan'] and info['status']=='complete':raise ApiError('Restart or clear the completed plan',409)
                if info['restUntil']>time.time():raise ApiError('Rest interval is still active',409)
                if info['selectedSet']:
                    self.profile=copy.deepcopy(info['selectedSet']['profile'])
                required=[self.profile['forceN'],self.profile.get('minForceN',0)]
                if self.profile['returnPolicy']=='weight':required.append(self.profile['returnForceN'])
                if max(required)>self.preferences['userLimitN']:
                    raise ApiError('Profile exceeds your configured force limit',409)
                caps=self.capabilities()
                if self.parent.link:
                    if self.preferences['topology']!='single':raise ApiError('Twin hardware transport is not commissioned',409)
                    if self.profile['mode'] not in caps['hardwareModes']:raise ApiError('Requested serial mode is not commissioned',409)
                    if max(required)>caps['maxForceN']:raise ApiError('Profile exceeds commissioned device force limit',409)
                if self.preferences['topology']=='twin' and self.profile['mode'] in ['custom','sled']:
                    raise ApiError('Custom and Sled are not available in Twin simulation',409)
                self.engine=TrainingEngine(self.profile,max_force_n=min(self.preferences['userLimitN'],caps['maxForceN']))
                self.peer_engine=TrainingEngine(self.profile,max_force_n=self.preferences['userLimitN']) if self.preferences['topology']=='twin' else None
                self.twin_peak_power=0
                self.telemetry={};self.sequence=0;self.last_rep=0;self.rep_start=0.;self.rep_samples=[];self.sim_time=0.
                self.run=dict(id=str(uuid.uuid4()),startedAt=utc(),finishedAt=None,status='running',profile=copy.deepcopy(self.profile),
                    telemetry={},summary={},exerciseName=info['exerciseName'],planId=info['planId'],
                    exerciseIndex=info['exerciseIndex'],setIndex=info['setIndex'],roundIndex=info['roundIndex'],
                    topology=self.preferences['topology'],
                    transport=self.parent.transport,forceSource='simulated' if not self.parent.link else 'torque-estimate',
                    quality=['simulated motion and force; not measured hardware'] if not self.parent.link else ['command-derived force; not measured rope force'])
            if self.parent.link:
                caps=self.capabilities()
                if self.profile['mode'] not in caps['hardwareModes']:raise ApiError('Requested serial mode is not commissioned',409)
                try:
                    if new_run:self.parent._send('configure_v2',profile=self.profile,forceLimitN=min(self.preferences['userLimitN'],caps['maxForceN']))
                    self.parent._send('arm')
                    self.state_fence=time.monotonic();self.last_hardware_sample=0.;self.last_heartbeat=now
                except ApiError:
                    self.stop('Controller refused advanced arm');raise
            self.unlock_until=0;self.owner=self.session_owner=client;self.lease=now+1.5;self.state='running';self.run['status']='running'
            if self.parent.link:self.state='arming'
            if self.runner['planId']:self.runner['status']='running';self.store.put('runner',self.runner)
            self.store.save(self.run)
        elif action=='keepalive':
            if self.owner!=client or self.state not in {'running','arming'}:raise ApiError('Client does not own active set',409)
            if now>=self.lease:
                self.stop('Control connection expired');raise ApiError('Control connection expired',409)
            self.lease=now+1.5
        elif action=='stop':self.stop()
        elif action=='reset':
            if self.state in {'running','arming'}:raise ApiError('Stop before resetting',409)
            if self.session_owner and self.session_owner!=client:raise ApiError('Another client owns unfinished set',409)
            if self.run:self.finish(client,advance=False,status='interrupted')
            if self.parent.link:self.parent._send('reset')
            self.fault=None;self.state='disarmed'
        elif action=='finish':return self.finish(client)
        elif action=='unlock':
            if self.state!='disarmed':raise ApiError('Disarm before unlocking',409)
            self.unlock_until=now+10
        else:raise ApiError('Unknown command')
        return self.snapshot()

    def stop(self, fault=None):
        self.owner=None;self.lease=0;self.state='fault' if fault else ('fault' if self.fault else 'disarmed')
        if fault:
            self.fault=fault
            if not self.parent.link:self.parent.sim.referenced=False # as on the MCU, a fault clears the zero
        if self.run:
            self.run.update(status='paused',telemetry=copy.deepcopy(self.telemetry));self.store.save(self.run)
        if self.telemetry:
            self.telemetry.update(forceN=0,powerW=0,velocityMps=0)
        if self.engine:
            self.engine.force=0
        if self.peer_engine:self.peer_engine.force=0
        for axis in self.telemetry.get('axes',[]):axis.update(forceN=0,powerW=0,velocityMps=0)
        if self.parent.link and self.run:
            try:self.parent._send('stop');self.state_fence=time.monotonic()
            except ApiError as exc:self.state='fault';self.fault=str(exc)
        # Stop all views immediately; advanced currently never sends serial force.
        if self.parent.state in {'running','arming'}:self.parent._halt();self.parent.state='disarmed'

    def finish(self,client,advance=True,status='completed'):
        if self.session_owner and self.session_owner!=client:raise ApiError('Another client owns unfinished set',409)
        self.stop();saved=None
        if self.run:
            if self.fault:status='interrupted'
            saved=copy.deepcopy(self.run);saved.update(status=status,finishedAt=utc(),telemetry=copy.deepcopy(self.telemetry),summary=copy.deepcopy(self.telemetry))
            saved['summary'].update(durationSeconds=self.telemetry.get('elapsedS',0),reps=self.telemetry.get('reps',0),workJ=self.telemetry.get('positiveWorkJ',0))
            self.store.save(saved)
            if advance and self.runner['planId']:
                info=self.runner_info();self.advance(info['selectedSet']['restS'] if info['selectedSet'] else 0)
        self.run=None;self.engine=self.peer_engine=None;self.owner=self.session_owner=None
        return dict(saved=saved,state=self.snapshot())

    def tick(self,dt):
        if self.state not in {'running','arming'}:
            if self.parent.link and self.run:
                sample,received,error=self.parent.link.snapshot()
                if self.state!='fault' and (error or not sample or time.monotonic()-received>.5):
                    self.stop(error or 'Controller telemetry expired while paused')
                elif received>self.state_fence and sample and sample['state']=='fault' and self.state!='fault':
                    self.stop(sample.get('fault') or 'Controller fault while paused')
                elif received>self.state_fence and sample and sample['state'] in {'running','arming'}:
                    self.stop('Controller active without advanced control lease')
            return
        if self.parent.clock()>=self.lease:self.stop('Control connection expired; explicit restart required');return
        if dt<=0:return
        if self.sequence>=MAX_RUN_SAMPLES or self.sample_count>=MAX_STORED_SAMPLES:
            self.stop('Recording limit reached; finish and export this set');return
        if self.parent.link:
            sample,received,error=self.parent.link.snapshot()
            if error or not sample or time.monotonic()-received>.5:
                self.stop(error or 'Controller telemetry expired');return
            if self.parent.clock()-self.last_heartbeat>=.2:
                try:self.parent._send('heartbeat');self.last_heartbeat=self.parent.clock()
                except ApiError as exc:self.stop(str(exc));return
            if received<=self.state_fence or received<=self.last_hardware_sample:return
            if sample['state']=='fault':self.stop(sample.get('fault') or 'Controller fault');return
            if sample.get('advancedMode')!=self.profile['mode']:
                self.stop('Controller advanced profile mismatch');return
            if sample.get('advancedState') in {'slip','fault'}:
                self.stop(sample.get('advancedReason') or 'Controller advanced protection latched');return
            if sample['state']=='disarmed':
                self.stop()
                if sample.get('advancedComplete'):
                    self.telemetry.update(completed=True,completionReason=sample.get('advancedReason') or 'controller-complete')
                return
            if sample['state']!='running':return
            self.state='running'
            dt=min(.1,max(.001,received-self.last_hardware_sample)) if self.last_hardware_sample else .05
            self.last_hardware_sample=received
        self.sim_time+=dt
        p=self.profile;t=self.sim_time%2.7
        if t<1:u=t;pos=p['travelM']*u*u*(3-2*u);vel=p['travelM']*6*u*(1-u)
        elif t<1.2:pos=p['travelM'];vel=0
        else:u=(t-1.2)/1.5;pos=p['travelM']*(1-u*u*(3-2*u));vel=-p['travelM']*6*u*(1-u)/1.5
        pos+=p['startM'];measured=None
        if p['autoLoad'] and not self.engine.loaded:
            # Demonstrate moving into position then holding steadily, rather than
            # feeding an endlessly moving fake handle into the stability detector.
            offset=min(.1,3-p['startM'])
            u=min(1,self.sim_time/.4)
            pos=p['startM']+offset*u
            vel=offset/.4 if u<1 else 0
        if p['mode']=='isometric':
            pos=p['isometricPositionM'];vel=0;measured=p['forceN']*min(1,self.sim_time/.3)*(0.92+.08*math.sin(self.sim_time*2))
        if self.parent.link:
            pos=sample['positionM'];vel=sample['velocityMps'];measured=sample['forceLb']*4.4482216152605
        result=self.engine.step(dt,pos,vel,measured_force_n=measured)
        result.update(positionM=pos,velocityMps=vel,forceSource='simulated',quality='simulated motion and force')
        if self.parent.link:
            states=dict(idle='idle',waiting='positioning',active='running',assisted='assisting',slip='slip-limited',complete='complete',fault='fault')
            states['lane-recovery']='lane-recovery'
            result.update(forceN=measured,forceSource='torque-estimate',quality='Command-derived force; not measured rope force',
                controlState=states.get(sample.get('advancedState'),'fault'),reps=sample.get('advancedReps',result['reps']),
                distanceM=sample.get('advancedDistanceM',result['distanceM']),completed=sample.get('advancedComplete',False),
                completionReason=sample.get('advancedReason'),fault=sample.get('fault') or result.get('fault'),
                elapsedS=sample.get('advancedElapsedS',result['elapsedS']),romM=sample.get('advancedRomM',result['romM']),
                powerW=sample.get('advancedPowerW',result['powerW']),positiveWorkJ=sample.get('advancedPositiveWorkJ',result['positiveWorkJ']),
                negativeWorkJ=sample.get('advancedNegativeWorkJ',result['negativeWorkJ']))
            result.update(sledLane=sample.get('advancedSledLane',0),laneRecoveryS=sample.get('advancedLaneRecoveryS',0))
        if result.get('isometric'):
            result['isometric'].update(quality='Simulated force input; not a measured strength assessment',qualified=False)
        if self.peer_engine:
            # Two local reference engines demonstrate atomic ownership and bilateral
            # records. This is not a transport for two physical machines.
            peer_pos=p['startM']+(pos-p['startM'])*.97
            peer=self.peer_engine.step(dt,peer_pos,vel*.97,measured_force_n=measured*.95 if measured is not None else None)
            peer.update(positionM=peer_pos,velocityMps=vel*.97,forceSource='simulated',quality='simulated right axis')
            if peer.get('isometric'):peer['isometric'].update(quality='Simulated force input',qualified=False)
            left=copy.deepcopy(result);left['axis']='left';peer['axis']='right'
            result['axes']=[left,peer]
            for key in ['forceN','powerW','positiveWorkJ','negativeWorkJ']:
                result[key]=left.get(key,0)+peer.get(key,0)
            self.twin_peak_power=max(self.twin_peak_power,result['powerW'])
            result['peakPowerW']=self.twin_peak_power
            result['reps']=min(left['reps'],peer['reps'])
            result['completed']=left['completed'] and peer['completed']
            result['distanceM']=(left['distanceM']+peer['distanceM'])/2
            result['twinMetrics']=dict(forceImbalancePercent=100*abs(left['forceN']-peer['forceN'])/max(1,left['forceN'],peer['forceN']),
                leftReps=left['reps'],rightReps=peer['reps'],leftRomM=left['romM'],rightRomM=peer['romM'],quality='simulated bilateral data')
            if peer.get('fault') or peer.get('controlState')=='slip-limited':
                result['fault']=peer.get('fault') or 'Right axis slip response';result['controlState']='fault'
        self.telemetry=result;self.sequence+=1
        sample=dict(seq=self.sequence,**{k:result.get(k) for k in ['elapsedS','positionM','velocityMps','forceN','powerW',
            'reps','positiveWorkJ','negativeWorkJ','distanceM','phase','controlState','forceSource']})
        if self.peer_engine:
            sample.update(forceLeftN=result['axes'][0]['forceN'],forceRightN=result['axes'][1]['forceN'],
                positionLeftM=pos,positionRightM=peer_pos)
        self.rep_samples.append(sample)
        rep=None;reps=int(result.get('reps',0))
        if result.get('rep') and reps>self.last_rep:
            rep=dict(result['rep'],seq=reps,quality='torque-estimate' if self.parent.link else 'simulated')
            self.rep_start=result.get('elapsedS',0);self.rep_samples=[];self.last_rep=reps
        elif reps>self.last_rep:
            rep=dict(seq=reps,elapsedS=result.get('elapsedS',0),durationS=result.get('elapsedS',0)-self.rep_start,
                romM=max(x['positionM'] for x in self.rep_samples)-min(x['positionM'] for x in self.rep_samples),
                peakPowerW=max(x.get('powerW',0) for x in self.rep_samples),peakVelocityMps=max(abs(x['velocityMps']) for x in self.rep_samples),
                quality='torque-estimate' if self.parent.link else 'simulated')
            self.rep_start=result.get('elapsedS',0);self.rep_samples=[];self.last_rep=reps
        self.rep_samples=self.rep_samples[-3000:]
        self.run.update(telemetry=copy.deepcopy(result),summary=copy.deepcopy(result))
        self.store.save(self.run,sample,rep)
        self.sample_count+=1
        if result.get('fault') or result.get('controlState') in {'fault','slip-limited'}:
            self.stop(result.get('fault') or 'Slip response latched; inspect and reset')
        elif result.get('completed'):self.stop()

    def get(self,path):
        with self.parent.lock:
            if path=='state':return self.snapshot()
            if path=='preferences':return copy.deepcopy(self.preferences)
            if path=='calibration':return {'records':self.store.get('scaleCalibrations',[]),'automaticallyApplied':False}
            if path=='runner':return self.runner_info()
            if path in ['plans','curves','exercises']:return {path:self.store.get(path,[])}
            if path=='history':return {'sets':self.store.history()}
            if path.startswith('history/'):
                row=self.store.detail(path[8:])
                if row is None:raise ApiError('Set not found',404)
                return row
            if path.startswith('export/'):
                row=self.store.detail(path[7:])
                if row is None:raise ApiError('Set not found',404)
                out=io.StringIO(newline='');writer=csv.writer(out)
                keys=['seq','elapsedS','positionM','velocityMps','forceN','powerW','reps','positiveWorkJ','negativeWorkJ','forceSource',
                    'forceLeftN','forceRightN','positionLeftM','positionRightM']
                writer.writerow(['set_id','mode','exercise',*keys])
                # Prefix spreadsheet formula-like exercise names, never execute exported cells.
                name=row.get('exerciseName') or ''
                if name[:1] in '=+-@\t\r':name="'"+name
                for s in self.store.samples(row['id']):writer.writerow([row['id'],row['profile']['mode'],name,*[s.get(k,'') for k in keys]])
                return {'filename':f"joulvo-{row['id']}.csv",'csv':out.getvalue()}
            if path.startswith('share/'):
                p=next((p for p in self.store.get('plans',[]) if p['id']==path[6:]),None)
                if not p:raise ApiError('Plan not found',404)
                return dict(schemaVersion=2,kind='kinetiq-plan',plan=p)
            if path.startswith('qr/'):
                return qr_plan(self.get('share/'+path[3:]))
            if path=='diagnostics':return dict(schemaVersion=2,transport=self.parent.transport,capabilities=self.capabilities(),
                state=self.state,fault=self.fault,recoveredSets=self.recovered,storedSets=len(self.store.history()),
                storedSamples=self.sample_count,maxStoredSamples=MAX_STORED_SAMPLES,maxSamplesPerSet=MAX_RUN_SAMPLES,
                samplePeriodS=.02,forceSource='simulated' if not self.parent.link else 'unavailable',
                firmwarePhysicalVerified=False,cloudEnabled=False)
            raise ApiError('Not found',404)

    def post(self,path,raw):
        with self.parent.lock:
            if path=='command':return self.command(raw)
            if path=='preferences':return self.set_preferences(raw)
            if path=='calibration':
                self.idle();record=scale_record(raw)
                records=self.store.get('scaleCalibrations',[])
                if len(records)>=100:raise ApiError('Calibration archive full; export before further commissioning',409)
                self.store.put('scaleCalibrations',records+[record]);return record
            if path=='capture-start':
                self.idle();obj(raw,[])
                if not self.parent.link:raise ApiError('Capture needs a physical encoder; enter an offset for simulation',409)
                sample,received,error=self.parent.link.snapshot()
                if error or not sample or time.monotonic()-received>.25 or sample.get('encoderFresh') is not True or sample.get('referenced') is not True or sample.get('state')!='disarmed':
                    raise ApiError('Fresh referenced idle encoder required',409)
                position=number(sample.get('positionM'),0,2.95,'positionM')
                if abs(number(sample.get('velocityMps'),-10,10,'velocityMps'))>.005:raise ApiError('Hold the cable stationary',409)
                p=normalize_profile({**self.profile,'startM':position})
                self.profile=p;self.store.put('profile',p);return p
            if path=='runner':return self.runner_action(raw)
            if path=='profile':
                self.idle();p=normalize_profile(raw)
                self.profile=p;self.store.put('profile',p);return p
            if path=='plans':
                self.idle();plans=distinct([self.validate_plan(p) for p in collection(raw,'plans',100)])
                self.store.put('plans',plans)
                # A changed plan invalidates the old positional cursor.
                self.runner=self.empty_runner();self.store.put('runner',self.runner);return {'plans':plans}
            if path=='exercises':
                items=[]
                for e in collection(raw,'exercises',200):
                    obj(e,['id','name','category'],['id','name','category'])
                    items.append(dict(id=text(e['id'],'id',128),name=text(e['name'],'name'),category=text(e['category'],'category')))
                self.store.put('exercises',distinct(items));return {'exercises':items}
            if path=='curves':
                items=[]
                for c in collection(raw,'curves',200):
                    obj(c,['id','name','profile'],['id','name','profile'])
                    p=normalize_profile(c['profile'])
                    if p['mode']!='custom':raise ApiError('Curve profile must use custom mode')
                    items.append(dict(id=text(c['id'],'id',128),name=text(c['name'],'name'),profile=p))
                self.store.put('curves',distinct(items));return {'curves':items}
            if path=='import':
                if isinstance(raw,dict) and set(raw)=={'payload'}:
                    raw=decode_plan(raw['payload'])
                self.idle();obj(raw,['schemaVersion','kind','plan'],['schemaVersion','kind','plan'])
                if raw['schemaVersion']!=2 or raw['kind']!='kinetiq-plan':raise ApiError('Unsupported shared plan version')
                p=self.validate_plan(raw['plan']);p['id']=str(uuid.uuid4())
                plans=self.store.get('plans',[])
                if len(plans)>=100:raise ApiError('Plan library full')
                plans.append(p);self.store.put('plans',plans);return {'plan':p}
            if path=='history/delete':
                obj(raw,['id'],['id']);ident=text(raw['id'],'id',128)
                if self.run and self.run['id']==ident:raise ApiError('Finish active set before deletion',409)
                self.store.delete(ident);self.sample_count=self.store.sample_count();return {'deleted':ident}
            raise ApiError('Not found',404)

    def close(self):
        if self.run:
            self.stop();self.run.update(status='interrupted',finishedAt=utc(),interruption='Service shutdown')
            self.store.save(self.run)
