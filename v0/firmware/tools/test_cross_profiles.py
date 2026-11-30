"""Compare the MCU C++ force law with the actual Pi Python reference model."""
import argparse
import itertools
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root.parent/'pi-app'))   # the Pi app sits beside the firmware in this release (v0/pi-app)
from server.profiles_v2 import MODES_V2, normalize_profile, evaluate_force

parser=argparse.ArgumentParser()
parser.add_argument('--zig',type=Path)
args=parser.parse_args()
compiler=[str(args.zig),'c++'] if args.zig else [shutil.which('g++') or shutil.which('clang++') or 'g++']
found=sorted((root/'.pio'/'libdeps').glob('*/ArduinoJson/src'))   # ArduinoJson as PlatformIO installs it for any environment
arduinojson=found[0] if found else root/'.pio/libdeps/teensy40/ArduinoJson/src'
out=root/'.pio/native-tests'
out.mkdir(parents=True,exist_ok=True)
exe=out/('profile_vectors.exe' if os.name=='nt' else 'profile_vectors')
subprocess.run(compiler+['-std=c++17','-Wall','-Wextra','-I'+str(root/'include'),
 '-I'+str(arduinojson),str(root/'test/native/profile_vectors.cpp'),'-o',str(exe)],check=True)
variants=[{},dict(eccentricPercent=50,chainPercent=75,mountainPercent=30),
 dict(bandCurve='log',bandInverse=True),dict(returnPolicy='weight',returnForceN=29),
 dict(returnPolicy='speed',returnSpeedMps=.7),dict(curve=[[0,.1],[.4,.9],[1,.2]])]
vectors=[]
for mode,variant,pos,vel,cap in itertools.product(MODES_V2,variants,[0,.1,.3,.6,.8],[-1,-.2,0,.2,1],[20,200,444.822]):
    profile=normalize_profile(dict(mode=mode,minForceN=9,curveMaxN=200,**variant))
    vectors.append(dict(profile=profile,position=pos,velocity=vel,returning=vel<0,cap=cap))
result=subprocess.run([str(exe)],input='\n'.join(json.dumps(v) for v in vectors)+'\n',text=True,capture_output=True,check=True)
actual=[float(v) for v in result.stdout.splitlines()]
assert len(actual)==len(vectors)
for i,(got,v) in enumerate(zip(actual,vectors)):
    want=evaluate_force(v['profile'],v['position'],v['velocity'],v['returning'],v['cap'])
    if abs(got-want)>.005:raise AssertionError(f'vector {i}: MCU={got} Pi={want} {v}')
print(f'PASS {len(vectors)} MCU/Pi desired-force vectors (absolute tolerance 0.005 N); no physical-force claim')
