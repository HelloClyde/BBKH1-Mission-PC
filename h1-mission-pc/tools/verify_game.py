"""Fresh-data end-to-end save/restart/load check through real SDL input."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

ROOT=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--build',type=Path,default=ROOT.parent/'build/h1-mission-pc');p.add_argument('--desktop',action='store_true');p.add_argument('--run-dir',type=Path);a=p.parse_args()
test=a.run_dir or a.build/'acceptance';test.mkdir(exist_ok=True);(test/'data').mkdir(exist_ok=True)
if (test/'data/lyxz1.lysav').exists():raise SystemExit('Acceptance directory already contains a save; choose a fresh --build staging directory')
for name in ['h1_mission.exe','SDL2.dll','mission.bin']:shutil.copy2(a.build/name,test/name)
for name in ['DataLib.dat','DataLibIndex.dat','LyxzConfigInf.txt','HZK_LIB.BIN','ascii.bin','cjk16.bin']:shutil.copy2(a.build/'data'/name,test/'data'/name)
env=os.environ.copy();env['SDL_VIDEODRIVER']='windows' if a.desktop else 'dummy';env['SDL_AUDIODRIVER']='wasapi' if a.desktop else 'dummy'
report={'video':env['SDL_VIDEODRIVER'],'audio':env['SDL_AUDIODRIVER'],'scenarios':[]}
for scenario,duration in [('save',7400),('load',2800)]:
    script=(ROOT/'tests'/(scenario+'.txt')).resolve()
    run=subprocess.run([str((test/'h1_mission.exe').resolve()),str(duration),scenario+'.bmp',str(script)],cwd=test,env=env,capture_output=True,text=True,timeout=45)
    (ROOT/'evidence'/(scenario+'-final.log')).write_text(run.stdout+run.stderr)
    trace=(test/'mission-trace.log').read_text();(ROOT/'evidence'/(scenario+'-final-trace.log')).write_text(trace)
    if run.returncode or 'FAULT' in run.stderr:raise RuntimeError(run.stderr)
    assert struct.unpack_from('<H',(test/(scenario+'.bmp')).read_bytes(),28)[0]==24, 'Screenshot must not interpret unused guest pixel bytes as alpha'
    audio=int(re.search(r'nonzero=(\d+)',run.stderr)[1]);assert audio>0
    if scenario=='save':
        saved=(test/'data/lyxz1.lysav').read_bytes();assert saved[:11]==b'VERSION-2.0' and len(saved)>1000
        camera=re.search(r'WORLD save camera=(\d+,\d+)',trace)[1]
        report['save']={'bytes':len(saved),'sha256':hashlib.sha256(saved).hexdigest(),'camera':camera}
    else:
        restored=re.search(r'WORLD camera=(\d+,\d+)',run.stderr)[1];assert restored==camera,(restored,camera)
    report['scenarios'].append({'name':scenario,'exit_code':run.returncode,'nonzero_pcm_samples':audio,'screenshot':str((test/(scenario+'.bmp')).resolve())})
(ROOT/'evidence/acceptance.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
