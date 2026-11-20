"""Verify the real SDL city terrain, high-resolution fonts and actual UI dialogs in isolation."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.textures import load_profile,write_profile_texture


def file_hash(path):
    """Hash only explicit files required for this frozen candidate's provenance."""
    digest=hashlib.sha256()
    with Path(path).open('rb') as stream:
        while block:=stream.read(1024*1024):digest.update(block)
    return digest.hexdigest()


def run_case(output,name,script,duration,expected,environment,require_font=True,reuse=False,changed_resources=()):
    """Exercise actual input, capture the real framebuffer and fail on missing UI or render errors."""
    save_hash=file_hash(output/'data/lyxz1.lysav')
    cached=False
    if reuse and all((output/(name+ext)).exists() for ext in ['.txt','.log','.trace','.bmp']):
        log=(output/(name+'.log')).read_text(encoding='utf-8')
        trace=(output/(name+'.trace')).read_text(encoding='utf-8')
        loaded=set(map(int,re.findall(r'^TEXTURE (\d+) ',trace,re.M)))
        cached=((output/(name+'.txt')).read_text(encoding='utf-8')==script and set(expected)<=loaded
                and not loaded.intersection(changed_resources) and 'Native C exit:' in log and 'failed=0' in log
                and 'RENDER_PENDING' not in log and 'BITMAP_OUTSIDE' not in trace
                and (not require_font or 'FONT_HD ready' in trace))
    if cached:returncode=0
    else:
        (output/(name+'.txt')).write_text(script,encoding='utf-8')
        process=subprocess.run([str(output/'h1_mission.exe'),str(duration),name+'.bmp',name+'.txt'],
                               cwd=output,env=environment,capture_output=True,text=True,timeout=duration/1000+45)
        returncode=process.returncode;log=process.stdout+process.stderr
        trace=(output/'native-trace.log').read_text(encoding='utf-8')
        (output/(name+'.log')).write_text(log,encoding='utf-8')
        (output/(name+'.trace')).write_text(trace,encoding='utf-8')
    if returncode or 'failed=0' not in log or 'RENDER_PENDING' in log or 'BITMAP_OUTSIDE' in trace:
        raise RuntimeError('SDL case failed: '+name)
    loaded=set(map(int,re.findall(r'^TEXTURE (\d+) ',trace,re.M)))
    if not set(expected)<=loaded:raise RuntimeError(f'{name}: expected real textures not loaded: {set(expected)-loaded}')
    if require_font and 'FONT_HD ready' not in trace:raise RuntimeError(name+': high-resolution font did not render')
    if file_hash(output/'data/lyxz1.lysav')!=save_hash:raise RuntimeError('Private save changed: '+name)
    with Image.open(output/(name+'.bmp')) as image:
        if image.size!=(2560,1440):raise RuntimeError('Wrong framebuffer: '+str(image.size))
        image.save(output/(name+'.png'))
        image.resize((1280,720),Image.Resampling.LANCZOS).convert('RGB').save(output/(name+'.jpg'),quality=94)
    summary=log.strip().splitlines()[-1]
    result=dict(case=name,exit_code=returncode,summary=summary,loaded_textures=sorted(loaded),
                render_pending=0,bitmap_outside=0,private_save_unchanged=True,hd_font=require_font,reused=cached)
    atomic_json(output/(name+'.result.json'),result)
    print(json.dumps(result),flush=True)
    return result


def main():
    """Stage selected textures with atomic replacement; existing game and user saves stay intact."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game',type=Path,required=True)
    parser.add_argument('--executable',type=Path,required=True)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--profile',type=Path,required=True)
    parser.add_argument('--save',type=Path,required=True)
    parser.add_argument('--run-dir',type=Path,required=True)
    parser.add_argument('--desktop',action='store_true')
    parser.add_argument('--before',action='store_true',help='Capture old city/inventory for direct before-after review')
    parser.add_argument('--resume',action='store_true',help='Reuse completed cases only with the same executable, fonts, configuration and unchanged loaded textures')
    args=parser.parse_args()
    game,output=args.game.resolve(),args.run_dir.resolve()
    if output==game or output.is_relative_to(game):parser.error('Use a new directory outside the source game')
    manifest=json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))
    profile_root,resources,profile=load_profile(args.profile,args.assets,manifest)
    completion=json.loads((profile_root/'surface-completion.json').read_text(encoding='utf-8'))
    if not completion['complete']:parser.error('Surface profile still incomplete')
    selected=completion['affected_resource_ids']
    entries={entry['id']:entry for entry in manifest['entries']}
    if args.resume:
        for source,dest in [(args.executable,output/'h1_mission.exe'),(args.save,output/'data/lyxz1.lysav'),
                            (game/'mission-pc.ini',output/'mission-pc.ini'),(game/'data/LyxzConfigInf.txt',output/'data/LyxzConfigInf.txt')]:
            if file_hash(source)!=file_hash(dest):parser.error('Resume input changed: '+str(source))
        for source in (args.assets.parent/'fonts').iterdir():
            if file_hash(source)!=file_hash(output/'data/fonts'/source.name):parser.error('Resume font changed')
    else:
        output.mkdir(parents=True,exist_ok=False);(output/'data/textures').mkdir(parents=True)
        for name in ['h1_mission.exe','SDL2.dll','mission-pc.ini']:shutil.copy2(game/name,output/name)
        for source in (game/'data').iterdir():
            if not source.is_file():continue
            if source.suffix.lower() in ('.lysav','.txt'):shutil.copy2(source,output/'data'/source.name)
            else:os.link(source,output/'data'/source.name)
        for source in (game/'data/textures').glob('*.h1tx'):os.link(source,output/'data/textures'/source.name)
        shutil.copy2(args.save,output/'data/lyxz1.lysav')
    private_save_hash=file_hash(args.save)
    config=(output/'data/LyxzConfigInf.txt').read_bytes()
    controls=struct.unpack_from('<17H',config,11)
    # H1 native key codes -> SDL scancodes for the real bindings in this private config.
    scancodes={21:28,23:12,25:19,36:13} # Native36 is J; PageUp is native104.
    required=[controls[i] for i in [0,1,2,6]]
    if not set(required)<=scancodes.keys():parser.error('Review bindings require explicit SDL mapping for this config')
    load=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text(encoding='utf-8')
    def panel(code):return load+f'\n2500 {code} 1\n2670 {code} 0\n'
    environment=dict(os.environ,SDL_VIDEODRIVER='windows' if args.desktop else 'dummy',SDL_AUDIODRIVER='dummy')
    before=[]
    if args.before:
        before.append(run_case(output,'before-city',load,3500,[6,9,11,741],environment,False,args.resume))
        before.append(run_case(output,'before-inventory',panel(scancodes[controls[2]]),3800,[14],environment,False,args.resume))
    shutil.copy2(args.executable,output/'h1_mission.exe')
    shutil.copytree(args.assets.parent/'fonts',output/'data/fonts',dirs_exist_ok=True)
    installed=[];changed=set()
    for rid in selected:
        temporary=output/'data/textures'/f'{rid:05d}.h1tx.new'
        with temporary.open('wb') as stream:metadata=write_profile_texture(stream,resources[rid],entries[rid]['image'],profile_root)
        destination=output/'data/textures'/f'{rid:05d}.h1tx'
        if file_hash(temporary)!=file_hash(destination):changed.add(rid)
        temporary.replace(destination)
        path=output/'data/textures'/f'{rid:05d}.h1tx'
        installed.append(dict(resource_id=rid,bytes=path.stat().st_size,sha256=file_hash(path),**metadata))
    cases=[('city',load,3500,[6,9,11,741]),
           ('inventory',panel(scancodes[controls[2]]),3800,[14]),
           ('attributes',panel(scancodes[controls[1]]),3800,[18]),
           ('skills',panel(scancodes[controls[0]]),3800,[59]),
           ('quests',panel(scancodes[controls[6]]),3800,[22]),
           ('menu',panel(41),3800,[28,29]),
           ('return-walk',panel(scancodes[controls[2]])+'\n3200 41 1\n3350 41 0\n3800 79 1\n5000 79 0\n',5700,[14,741])]
    results=[run_case(output,*case,environment,reuse=args.resume,changed_resources=changed) for case in cases]
    cameras=[re.search(r'camera=(-?\d+),(-?\d+)',item['summary']).groups()
             for item in results if item['case'] in ('city','return-walk')]
    if len(cameras)!=2 or cameras[0]==cameras[1]:raise RuntimeError('Return walk did not actually move the camera')
    if file_hash(args.save)!=private_save_hash:raise RuntimeError('Source fixture changed')
    report=dict(executable_sha256=file_hash(output/'h1_mission.exe'),profile_sha256=file_hash(args.profile),
                render=[2560,1440],video_driver=environment['SDL_VIDEODRIVER'],before=before,cases=results,
                native_textures=installed,private_save_sha256=private_save_hash,source_fixture_unchanged=True,
                scope='City ground, HUD, inventory, attributes, skills, quests, system menu and short return walk; other UI panels reviewed offline')
    atomic_json(output/'results.json',report)


if __name__=='__main__':main()
