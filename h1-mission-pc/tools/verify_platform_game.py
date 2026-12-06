"""Run the complete native game against private data, including save/restart/load."""
import argparse
import configparser
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]


def verify(executable, data, output, bundle=False, video='dummy', expect_hd=False):
    """Use real SDL key scripts and never touch an existing player's test directory."""
    executable, data, output = executable.resolve(), data.resolve(), output.resolve()
    output.mkdir(parents=True, exist_ok=False)
    if bundle:
        preferences = Path.home() / 'Library/Application Support/BBKH1/Mission'
        if preferences.exists():
            raise ValueError('Bundle check requires a fresh CI account, not existing player preferences')
        game_root, save_root = data, preferences / 'data'
    else:
        game_root = output / 'game'
        shutil.copytree(data, game_root)
        save_root = game_root / 'data'
    env = dict(os.environ, SDL_VIDEODRIVER=video, SDL_AUDIODRIVER='dummy',
               SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT='0xffff/0xffff')
    if expect_hd:env['H1_SCRIPT_PACED']='1'
    report = dict(executable_sha256=hashlib.sha256(executable.read_bytes()).hexdigest(),
                  bundle_paths=bundle, video_driver=video, scenarios=[])
    camera = None
    for name, duration, script in [('title', 600, None), ('character', 1000, 'new-game'),
                                   ('save', 7400, 'save'), ('load', 2800, 'load'),
                                   ('settings', 1400, 'settings')]:
        if expect_hd and script:duration=max(10000,duration*4+4000)
        capture = output / (name + '.bmp')
        command = [str(executable), str(duration), str(capture)]
        if script:
            command.append(str(ROOT / 'tests' / (script + '.txt')))
        if not bundle:
            command += ['--data-root', str(game_root)]
        run = subprocess.run(command, cwd=output, env=env, capture_output=True, timeout=90 if expect_hd else 60)
        log = (run.stdout + run.stderr).decode('utf-8', errors='replace')
        (output / (name + '.log')).write_text(log, encoding='utf-8')
        trace = ((preferences if bundle else game_root) / 'native-trace.log').read_text(encoding='utf-8')
        (output / (name + '-trace.log')).write_text(trace, encoding='utf-8')
        assert run.returncode == 0 and 'failed=0' in log, log
        if expect_hd and script:
            times=[int(t) for t in re.findall(r'^INPUT (\d+) ',trace,re.M)]
            assert times and all(a<b for a,b in zip(times,times[1:])), 'HD replay collapsed separate input states'
        pcm = int(re.search(r'nonzero=(\d+)', log)[1])
        assert pcm > 0, log
        with Image.open(capture) as frame:
            assert frame.width >= 480 and frame.height >= 272
            if expect_hd: assert frame.size == (2560,1440), frame.size
            assert len(frame.convert('RGB').getcolors(frame.width * frame.height)) > 500
            frame.save(output / (name + '.png'))
        position = re.search(r'failed=0 camera=(\d+,\d+)', log)[1]
        if name == 'save':
            saved = (save_root / 'lyxz1.lysav').read_bytes()
            assert saved[:11] == b'VERSION-2.0' and len(saved) == 16798
            # Saving returns to title and clears the camera; the native file
            # service records its live value before writing the encoded save.
            camera = re.search(r'WORLD save camera=(\d+,\d+)', trace)[1]
            report['save'] = dict(bytes=len(saved), camera=camera,
                                  sha256=hashlib.sha256(saved).hexdigest())
        if name == 'load':
            # Slot previews also open/close the save; the final close follows
            # the actual complete load, before gameplay advances again.
            restored = re.findall(r'WORLD load camera=(\d+,\d+)', trace)[-1]
            assert restored == camera, (restored, camera)
            report['restored_camera'] = restored
        report['scenarios'].append(dict(name=name, nonzero_pcm_samples=pcm, camera=position))
    assert (output / 'title.png').read_bytes() != (output / 'character.png').read_bytes()
    if bundle:
        assert (preferences / 'mission-pc.ini').is_file()
        assert not list((game_root / 'data').glob('*.lysav'))
    if expect_hd:
        assert bundle, 'HD release acceptance requires actual app bundle paths'
        identity=json.loads((data/'data-build.json').read_text())
        assert identity['quality']=='2k' and identity['texture_count']==1232 and identity['animation_count']==105
        assert len(list((data/'data/textures').glob('*.h1tx')))==1232
        assert len(list((data/'data/textures/animations').glob('*.h1an')))==105
        assert 'TEXTURE_TILE ' in (output/'save-trace.log').read_text()
        report['hd']=dict(complete=True,render=[2560,1440],textures=1232,animation_packs=105,
            paced_test_input=True,
            profile_sha256=identity['profile_sha256'],bundle_resources_read_only=True,
            preferences=verify_hd_preferences(executable,data,output,preferences,env))
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(report, indent=2))


def verify_hd_preferences(executable,data,output,preferences,env):
    """Run the actual app with old defaults and custom settings; keep saved progress exact."""
    config=preferences/'mission-pc.ini'
    original=(data/'original-defaults.ini').read_text()
    accepted=config.read_bytes()
    protected={p:p.read_bytes() for p in (preferences/'data').glob('*.lysav')}
    settings=preferences/'data/LyxzConfigInf.txt';protected[settings]=settings.read_bytes()
    old=original.replace('map_view_percent=100','map_view_percent=175')+'\n[weather]\nmode=off\nintensity=33\n'
    custom=old.replace('render_width=1280','render_width=1920').replace('render_height=720','render_height=1080').replace('cache_mb=64','cache_mb=320')
    checks=[]
    try:
        for name,text,dimensions in [('old-factory',old,(2560,1440)),('custom',custom,(1920,1080))]:
            config.write_text(text)
            capture=output/(name+'.bmp')
            run=subprocess.run([str(executable),'600',str(capture)],cwd=output,env=env,capture_output=True,timeout=60)
            log=(run.stdout+run.stderr).decode('utf-8',errors='replace')
            (output/(name+'.log')).write_text(log)
            assert run.returncode==0 and 'failed=0' in log,log
            with Image.open(capture) as frame:assert frame.size==dimensions,frame.size
            actual=config.read_text();parsed=configparser.ConfigParser();parsed.read_string(actual)
            assert parsed['gameplay']['map_view_percent']=='175' and parsed['weather']['intensity']=='33'
            if name=='old-factory':
                assert parsed['assets']['cache_mb']=='256' and parsed['display']['filter']=='linear'
                assert config.with_name(config.name+'.before-hd').read_text()==old
            else:assert actual==custom
            assert all(p.read_bytes()==contents for p,contents in protected.items()),'Player data changed during title-only upgrade'
            checks.append(name)
    finally:config.write_bytes(accepted)
    return dict(complete=True,checks=checks,save_and_game_settings_unchanged=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--executable', type=Path, required=True)
    parser.add_argument('--data', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--bundle', action='store_true')
    parser.add_argument('--video', default='dummy', help='Use cocoa for actual Mac windows in CI')
    parser.add_argument('--expect-hd', action='store_true', help='Require embedded 2K data and test Mac default upgrades')
    args = parser.parse_args()
    verify(args.executable, args.data, args.out, args.bundle, args.video, args.expect_hd)
