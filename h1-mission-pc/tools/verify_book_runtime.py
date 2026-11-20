"""Open both restored book pages through the original map interaction and real Windows SDL."""
import argparse
import json
import os
from pathlib import Path
import shutil

from mission_assets.comfy_batch import atomic_json
from mission_assets.textures import load_profile,write_profile_texture
from verify_surface_runtime import file_hash,run_case


def main():
    """Use an explicit save near the original resource100/entry10 waypoint; never alter user saves."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['game','assets','profile','save','run-dir']:parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();game=args.game.resolve();out=args.run_dir.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a new isolated directory')
    assets=args.assets.resolve();manifest=json.loads((assets/'manifest.json').read_text(encoding='utf-8'))
    root,resources,profile=load_profile(args.profile,assets,manifest)
    if set(resources)!={45,46}:parser.error('Book acceptance expects exactly two override resources')
    out.mkdir(parents=True,exist_ok=False);(out/'data/textures').mkdir(parents=True)
    for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,out/name)
    for source in (game/'data').iterdir():
        if not source.is_file():continue
        if source.suffix.lower() in ['.lysav','.txt']:shutil.copy2(source,out/'data'/source.name)
        else:os.link(source,out/'data'/source.name)
    shutil.copytree(game/'data/fonts',out/'data/fonts')
    for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
    shutil.copy2(args.save,out/'data/lyxz1.lysav');save_hash=file_hash(args.save)
    env=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    load=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text(encoding='utf-8')
    enter=load+'\n2500 40 1\n2670 40 0\n'
    before=run_case(out,'before-book-first',enter,3600,[45],env)
    installed=[];entries={e['id']:e for e in manifest['entries']}
    for rid,resource in resources.items():
        dest=out/'data/textures'/f'{rid:05d}.h1tx';temp=dest.with_suffix('.h1tx.new')
        with temp.open('wb') as stream:meta=write_profile_texture(stream,resource,entries[rid]['image'],root)
        temp.replace(dest)
        installed.append(dict(resource_id=rid,bytes=dest.stat().st_size,sha256=file_hash(dest),**meta))
    second=enter+'\n3300 78 1\n3470 78 0\n'
    back=second+'\n4100 75 1\n4270 75 0\n'
    cases=[('book-first',enter,3600,[45]),('book-second',second,4400,[45,46]),('book-return-first',back,5100,[45,46])]
    results=[run_case(out,*case,env) for case in cases]
    if file_hash(args.save)!=save_hash:raise RuntimeError('Source fixture changed')
    atomic_json(out/'results.json',dict(executable_sha256=file_hash(out/'h1_mission.exe'),profile_sha256=file_hash(args.profile),
        before=before,cases=results,native_textures=installed,fixture_sha256=save_hash,source_fixture_unchanged=True,
        render=[2560,1440],entry='Original map742 waypoint flag0x040a -> scenario100 entry10 opcode32; Enter then PageDown/PageUp',
        scope='Both book pages and real page navigation in unmodified production executable'))


if __name__=='__main__':main()
