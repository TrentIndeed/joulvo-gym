"""Independent training models, SI units, written for this project; not taken from another product.

This module has no I/O and cannot arm hardware. Force estimates and synthetic
metrics must retain their provenance at the service boundary.
"""
import copy
import math
from .model import ApiError, number

MODES_V2 = ('weight', 'band', 'damper', 'isokinetic', 'isometric', 'custom', 'row', 'ski', 'sled')
MAX_FORCE_N = 889.644           # 200 lb
DEFAULT_PROFILE_V2 = dict(
    schemaVersion=2, name='Weight', mode='weight', forceN=8.896443230521, travelM=.6,
    startM=0., repTarget=0, durationS=0., eccentricPercent=0., chainPercent=0.,
    inverseChain=False, mountainPercent=0., bandCurve='power', bandExponent=2.2,
    bandInverse=False, learnRom=False, speedMps=.5, returnPolicy='same',
    returnForceN=4.4482216152605, returnSpeedMps=.5, eccentricHold=False, damperNsM=100.,
    minForceN=0., curve=[[0., 0.], [1., 1.]], curveMaxN=13.3446648457815,
    isometricPositionM=.3, bodyMassKg=75., cardioLevel=3, distanceTargetM=0.,
    sledMassKg=50., autoLoad=False, autoUnloadHoldS=0., assistAfterS=0.,
    slipProtection=True, accessoryForceN=0., feel='normal')


def normalize_profile(raw):
    if not isinstance(raw, dict) or set(raw)-set(DEFAULT_PROFILE_V2):
        raise ApiError('Invalid v2 profile fields')
    p = copy.deepcopy(DEFAULT_PROFILE_V2)
    p.update(copy.deepcopy(raw))
    if type(p['schemaVersion']) is not int or p['schemaVersion'] != 2:
        raise ApiError('Profile schemaVersion must be 2')
    if not isinstance(p['name'], str) or not 1 <= len(p['name'].strip()) <= 80:
        raise ApiError('Profile name must contain 1–80 characters')
    p['name'] = p['name'].strip()
    for key, allowed in dict(mode=MODES_V2, returnPolicy=('same','weight','speed'),
                              bandCurve=('power','log'), feel=('normal','intense')).items():
        if not isinstance(p[key], str) or p[key] not in allowed:
            raise ApiError(f'Invalid {key}')
    for key in ('inverseChain','bandInverse','learnRom','eccentricHold','autoLoad','slipProtection'):
        if type(p[key]) is not bool:
            raise ApiError(f'{key} must be boolean')
    ranges = dict(forceN=(0,MAX_FORCE_N),travelM=(.05,3),startM=(0,2.95),
        repTarget=(0,999),durationS=(0,3600),eccentricPercent=(-100,300),
        chainPercent=(0,300),mountainPercent=(0,300),bandExponent=(.2,8),
        speedMps=(.05,2),returnForceN=(0,MAX_FORCE_N),returnSpeedMps=(.05,2),
        damperNsM=(0,2000),minForceN=(0,MAX_FORCE_N),curveMaxN=(0,MAX_FORCE_N),
        isometricPositionM=(0,3),bodyMassKg=(1,400),cardioLevel=(1,10),
        distanceTargetM=(0,100000),sledMassKg=(0,500),autoUnloadHoldS=(0,120),
        assistAfterS=(0,10),accessoryForceN=(0,30))
    for key,(lo,hi) in ranges.items():
        p[key] = number(p[key],lo,hi,key,key in ('repTarget','cardioLevel'))
    if p['startM']+p['travelM'] > 3.000001:
        raise ApiError('Start plus travel exceeds the 3 m simulation envelope')
    if p['minForceN'] > p['curveMaxN']:
        raise ApiError('Minimum force exceeds curve maximum')
    if p['mode']=='band' and p['curveMaxN'] < p['forceN']:
        raise ApiError('Band maximum must be at least its base force')
    if p['inverseChain'] and p['mountainPercent']:
        raise ApiError('Inverse chain and Mountain cannot be combined')
    points=p['curve']
    if not isinstance(points,list) or not 2<=len(points)<=64:
        raise ApiError('Curve requires 2–64 normalized points')
    normalized=[]
    for point in points:
        if not isinstance(point,list) or len(point)!=2:
            raise ApiError('Each curve point must be [position, force]')
        x=number(point[0],0,1,'curve position'); y=number(point[1],0,1,'curve force')
        if normalized and x<=normalized[-1][0]:
            raise ApiError('Curve positions must strictly increase')
        normalized.append([x,y])
    if normalized[0][0]!=0 or normalized[-1][0]!=1:
        raise ApiError('Curve must span positions 0 through 1')
    p['curve']=normalized
    return p


def _clamp(value, low=0., high=1.):
    return min(high,max(low,value))


def _curve(points,x):
    for (x0,y0),(x1,y1) in zip(points,points[1:]):
        if x<=x1:
            return y0+(y1-y0)*(x-x0)/(x1-x0)
    return points[-1][1]


def evaluate_force(profile, position_m, velocity_mps, returning=False, max_force_n=MAX_FORCE_N):
    """Bounded desired cable tension. Does not claim physical force regulation."""
    if not all(math.isfinite(x) for x in (position_m,velocity_mps,max_force_n)) or max_force_n<0:
        raise ApiError('Non-finite or invalid control input')
    p=profile; x=_clamp((position_m-p['startM'])/p['travelM']); v=abs(velocity_mps)
    mode=p['mode']; f=p['forceN']
    if mode=='weight':
        chain_x=1-x if p['inverseChain'] else x
        f *= 1+p['chainPercent']/100*chain_x+p['mountainPercent']/100*4*x*(1-x)
    elif mode=='band':
        bx=1-x if p['bandInverse'] else x
        y=bx**p['bandExponent'] if p['bandCurve']=='power' else math.log1p(9*bx)/math.log(10)
        f=p['forceN']+(p['curveMaxN']-p['forceN'])*y
    elif mode=='custom':
        f=p['minForceN']+(p['curveMaxN']-p['minForceN'])*_curve(p['curve'],x)
    elif mode=='damper': f=p['minForceN']+p['damperNsM']*v
    elif mode=='isokinetic':
        f=p['minForceN']+400*max(0,p['returnSpeedMps']-v if returning else v-p['speedMps'])
    elif mode=='isometric':
        f=max(0,p['forceN']+1000*(position_m-p['isometricPositionM'])+80*velocity_mps)
    elif mode in ('row','ski'):
        f=p['minForceN']+(20*p['cardioLevel'])*v*v if not returning else p['minForceN']
    elif mode=='sled': f=p['sledMassKg']*9.80665*.3+10*v if not returning else p['minForceN']
    if returning:
        if p['returnPolicy']=='weight': f=p['returnForceN']
        elif p['returnPolicy']=='speed': f=p['minForceN']+400*max(0,p['returnSpeedMps']-v)
        f *= 1+p['eccentricPercent']/100
    return _clamp(f,0,max_force_n)


class TrainingEngine:
    """Stateful reference model. Only called while the owning service runs a set.

    Slip handling reduces requested tension; it is not a qualified active brake.
    Accessory support exists only inside a deliberately started run, never idle.
    """
    def __init__(self,profile,max_force_n=MAX_FORCE_N):
        self.profile=normalize_profile(profile)
        self.max_force_n=number(max_force_n,0,MAX_FORCE_N,'max_force_n')
        self.reset()

    def reset(self):
        self.elapsed=self.active_elapsed=self.force=self.positive_work=self.negative_work=0.
        self.distance=self.peak_speed=self.peak_power=0.
        self.reps=0;self.phase='hold';self.last_position=None;self.previous_return=False
        self.excursion=0.;self.rep_min=self.profile['startM'];self.rep_max=self.profile['startM']
        self.rep_started=0.;self.rep_peak_power=0.;self.rep_peak_speed=0.;self.rep_work=0.
        self.rep_records=[];self.rep_ranges=[];self.stable=self.stalled=self.hold=0.
        self.loaded=not self.profile['autoLoad'];self.completed=False;self.reason=None
        self.slipped=False;self.fault=None;self.learned_rom=None;self.sled_lane=0
        self.lane_pause=0.;self.lane_started=0.;self.lane_work=0.;self.lane_splits=[]
        self.iso=[];self.iso_onset=None;self.iso_peak_time=0.;self.iso_peak=0.;self.samples=0

    def step(self,dt,position_m,velocity_mps,measured_force_n=None):
        values=(dt,position_m,velocity_mps)
        if not all(isinstance(v,(int,float)) and not isinstance(v,bool) and math.isfinite(v) for v in values) or not 0<dt<=.1:
            self.fault='invalid_sample';self.force=0.
            return self._result('fault',None)
        if measured_force_n is not None and (not isinstance(measured_force_n,(int,float)) or isinstance(measured_force_n,bool) or not math.isfinite(measured_force_n) or measured_force_n<0):
            self.fault='invalid_force_sample';self.force=0.
            return self._result('fault',None)
        if self.fault or self.completed or self.slipped:
            self.force=0.
            return self._result('fault' if self.fault else 'complete' if self.completed else 'slip-limited',None)
        p=self.profile;self.elapsed+=dt;self.samples+=1
        if position_m < -.01 or position_m>3.01 or abs(velocity_mps)>5:
            self.fault='simulation_envelope';self.force=0.
            return self._result('fault',None)
        if self.lane_pause>0:
            self.lane_pause=max(0,self.lane_pause-dt);self.force=0.
            self.last_position=position_m
            return self._result('lane-recovery',None)
        returning=velocity_mps<-.02 or (abs(velocity_mps)<=.02 and self.previous_return)
        self.phase='return' if velocity_mps<-.02 else 'pull' if velocity_mps>.02 else 'hold'
        if abs(velocity_mps)>.02: self.previous_return=returning
        self.peak_speed=max(self.peak_speed,abs(velocity_mps))
        if not self.loaded:
            self.stable=self.stable+dt if abs(velocity_mps)<.02 and position_m>p['startM']+.05 else 0.
            self.last_position=position_m
            if self.stable<3:
                self.force=0.;return self._result('positioning',None)
            self.loaded=True
        self.active_elapsed+=dt
        if p['slipProtection'] and velocity_mps < -1.5 and self.force>133.446:
            self.slipped=True;self.force=0.;return self._result('slip-limited',None)
        effective=dict(p)
        if self.learned_rom: effective['travelM']=self.learned_rom
        desired=evaluate_force(effective,position_m,velocity_mps,returning,self.max_force_n)
        if p['mode']=='isokinetic' and p['eccentricHold'] and returning and abs(velocity_mps)<.02:
            desired=max(desired,min(self.max_force_n,p['returnForceN']))
        self.stalled=self.stalled+dt if abs(velocity_mps)<.02 and position_m>p['startM']+.05 else 0.
        assisting=bool(p['assistAfterS'] and self.stalled>p['assistAfterS'])
        if assisting: desired*=max(.2,1-(self.stalled-p['assistAfterS'])*.4)
        if p['mode']!='isometric': desired*=_clamp((position_m-p['startM'])/.04)
        desired=max(desired,min(p['accessoryForceN'],self.max_force_n))
        ramp=800 if p['feel']=='intense' else 400
        self.force=_clamp(self.force+_clamp(desired-self.force,-ramp*dt,ramp*dt),0,self.max_force_n)
        actual=self.force if measured_force_n is None else measured_force_n
        power=actual*velocity_mps
        self.peak_power=max(self.peak_power,max(0,power));self.positive_work+=max(0,power)*dt
        self.negative_work+=max(0,-power)*dt
        delta=0 if self.last_position is None else position_m-self.last_position
        self.distance+=max(0,delta);self.last_position=position_m
        self.excursion=max(self.excursion,position_m-p['startM'])
        self.rep_min=min(self.rep_min,position_m);self.rep_max=max(self.rep_max,position_m)
        self.rep_peak_power=max(self.rep_peak_power,max(0,power));self.rep_peak_speed=max(self.rep_peak_speed,abs(velocity_mps))
        self.rep_work+=max(0,power)*dt
        rep=None
        if p['mode']!='isometric' and returning and position_m<=p['startM']+.02 and self.excursion>=.05:
            self.reps+=1;span=self.rep_max-self.rep_min;self.rep_ranges.append(span)
            rep=dict(index=self.reps,romM=span,durationS=self.active_elapsed-self.rep_started,
                     peakPowerW=self.rep_peak_power,peakVelocityMps=self.rep_peak_speed,workJ=self.rep_work)
            self.rep_records.append(rep)
            if p['learnRom'] and self.learned_rom is None: self.learned_rom=_clamp(span,.05,3-p['startM'])
            self.excursion=0.;self.rep_min=position_m;self.rep_max=position_m;self.rep_started=self.active_elapsed
            self.rep_peak_power=self.rep_peak_speed=self.rep_work=0.
        if p['mode']=='isometric':
            # Input provenance remains explicitly unqualified. Never infer measured
            # human force from the controller's torque request.
            if self.iso_onset is None and actual>=20: self.iso_onset=self.active_elapsed
            if self.iso_onset is not None:
                t=self.active_elapsed-self.iso_onset
                self.iso.append((t,actual))
                if actual>self.iso_peak:self.iso_peak=actual;self.iso_peak_time=t
        self.hold=self.hold+dt if abs(velocity_mps)<.02 and self.excursion>=.05 else 0.
        if p['repTarget'] and self.reps>=p['repTarget']: self.reason='rep-target'
        if p['durationS'] and self.active_elapsed>=p['durationS']: self.reason='duration'
        if p['distanceTargetM'] and self.distance>=p['distanceTargetM']: self.reason='distance'
        if p['autoUnloadHoldS'] and self.hold>=p['autoUnloadHoldS']: self.reason='hold-unload'
        if self.reason:self.completed=True;self.force=0.
        next_lane=int(self.distance/12.5) if p['mode']=='sled' else 0
        if next_lane>self.sled_lane:
            self.sled_lane=next_lane
            self.lane_splits.append(dict(lane=next_lane,activeSeconds=self.active_elapsed-self.lane_started,
                                        workJ=self.positive_work-self.lane_work))
            self.lane_started=self.active_elapsed;self.lane_work=self.positive_work
            if not self.completed:self.lane_pause=3.;self.force=0.
        return self._result('complete' if self.completed else 'assisting' if assisting else 'running',rep,power,measured_force_n is not None)

    def _isometric(self):
        if not self.iso:return None
        peak=self.iso_peak;end=min(.1,self.iso[-1][0]);area=0.;end_force=self.iso[0][1]
        for (t0,f0),(t1,f1) in zip(self.iso,self.iso[1:]):
            if t0>=end:break
            t=min(t1,end);f=f0+(f1-f0)*(t-t0)/(t1-t0)
            area+=(f0+f)*(t-t0)/2;end_force=f
        complete=end>=.1
        return dict(peakForceN=peak,averageForceN=sum(f for _,f in self.iso)/len(self.iso),
          timeToPeakS=self.iso_peak_time,relativePeakPercent=100*peak/(self.profile['bodyMassKg']*9.80665),
          rfd100Ns=(end_force-self.iso[0][1])/.1 if complete else None,
          impulse100Ns=area if complete else None,sampleRateHz=self.samples/self.elapsed if self.elapsed else None,
          qualified=False,quality='Input force provenance and calibration must be verified; command estimates are not measured strength.')

    def _result(self,state,rep,power=0.,input_force=False):
        return dict(forceN=self.force,powerW=power,positiveWorkJ=self.positive_work,
            negativeWorkJ=self.negative_work,distanceM=self.distance,reps=self.reps,
            phase=self.phase,romM=sum(self.rep_ranges)/len(self.rep_ranges) if self.rep_ranges else 0.,
            peakVelocityMps=self.peak_speed,peakPowerW=self.peak_power,elapsedS=self.active_elapsed,
            completed=self.completed,completionReason=self.reason,controlState=state,
            fault=self.fault,quality='input-force-unqualified' if input_force else 'command-estimate',
            isometric=self._isometric(),rep=rep,learnedRomM=self.learned_rom,
            sledLane=self.sled_lane,laneRecoveryS=self.lane_pause,laneSplits=list(self.lane_splits),
            model='kinetiq-independent-v2')
