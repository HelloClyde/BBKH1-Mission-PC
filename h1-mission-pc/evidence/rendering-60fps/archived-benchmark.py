# Archived workspace driver; restore under <workspace>/build/benchmark-fps60.py to reproduce this installation-specific run.
"""Compare exactly matched 2K workloads after texture loading has completed."""
import argparse,csv,json,os,shutil,subprocess,hashlib
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--phase',required=True);p.add_argument('--exe',type=Path,required=True);p.add_argument('--video',default='windows');args=p.parse_args()
w=Path(__file__).resolve().parents[1];out=Path('D:/CodexScratch/H1-Mission-native-recovery/local-deliverables/minimap-20261122')
name='fps60-'+args.phase;binary=args.exe.resolve();shutil.copy2(binary,out/'h1_mission.exe');shutil.copy2(out/'fixture.lysav',out/'data/lyxz1.lysav')
load=(w/'github/BBKH1-Mission-PC/h1-mission-pc/tests/load.txt').read_text()
script=load+'\n20000 79 1\n22000 79 0\n22500 82 1\n24500 82 0\n25000 80 1\n27000 80 0\n27500 81 1\n29500 81 0\n'
(out/(name+'.txt')).write_text(script)
env=dict(os.environ,SDL_VIDEODRIVER=args.video,SDL_AUDIODRIVER='dummy',H1_PROFILE_FRAMES=name+'.csv');env.pop('H1_TRACE_MINIMAP',None)
run=subprocess.run([str(out/'h1_mission.exe'),'30500',name+'.bmp',name+'.txt'],cwd=out,env=env,capture_output=True,text=True,timeout=80)
(w/'build/fps60-20261122'/(args.phase+'.log')).write_text(run.stdout+run.stderr)
assert run.returncode==0 and 'failed=0' in run.stdout+run.stderr
rows=list(csv.reader((out/(name+'.csv')).open()))
frames=[r for r in rows if r[0]=='FRAME' and 20000<=float(r[2])-float(r[3])<30000]
assert len(frames)>100, f'No steady-state workload:{len(frames)} frames'
values=sorted(float(r[3]) for r in frames)
report=dict(exe_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),input_sha256=hashlib.sha256(script.encode()).hexdigest(),frames=len(frames),
    mean_ms=sum(values)/len(values),p95_ms=values[int(len(values)*.95)],sections={key:sum(float(r[i]) for r in frames)/len(frames) for key,i in [('bitmap',4),('texture_read',5),('present',6),('terrain',7)]},
    api_totals=sorted([r[1:] for r in rows if r[0]=='API'],key=lambda r:float(r[-1]),reverse=True)[:10])
displays=[r for r in rows if r[0]=='DISPLAY' and r[4]=='1' and 20000<=float(r[2])-float(r[3])<30000]
if displays:
    intervals=sorted(float(r[3]) for r in displays)
    poses=[r for r in rows if r[0]=='POSE' and 20000<=float(r[1])<30000]
    by_tick={}
    for r in poses:by_tick.setdefault(r[2],set()).add(tuple(r[5:7]))
    report['display']=dict(frames=len(displays),fps=1000*len(intervals)/sum(intervals),mean_ms=sum(intervals)/len(intervals),p95_ms=intervals[int(len(intervals)*.95)],
        moving_ticks_with_multiple_distinct_poses=sum(len(v)>1 for v in by_tick.values()))
from PIL import Image
with Image.open(out/(name+'.bmp')) as image:
    image.resize((1280,720)).convert('RGB').save(w/'build/fps60-20261122'/(args.phase+'.jpg'))
(w/'build/fps60-20261122'/(args.phase+'.json')).write_text(json.dumps(report,indent=2));shutil.copy2(out/(name+'.csv'),w/'build/fps60-20261122'/(args.phase+'.csv'))
print(json.dumps(report))
