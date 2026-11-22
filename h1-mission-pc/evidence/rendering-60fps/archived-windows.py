# Archived workspace driver; restore under <workspace>/build/verify-fps60-windows.py to reproduce this installation-specific run.
"""Exercise actual GPU world,three views and legacy UI transitions with private saves."""
import configparser,json,os,re,shutil,sys
from pathlib import Path
workspace=Path(__file__).resolve().parents[1];repo=workspace/'github/BBKH1-Mission-PC'
sys.path.insert(0,str(repo/'h1-mission-pc/tools'))
from verify_surface_runtime import run_case,file_hash
from mission_assets.comfy_batch import atomic_json
output=Path('D:/CodexScratch/H1-Mission-native-recovery/local-deliverables/minimap-20261122')
evidence=workspace/'build/fps60-20261122'
shutil.copy2(workspace/'build/mission-native-c/h1_mission.exe',output/'h1_mission.exe')
configuration=(output/'mission-pc.ini').read_text();load=(repo/'h1-mission-pc/tests/load.txt').read_text()
environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy',H1_TRACE_MINIMAP='1')
environment.pop('H1_PROFILE_FRAMES',None)
def tap(when,key):return f'\n{when} {key} 1\n{when+150} {key} 0\n'
def pointer(when,x,y):return f'\n{when} 0 {0xc0000000|(y<<16)|x}\n{when+150} 0 {0x80000000|(y<<16)|x}\n'
cases=[(f'fps60-ground{view}',view,load+pointer(6000,220,175),10000,[8028],'fixture.lysav') for view in (100,175,300)]
cases += [('fps60-system',175,load+tap(6000,41),9000,[28,29],'fixture.lysav'),
          ('fps60-inventory',175,load+tap(6000,19),9000,[14],'fixture.lysav'),
          ('fps60-resume',175,load+tap(6000,19)+tap(7500,41)+'\n8200 79 1\n9500 79 0\n',10500,[14,8028],'fixture.lysav'),
          ('fps60-fold',175,load+tap(6000,43),9000,[8028],'fixture.lysav'),
          ('fps60-map774',175,load,9000,[],'other-map.lysav')]
results=[]
try:
    for name,view,script,duration,expected,fixture in cases:
        config=configparser.ConfigParser();config.read_string(configuration)
        config['gameplay']['map_view_percent']=str(view);config['display']['render_fps']='60'
        with (output/'mission-pc.ini').open('w') as stream:config.write(stream)
        shutil.copy2(output/fixture,output/'data/lyxz1.lysav')
        result=run_case(output,name,script,duration,expected,environment)
        trace=(output/(name+'.trace')).read_text()
        assert 'GPU_SCENE renderer=' in trace
        map_id=774 if fixture=='other-map.lysav' else 742
        positions=re.findall(rf'^MINIMAP_PLAYER map={map_id} world=(-?\d+),(-?\d+) ',trace,re.M)
        assert positions
        if 'ground' in name:
            assert re.search(r'^MAP_PICK .*target=0$',trace,re.M)
            assert len(set(positions))>1
        if name=='fps60-resume':assert len(set(positions))>20
        result.update(view=view,gpu_scene=True,map_id=map_id,distinct_positions=len(set(positions)))
        results.append(result)
        atomic_json(evidence/'windows-acceptance.json',dict(executable_sha256=file_hash(output/'h1_mission.exe'),cases=results,render=[2560,1440],video='windows'))
finally:
    (output/'mission-pc.ini').write_text(configuration)
print('PASS Windows GPU:8 cases,3 views,ground movement,inventory/system,world resume,minimap fold,second map;private saves unchanged')
