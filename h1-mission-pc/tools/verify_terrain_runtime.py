"""Validate native continuous terrain, movement, stone roads and original book layering in Windows."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
from mission_assets.comfy_batch import atomic_json
from verify_surface_runtime import run_case,file_hash


def main():
    """Use private save copies and unmodified original resource files; require the new ground renderer trace."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['game','executable','material','grass-save','road-save','book-save','run-dir']:
        parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();game=args.game.resolve();out=args.run_dir.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a new private output directory')
    out.mkdir(parents=True,exist_ok=False);(out/'data/textures').mkdir(parents=True)
    for name in ['SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,out/name)
    shutil.copy2(args.executable,out/'h1_mission.exe')
    for source in (game/'data').iterdir():
        if not source.is_file():continue
        if source.suffix.lower() in ['.lysav','.txt']:shutil.copy2(source,out/'data'/source.name)
        else:os.link(source,out/'data'/source.name)
    for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
    shutil.copytree(game/'data/fonts',out/'data/fonts');(out/'data/terrain').mkdir()
    shutil.copy2(args.material,out/'data/terrain/grass-detail.h1td')
    environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    # Windows cold-start/menu transitions can still be busy at the old 1000 ms
    # confirmation. Give each real menu transition time before the next key.
    load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    walk=load+'\n4000 79 1\n5800 79 0\n6500 82 1\n8100 82 0\n8800 80 1\n10400 80 0\n11100 81 1\n12700 81 0\n'
    cases=[('grass',args.grass_save,load,5000,[]),('road',args.road_save,load,5000,[]),
           ('walk-four-directions',args.grass_save,walk,14000,[]),
           ('book-overlay',args.book_save,load+'\n4000 40 1\n4200 40 0\n',5500,[45])]
    results=[];performance=[];inputs={};movement=None
    for name,save,script,duration,expected in cases:
        snapshot=file_hash(save);shutil.copy2(save,out/'data/lyxz1.lysav')
        result=run_case(out,name,script,duration,expected,environment)
        trace=(out/(name+'.trace')).read_text(encoding='utf-8')
        if 'TERRAIN_DETAIL ready' not in trace or 'TERRAIN_BUILD resource=741' not in trace:
            raise RuntimeError(name+': real terrain renderer was not used')
        if file_hash(save)!=snapshot:raise RuntimeError('Source fixture changed')
        if name=='walk-four-directions':
            cameras=set(re.findall(r'^TERRAIN_BUILD .* camera=(-?\d+,-?\d+)',trace,re.M))
            directions=[code for code in [79,82,80,81] if re.search(r'^INPUT \d+ '+str(code)+r' 1$',trace,re.M)]
            if len(cameras)<4 or len(directions)!=4:raise RuntimeError('Four-direction inputs or actual camera movement missing')
            movement=dict(distinct_camera_positions=len(cameras),pressed_scancodes=directions)
        inputs[name]=dict(sha256=snapshot,private_save_unchanged=True)
        events=[]
        for line in trace.splitlines():
            if not line.startswith('TERRAIN_BUILD '):continue
            row=dict(re.findall(r'(\w+)=([^ ]+)',line))
            events.append(dict(chunks=int(row['chunks']),wall_ms=float(row['wall_ms']),bytes=int(row['bytes'])))
        if max(e['bytes'] for e in events)>64*1024*1024:raise RuntimeError('Terrain cache exceeded limit')
        performance.append(dict(case=name,updates=len(events),first_wall_ms=events[0]['wall_ms'],
            cache_hit_wall_ms=[e['wall_ms'] for e in events[1:] if e['chunks']==0],
            synchronous_missing_updates=sum(e['chunks']>0 for e in events[1:]),
            maximum_cache_bytes=max(e['bytes'] for e in events)))
        results.append(result)
    atomic_json(out/'results.json',dict(executable_sha256=file_hash(out/'h1_mission.exe'),
        material_sha256=file_hash(out/'data/terrain/grass-detail.h1td'),render=[2560,1440],
        cases=results,performance=performance,inputs=inputs,movement=movement,
        original_resources_same_as_game=all((out/'data'/n).samefile(game/'data'/n) for n in ['DataLib.dat','DataLibIndex.dat']),
        scope='City grass, stone roads, four-direction walk and book-overlay; other compatible maps not visually completed'))


if __name__=='__main__':main()
