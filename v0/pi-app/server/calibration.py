"""Manual external-scale evidence. Never arms a motor or changes device limits."""
import datetime
import uuid
from .model import ApiError, number

N_PER_LB = 4.4482216152605


def scale_record(raw):
    allowed={'rigId','geometryId','scaleId','resolutionLb','appliedScale','points'}
    if not isinstance(raw,dict) or set(raw)!=allowed:
        raise ApiError('Provide rigId, geometryId, scaleId, resolutionLb, appliedScale and points')
    result={}
    for key in ['rigId','geometryId','scaleId']:
        value=raw[key]
        if not isinstance(value,str) or not 1<=len(value.strip())<=160:
            raise ApiError(f'{key} needs 1–160 characters')
        result[key]=value.strip()
    resolution=number(raw['resolutionLb'],.0001,.1,'scale resolution in lb')
    applied=number(raw['appliedScale'],.5,1.5,'currently compiled forceCalibrationScale')
    points=raw['points']
    if not isinstance(points,list) or not 6<=len(points)<=30:
        raise ApiError('Record at least two readings at each of three loads (6–30 readings)')
    clean=[];groups={}
    for p in points:
        if not isinstance(p,dict) or set(p)!={'commandLb','measuredLb'}:raise ApiError('Invalid scale point')
        command=number(p['commandLb'],.5,3,'commandLb')
        measured=number(p['measuredLb'],.05,6,'measuredLb')
        if measured<10*resolution:raise ApiError('Scale resolution is too coarse for this reading')
        clean.append(dict(commandLb=command,measuredLb=measured))
        groups.setdefault(command,[]).append(measured)
    if len(groups)<3 or any(len(v)<2 for v in groups.values()) or max(groups)-min(groups)<1:
        raise ApiError('Use three distinct loads spanning at least 1 lb, with two readings per load')
    slope=sum(p['commandLb']*p['measuredLb'] for p in clean)/sum(p['commandLb']**2 for p in clean)
    proposed=applied/slope
    residual=max(abs(p['measuredLb']-slope*p['commandLb'])/(slope*p['commandLb']) for p in clean)
    if not .5<=proposed<=1.5 or residual>.1:
        raise ApiError('Readings disagree by over 10% or need excessive correction; inspect radius, friction, units and scale zero')
    result.update(id=str(uuid.uuid4()),createdAt=datetime.datetime.now(datetime.timezone.utc).isoformat(),
        resolutionLb=resolution,appliedScale=applied,points=clean,measuredPerCommand=slope,
        proposedForceCalibrationScale=proposed,maxRelativeResidual=residual,
        measuredRangeLb=[min(p['measuredLb'] for p in clean),max(p['measuredLb'] for p in clean)],
        status='recorded-pending-independent-check',automaticallyApplied=False,forceSource='manual-external-scale',
        limitation='Low-load static estimate only. Does not qualify higher loads, dynamic tension, or isometric force sensing. '
                   'Repeat after motor, driver calibration, drum radius, cable/layers, gearing or force settings change.')
    return result
