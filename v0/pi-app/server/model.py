"""Validated API data and deterministic, explicitly simulated training."""
import math

MODES = {'standard', 'eccentric', 'chain', 'band', 'reverse-chain'}
DEFAULT_PROFILE = dict(mode='standard', targetLb=2, returnMode='same',
                       intensityPercent=25, travelM=.6, repTarget=0)


class ApiError(Exception):
    def __init__(self, message, status=400):
        super().__init__(message)
        self.status = status


def number(value, lo, hi, name, integer=False):
    if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value):
        raise ApiError(f'{name} must be a finite number')
    if not lo <= value <= hi or (integer and int(value) != value):
        raise ApiError(f'{name} must be {"an integer " if integer else ""}between {lo} and {hi}')
    return int(value) if integer else float(value)


def profile(raw):
    if not isinstance(raw, dict) or set(raw) != set(DEFAULT_PROFILE):
        raise ApiError('Provide exactly the six profile fields')
    if not isinstance(raw['mode'], str) or raw['mode'] not in MODES:
        raise ApiError('Unknown resistance mode')
    if not isinstance(raw['returnMode'], str) or raw['returnMode'] not in MODES | {'same'}:
        raise ApiError('Unknown return mode')
    return dict(mode=raw['mode'], returnMode=raw['returnMode'],
                targetLb=number(raw['targetLb'], 0, 200, 'targetLb'),
                intensityPercent=number(raw['intensityPercent'], 0, 100, 'intensityPercent'),
                travelM=number(raw['travelM'], .05, 3, 'travelM'),
                repTarget=number(raw['repTarget'], 0, 100, 'repTarget', True))


def plan(raw):
    if not isinstance(raw, dict) or set(raw) != {'exercises'} or not isinstance(raw['exercises'], list):
        raise ApiError('Provide an exercises list')
    if len(raw['exercises']) > 50:
        raise ApiError('Maximum 50 exercises')
    result = []
    for e in raw['exercises']:
        if not isinstance(e, dict) or set(e) != {'name', 'sets', 'reps', 'restSeconds', 'loadLb'}:
            raise ApiError('Invalid exercise fields')
        if not isinstance(e['name'], str) or not e['name'].strip() or len(e['name']) > 80:
            raise ApiError('Exercise name must contain 1–80 characters')
        result.append(dict(name=e['name'].strip(), sets=number(e['sets'], 1, 20, 'sets', True),
                           reps=number(e['reps'], 1, 100, 'reps', True),
                           restSeconds=number(e['restSeconds'], 0, 600, 'restSeconds', True),
                           loadLb=number(e['loadLb'], 0, 200, 'loadLb')))
    return {'exercises': result}


def multiplier(mode, x, returning, intensity):
    x = max(0, min(1, x))
    i = intensity / 100
    if mode == 'chain': return 1 + x * i
    if mode == 'band': return 1 + x ** 2.2 * i
    if mode == 'reverse-chain': return 1 + i - x * i
    if mode == 'eccentric': return 1 + i if returning else 1
    return 1


def force(p, position, velocity):
    mode = p['returnMode'] if velocity < 0 and p['returnMode'] != 'same' else p['mode']
    return min(200, p['targetLb'] * multiplier(mode, position / p['travelM'], velocity < 0, p['intensityPercent']))


def empty_telemetry():
    return dict(time=0., positionM=0., velocityMps=0., forceLb=0., reps=0,
                averageRepM=0., peakVelocityMps=0., busVoltage=None,
                motorTempC=None, fetTempC=None)


# Zero (owner, November 10, 2026): no reference button. Find zero reels the cable in at
# low force until the knot and carabiner stop against the exit; that stall is the zero.
ZERO_FIRST = 'Find zero first: the cable reels in slowly until the carabiner stops at the exit, and that sets the zero.'

# Simulated Find zero: a demonstration of the firmware's reel-in, not a plant model.
# The real limits live in firmware/include/control_core.h (namespace homing).
HOME_FORCE_LB = .5          # firmware homing::FORCE_LB
HOME_RISE_LB_PER_S = .5     # firmware homing::RISE_LB_PER_S
HOME_STALL_S = .3           # firmware homing::STALL_TIME_S
SIM_HOME_START_M = .12      # the demonstration cable starts this far out of the exit
SIM_HOME_SPEED_MPS = .015   # below the firmware's 0.02 m/s ease-off speed


class Simulation:
    """A deterministic pull/return demonstration, never a hardware plant claim."""
    def __init__(self):
        self.referenced = False  # a boot never has a zero; only Find zero sets it
        self.homing = False
        self.home_travel = 0.
        self.reset()

    def begin_home(self):
        self.referenced, self.homing = False, True
        self.home_out, self.home_travel, self.home_force, self.home_still = SIM_HOME_START_M, 0., 0., 0.
        self.telemetry.update(positionM=self.home_out, velocityMps=0., forceLb=0.)

    def home_step(self, dt, force_cap):
        """Reel in to the exit; a stall held at the full homing force sets the zero."""
        full = min(HOME_FORCE_LB, force_cap)
        self.home_force = min(full, self.home_force + HOME_RISE_LB_PER_S * dt)
        move = min(self.home_out, SIM_HOME_SPEED_MPS * dt)
        self.home_out -= move
        self.home_travel += move
        stalled = self.home_out <= 0 and self.home_force >= full
        self.home_still = self.home_still + dt if stalled else 0.
        if self.home_still >= HOME_STALL_S:
            # The knot and carabiner are at the exit: zero here, then zero force.
            self.homing, self.referenced = False, True
            self.reset()
            return dict(self.telemetry)
        self.telemetry.update(time=self.telemetry['time'] + dt, positionM=self.home_out,
                              velocityMps=-move / dt if dt else 0., forceLb=self.home_force)
        return dict(self.telemetry)

    def reset(self):
        self.elapsed = 0.
        self.last_force = 0.
        self.peak_velocity = 0.
        self.ranges = []
        self.telemetry = empty_telemetry()

    def step(self, dt, p):
        self.elapsed += dt
        cycle = 2.7
        reps = int(self.elapsed / cycle)
        t = self.elapsed % cycle
        travel = p['travelM'] * (.7 if reps % 5 == 3 else 1)
        if t < 1:
            u = t
            pos, vel = travel * u*u*(3-2*u), travel*6*u*(1-u)
        elif t < 1.2:
            pos, vel = travel, 0.
        elif t < 2.7:
            u = (t-1.2)/1.5
            pos, vel = travel*(1-u*u*(3-2*u)), -travel*6*u*(1-u)/1.5
        desired = force(p, pos, vel)
        self.last_force += max(-80*dt, min(80*dt, desired-self.last_force))
        if reps > self.telemetry['reps']:
            self.ranges.append(p['travelM'] * (.7 if (reps-1)%5 == 3 else 1))
            self.ranges = self.ranges[-5:]
        self.peak_velocity = max(self.peak_velocity, abs(vel))
        self.telemetry.update(time=self.elapsed, positionM=pos, velocityMps=vel,
                              forceLb=self.last_force, reps=reps,
                              averageRepM=sum(self.ranges)/len(self.ranges) if self.ranges else 0.,
                              peakVelocityMps=self.peak_velocity)
        return dict(self.telemetry)

    def stop(self):
        self.homing = False  # a stopped Find zero leaves no zero
        self.last_force = 0.
        self.telemetry.update(forceLb=0., velocityMps=0.)
