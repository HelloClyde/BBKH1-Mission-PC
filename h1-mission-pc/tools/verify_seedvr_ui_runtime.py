"""Validate actual SeedVR UI overrides with the accepted native terrain in isolated Windows runs."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import struct
from mission_assets.comfy_batch import atomic_json
from mission_assets.textures import write_profile_texture
from verify_surface_runtime import run_case,file_hash


def main():
    """Repack only explicit overrides, use private saves and require real terrain/panel traces."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['game','assets','candidate','grass-save','book-save','run-dir']:parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();game=args.game.resolve();out=args.run_dir.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a new private test directory')
    out.mkdir(parents=True,exist_ok=False);(out/'data/textures').mkdir(parents=True)
    for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,out/name)
    for path in (game/'data').iterdir():
        if not path.is_file():continue
        if path.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(path,out/'data'/path.name)
        else:os.link(path,out/'data'/path.name)
    for path in (game/'data/textures').glob('*.h1tx'):os.link(path,out/'data/textures'/path.name)
    shutil.copytree(game/'data/fonts',out/'data/fonts');shutil.copytree(game/'data/terrain',out/'data/terrain')
    profile=json.loads((args.candidate/'profile.json').read_text(encoding='utf-8'))
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    packed=[]
    for resource in profile['resources']:
        target=out/'data/textures'/f"{resource['id']:05d}.h1tx";temporary=target.with_suffix('.h1tx.new')
        with temporary.open('wb') as stream:info=write_profile_texture(stream,resource,entries[resource['id']]['image'],args.candidate)
        temporary.replace(target);packed.append(dict(resource_id=resource['id'],sha256=file_hash(target),bytes=target.stat().st_size,**info))
    config=(out/'data/LyxzConfigInf.txt').read_bytes();bindings=struct.unpack_from('<17H',config,11)
    keys={21:28,23:12,25:19,36:13}
    if not {bindings[i] for i in [0,1,2,6]}<=keys.keys():raise ValueError('Review keyboard bindings')
    load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    def panel(code):return load+f'\n4000 {code} 1\n4200 {code} 0\n'
    cases=[('city',args.grass_save,load,5000,[6,9,11,42]),
        ('inventory',args.grass_save,panel(keys[bindings[2]]),5700,[14]),
        ('attributes',args.grass_save,panel(keys[bindings[1]]),5700,[18]),
        ('skills',args.grass_save,panel(keys[bindings[0]]),5700,[59]),
        ('quests',args.grass_save,panel(keys[bindings[6]]),5700,[22]),
        ('system-menu',args.grass_save,panel(41),5700,[28,29]),
        ('return-walk',args.grass_save,panel(keys[bindings[2]])+'\n4800 41 1\n5000 41 0\n5600 79 1\n7400 79 0\n',8100,[14]),
        ('book-overlay',args.book_save,panel(40),5700,[45])]
    results=[];inputs={};env=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    for name,save,script,duration,expected in cases:
        before=file_hash(save);shutil.copy2(save,out/'data/lyxz1.lysav')
        results.append(run_case(out,name,script,duration,expected,env))
        trace=(out/(name+'.trace')).read_text(encoding='utf-8')
        if 'TERRAIN_BUILD resource=741' not in trace:raise ValueError('Real terrain not loaded: '+name)
        if name=='return-walk':
            cameras=set(re.findall(r'^TERRAIN_BUILD .* camera=(-?\d+,-?\d+)',trace,re.M))
            if len(cameras)<3:raise ValueError('Returning from UI did not move camera')
        if file_hash(save)!=before:raise ValueError('Source save changed')
        inputs[name]=before
    atomic_json(out/'results.json',dict(executable_sha256=file_hash(out/'h1_mission.exe'),
        candidate_profile_sha256=file_hash(args.candidate/'profile.json'),render=[2560,1440],
        cases=results,packed=packed,inputs=inputs,original_saves_unchanged=True,
        scope='HUD, inventory, attributes, skills, quests, system menu, return walk and book; other UI only offline review'))


if __name__=='__main__':main()
