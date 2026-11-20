"""Compare original/current/candidate item HUD in the real native game, with private saves."""
import argparse,json,os,shutil,struct
from pathlib import Path
from mission_assets.comfy_batch import atomic_json
from mission_assets.textures import write_profile_texture
from merge_surface_profile import copy_immutable
from verify_surface_runtime import run_case,file_hash


def main():
    """Only one isolated texture changes; the production game and original save are read-only."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['game','assets','candidate','save','out']:parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();game=args.game.resolve();out=args.out.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a new isolated runtime')
    profile=json.loads((args.candidate/'profile.json').read_text(encoding='utf-8'))
    if [r['id'] for r in profile['resources']]!=[11]:parser.error('Expected only HUD11 override')
    entry=next(e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries'] if e['id']==11)
    out.mkdir(parents=True,exist_ok=False);(out/'data/textures').mkdir(parents=True)
    for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,out/name)
    for source in (game/'data').iterdir():
        if source.is_file():
            if source.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(source,out/'data'/source.name)
            else:os.link(source,out/'data'/source.name)
    for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
    for name in ['fonts','terrain']:shutil.copytree(game/'data'/name,out/'data'/name)
    save_hash=file_hash(args.save);shutil.copy2(args.save,out/'data/lyxz1.lysav')
    texture=out/'data/textures/00011.h1tx'
    assert texture.resolve().parent==(out/'data/textures').resolve()
    texture.unlink() # Drop this test hardlink only, so the game uses original DataLib artwork.
    load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    env=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy');cases=[]
    cases.append(run_case(out,'hud-original-reference',load,5000,[6,9,42],env))
    assert 11 not in cases[-1]['loaded_textures'] and not texture.exists()
    copy_immutable(game/'data/textures/00011.h1tx',texture)
    cases.append(run_case(out,'hud-before',load,5000,[11],env))
    temporary=out/'candidate-00011.h1tx'
    with temporary.open('wb') as stream:write_profile_texture(stream,profile['resources'][0],entry['image'],args.candidate)
    packed=dict(resource_id=11,sha256=file_hash(temporary),bytes=temporary.stat().st_size)
    temporary.replace(texture)
    cases.append(run_case(out,'hud-after',load,5000,[11],env))
    bindings=struct.unpack_from('<17H',(out/'data/LyxzConfigInf.txt').read_bytes(),11)
    inventory_key={21:28,23:12,25:19,36:13}[bindings[2]]
    opened=load+f'4000 {inventory_key} 1\n4200 {inventory_key} 0\n'
    cases.append(run_case(out,'hud-inventory-open',opened,5700,[11,14],env))
    cases.append(run_case(out,'hud-inventory-return',opened+'4800 41 1\n5000 41 0\n',5700,[11,14],env))
    assert file_hash(args.save)==save_hash and file_hash(out/'data/lyxz1.lysav')==save_hash
    atomic_json(out/'results.json',dict(cases=cases,packed=packed,render=profile['render'],
        executable_sha256=file_hash(out/'h1_mission.exe'),profile_sha256=file_hash(args.candidate/'profile.json'),
        source_save_sha256=save_hash,source_save_unchanged=True,original_reference_uses_original_datalib_resource11=True,
        scope='Original HUD artwork in unchanged native port, not an original-device screenshot;HUD/open/return only'))


if __name__=='__main__':main()
