"""Run the complete native game against private data, including save/restart/load."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]


def verify(executable, data, output, bundle=False, video='dummy'):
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
    env = dict(os.environ, SDL_VIDEODRIVER=video, SDL_AUDIODRIVER='dummy')
    report = dict(executable_sha256=hashlib.sha256(executable.read_bytes()).hexdigest(),
                  bundle_paths=bundle, video_driver=video, scenarios=[])
    camera = None
    for name, duration, script in [('title', 600, None), ('character', 1000, 'new-game'),
                                   ('save', 7400, 'save'), ('load', 2800, 'load'),
                                   ('settings', 1400, 'settings')]:
        capture = output / (name + '.bmp')
        command = [str(executable), str(duration), str(capture)]
        if script:
            command.append(str(ROOT / 'tests' / (script + '.txt')))
        if not bundle:
            command += ['--data-root', str(game_root)]
        run = subprocess.run(command, cwd=output, env=env, capture_output=True, timeout=60)
        log = (run.stdout + run.stderr).decode('utf-8', errors='replace')
        (output / (name + '.log')).write_text(log, encoding='utf-8')
        trace = ((preferences if bundle else game_root) / 'native-trace.log').read_text(encoding='utf-8')
        (output / (name + '-trace.log')).write_text(trace, encoding='utf-8')
        assert run.returncode == 0 and 'failed=0' in log, log
        pcm = int(re.search(r'nonzero=(\d+)', log)[1])
        assert pcm > 0, log
        with Image.open(capture) as frame:
            assert frame.width >= 480 and frame.height >= 272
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
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--executable', type=Path, required=True)
    parser.add_argument('--data', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--bundle', action='store_true')
    parser.add_argument('--video', default='dummy', help='Use cocoa for actual Mac windows in CI')
    args = parser.parse_args()
    verify(args.executable, args.data, args.out, args.bundle, args.video)
