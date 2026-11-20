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
    if (game/'data/terrain').is_dir():shutil.copytree(game/'data/terrain',out/'data/terrain')
    for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
    shutil.copy2(args.save,out/'data/lyxz1.lysav');save_hash=file_hash(args.save)
    env=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    enter=load+'\n4000 40 1\n4200 40 0\n'
    before=run_case(out,'before-book-first',enter,5600,[45],env)
    installed=[];entries={e['id']:e for e in manifest['entries']}
    for rid,resource in resources.items():
        dest=out/'data/textures'/f'{rid:05d}.h1tx';temp=dest.with_suffix('.h1tx.new')
        with temp.open('wb') as stream:meta=write_profile_texture(stream,resource,entries[rid]['image'],root)
        temp.replace(dest)
        installed.append(dict(resource_id=rid,bytes=dest.stat().st_size,sha256=file_hash(dest),**meta))
    second=enter+'\n4800 78 1\n5000 78 0\n'
    back=second+'\n5800 75 1\n6000 75 0\n'
    cases=[('book-first',enter,5600,[45]),('book-second',second,6500,[45,46]),
           ('book-return-first',back,7100,[45,46]),('book-close',back+'\n6800 41 1\n7000 41 0\n',8000,[45,46])]
    results=[run_case(out,*case,env) for case in cases]
    from PIL import Image
    with Image.open(out/'book-first.png') as first,Image.open(out/'book-return-first.png') as returned:
        if first.tobytes()!=returned.tobytes():raise ValueError('Page return accumulated stale pixels')
    if file_hash(args.save)!=save_hash:raise RuntimeError('Source fixture changed')
    atomic_json(out/'results.json',dict(executable_sha256=file_hash(out/'h1_mission.exe'),profile_sha256=file_hash(args.profile),
        before=before,cases=results,native_textures=installed,fixture_sha256=save_hash,source_fixture_unchanged=True,
        render=[2560,1440],entry='Original map742 waypoint flag0x040a -> scenario100 entry10 opcode32; Enter then PageDown/PageUp',
        scope='Both book pages and real page navigation in unmodified production executable'))


if __name__=='__main__':main()
