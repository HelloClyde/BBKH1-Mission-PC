"""Load NPC textures in the real SDL game using an isolated, explicitly supplied save fixture."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess

from PIL import Image

from mission_assets.npc_catalog import inventory,coverage


def main():
    """Check complete NPC coverage, then capture the target NPC and a short live route."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game',type=Path,required=True)
    parser.add_argument('--profile',type=Path,required=True)
    parser.add_argument('--assets',type=Path,default=Path(__file__).resolve().parents[2]/'assets/mission')
    parser.add_argument('--save-fixture',type=Path,required=True,help='Private test save near the intended NPC')
    parser.add_argument('--run-dir',type=Path,required=True,help='New directory on the game data volume')
    parser.add_argument('--desktop',action='store_true')
    args=parser.parse_args()
    game,output=args.game.resolve(),args.run_dir.resolve()
    catalog=inventory(args.assets)
    check=coverage(catalog,args.profile,game/'data')
    if check['missing_or_invalid']:parser.error('NPC package incomplete: '+str(check['missing_or_invalid']))
    output.mkdir(parents=True,exist_ok=False)
    (output/'data/textures').mkdir(parents=True)
    for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,output/name)
    for path in (game/'data').iterdir():
        if path.is_file():
            destination=output/'data'/path.name
            if path.suffix.lower() in ['.lysav','.txt']:shutil.copy2(path,destination)
            else:os.link(path,destination)
    for path in (game/'data/textures').glob('*.h1tx'):os.link(path,output/'data/textures'/path.name)
    shutil.copy2(args.save_fixture,output/'data/lyxz1.lysav')
    save_hash=hashlib.sha256((output/'data/lyxz1.lysav').read_bytes()).hexdigest()
    load=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text(encoding='utf-8')
    (output/'load.txt').write_text(load,encoding='utf-8')
    (output/'route.txt').write_text(load+'\n4000 79 1\n6500 79 0\n7000 80 1\n9500 80 0\n10000 82 1\n12500 82 0\n13000 81 1\n15500 81 0\n',encoding='utf-8')
    environment=dict(os.environ,SDL_VIDEODRIVER='windows' if args.desktop else 'dummy',SDL_AUDIODRIVER='dummy')
    npc_ids={layout['image_id'] for layout in catalog['npc_layouts']}
    results=[]
    for name,duration,script in [('ouling',4000,'load.txt'),('npc-route',16500,'route.txt')]:
        process=subprocess.run([str(output/'h1_mission.exe'),str(duration),name+'.bmp',script],cwd=output,
                               env=environment,capture_output=True,text=True,timeout=duration/1000+40)
        log=process.stdout+process.stderr
        trace=(output/'native-trace.log').read_text(encoding='utf-8')
        (output/(name+'.log')).write_text(log,encoding='utf-8')
        (output/(name+'.trace')).write_text(trace,encoding='utf-8')
        if process.returncode or 'failed=0' not in log or 'RENDER_PENDING' in log or 'BITMAP_OUTSIDE' in trace:
            raise RuntimeError(name+': game/render failed; inspect saved evidence')
        loaded=set(map(int,re.findall(r'^TEXTURE (\d+)',trace,re.M)))
        if not {3143,3144}.issubset(loaded):raise RuntimeError('Target NPC body/shadow not loaded')
        slots={}
        for resource_id,index in re.findall(r'^TEXTURE_TILE (\d+) (\d+)',trace,re.M):
            if int(resource_id) in npc_ids:slots.setdefault(resource_id,set()).add(int(index))
        with Image.open(output/(name+'.bmp')) as image:
            if image.size!=tuple(check['render']):raise RuntimeError('Unexpected framebuffer dimensions')
            image.save(output/(name+'.png'))
            image.resize((1280,720),Image.Resampling.LANCZOS).convert('RGB').save(output/(name+'.jpg'),quality=92)
        result=dict(case=name,exit_code=process.returncode,summary=log.strip().splitlines()[-1],
                    loaded_npc_bodies=sorted(loaded & npc_ids),npc_frame_indices={k:sorted(v) for k,v in slots.items()},
                    render_pending=0,bitmap_outside=0)
        results.append(result)
        print(json.dumps(result),flush=True)
    if hashlib.sha256((output/'data/lyxz1.lysav').read_bytes()).hexdigest()!=save_hash:
        raise RuntimeError('Test route unexpectedly modified its private fixture')
    evidence=dict(executable_sha256=hashlib.sha256((output/'h1_mission.exe').read_bytes()).hexdigest(),
                  fixture_sha256=save_hash,video_driver=environment['SDL_VIDEODRIVER'],npc_coverage=check,
                  cases=results,scope='All NPCs checked offline; current-map NPCs exercised in the real game')
    (output/'results.json').write_text(json.dumps(evidence,indent=2)+'\n',encoding='utf-8')


if __name__=='__main__':
    main()
