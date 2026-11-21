"""Exercise candidate shadows in the actual Windows SDL game with a private city save."""

import argparse
import configparser
import json
import os
from pathlib import Path
import re
import shutil

from mission_assets.comfy_batch import atomic_json
from merge_surface_profile import copy_immutable
from verify_surface_runtime import file_hash,run_case


def main():
    """Stage immutable candidate files; preserve the user's process, installation and saves."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('game','pack','save','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+')
    parser.add_argument('--accepted-review',type=Path)
    parser.add_argument('--phase',choices=['primary','family'],default='primary')
    args=parser.parse_args()
    review=json.loads(args.accepted_review.read_text()) if args.accepted_review else None
    selected=args.resources or (sorted(map(int,review['resources'])) if review else [])
    if not selected:parser.error('Select explicit resources or an accepted review ledger')
    game,pack,source,out=[p.resolve() for p in (args.game,args.pack,args.save,args.out)]
    if out.is_relative_to(game) or out.is_relative_to(pack) or out.exists():
        parser.error('Use a new, independent test runtime directory')
    before_hash=file_hash(source)
    (out/'data/textures').mkdir(parents=True)
    for name in ('h1_mission.exe','SDL2.dll','mission-pc.ini'):
        shutil.copy2(game/name,out/name)
    for path in (game/'data').iterdir():
        if path.is_file():
            if path.suffix.lower() in ('.lysav','.txt','.json'):
                shutil.copy2(path,out/'data'/path.name)
            else:
                copy_immutable(path,out/'data'/path.name)
    for name in ('textures','terrain','fonts','ui'):
        shutil.copytree(game/'data'/name,out/'data'/name,dirs_exist_ok=True,copy_function=copy_immutable)
    shutil.copy2(source,out/'data/lyxz1.lysav')
    original_config=(game/'mission-pc.ini').read_text(encoding='utf-8-sig')
    load=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text()
    walk=(Path(__file__).resolve().parents[1]/'tests/visibility-walk.txt').read_text()
    environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    results=[]
    versions={}
    for phase in (('after',) if args.phase=='family' else ('before','after')):
        if phase=='after':
            for rid in selected:
                record=json.loads((pack/f'{rid:05d}.h1tx.json').read_text())
                path=pack/record['file']
                if review:
                    decision=review['resources'][str(rid)]
                    if not decision['accepted'] or decision['receipt_sha256']!=record['receipt_sha256']:
                        raise ValueError('Native file is not bound to accepted artwork')
                    if path.stat().st_size!=record['bytes'] or path.stat().st_mtime_ns!=record['mtime_ns']:
                        raise ValueError('Frozen native producer output changed')
                elif file_hash(path)!=record['sha256']:raise ValueError('Native candidate changed')
                copy_immutable(path,out/'data/textures'/path.name)
                if not path.samefile(out/'data/textures'/path.name):
                    if file_hash(out/'data/textures'/path.name)!=record['sha256']:raise ValueError('Native staging copy changed')
                versions[str(rid)]=dict(sha256=record['sha256'],bytes=record['bytes'],
                    immutable_producer_file=True,staged_file_identity=path.samefile(out/'data/textures'/path.name))
        cases=[('city',load,6000,100)]
        if phase=='after':
            cases.extend([('walk',walk,42500,100),('wide300',load,6500,300)])
            if args.phase=='primary':cases.append(('menu',load+'\n4000 41 1\n4200 41 0\n',6500,100))
        for name,script,duration,percent in cases:
            config=configparser.ConfigParser();config.read_string(original_config)
            if not config.has_section('gameplay'):config.add_section('gameplay')
            config['gameplay']['map_view_percent']=str(percent)
            with (out/'mission-pc.ini').open('w') as stream:config.write(stream)
            expected=[3001]+([3002] if phase=='after' else [])
            if args.phase=='family' and name=='walk':expected.extend([1008,3141,3156])
            if name=='menu':expected.extend([28,29])
            result=run_case(out,phase+'-'+name,script,duration,expected,environment)
            trace=(out/(phase+'-'+name+'.trace')).read_text()
            frames={rid:sorted(set(map(int,re.findall(rf'^TEXTURE_TILE {rid} (\d+)',trace,re.M)))) for rid in selected}
            if name=='walk':
                directions=sorted({frame//21 for frame in frames.get(3002,[]) if 3<=frame%21<=10})
                if directions!=list(range(8)):raise RuntimeError(f'Incomplete real shadow walk directions: {directions}')
                result['shadow_walk_directions']=directions
            result.update(phase=phase,map_view=percent,changed_frame_indices=frames)
            results.append(result)
            atomic_json(out/'results.json',dict(cases=results,executable_sha256=file_hash(out/'h1_mission.exe'),
                source_fixture_sha256=before_hash,native_versions=versions,
                scope='Actual city shadows,all8 male walking directions,300percent view;primary phase also checks menu;other resources offline QA'))
    if file_hash(source)!=before_hash:raise RuntimeError('Source private fixture changed')


if __name__=='__main__':main()
