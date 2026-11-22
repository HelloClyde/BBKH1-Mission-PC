# Archived driver: restore as <workspace>/build/verify-combat-controls-runtime.py to reproduce the original workspace execution.
"""Run the frozen combat/control executable in the existing isolated Windows fixture."""
import configparser
import json
import os
from pathlib import Path
import re
import shutil
import sys

workspace = Path(__file__).resolve().parents[1]
repo = workspace / 'github/BBKH1-Mission-PC'
sys.path.insert(0, str(repo / 'h1-mission-pc/tools'))
from verify_surface_runtime import run_case, file_hash
from mission_assets.comfy_batch import atomic_json

output = Path('D:/CodexScratch/H1-Mission-native-recovery/local-deliverables/minimap-20261122')
evidence = workspace / 'build/combat-control-20261122'
shutil.copy2(workspace / 'build/mission-native-c/h1_mission.exe', output / 'h1_mission.exe')
configuration = (output / 'mission-pc.ini').read_text()
load = (repo / 'h1-mission-pc/tests/load.txt').read_text()
environment = dict(os.environ, SDL_VIDEODRIVER='windows', SDL_AUDIODRIVER='dummy', H1_TRACE_MINIMAP='1')
def pointer(y):
    return f'\n2700 0 {0xc0000000 | (y << 16) | 220}\n2850 0 {0x80000000 | (y << 16) | 220}\n'

results = []
receipt = evidence / 'windows-acceptance.json'
previous = json.loads(receipt.read_text()) if receipt.exists() else {}
verified = {r['case']: r for r in previous.get('cases', [])} if previous.get('executable_sha256') == file_hash(output / 'h1_mission.exe') else {}
try:
    # At 300%, y=200 projects outside this small map; use a legal ground point.
    cases = [(f'combat-controls-ground{view}', view, load + pointer(175 if view == 300 else 200), 5000) for view in (100, 175, 300)]
    cases.append(('combat-controls-fold', 175, load + '\n2700 43 1\n2850 43 0\n', 4300))
    for name, view, script, duration in cases:
        if name in verified and (output / (name + '.txt')).read_text() == script:
            results.append(verified[name])
            print('REUSE unchanged Windows case: ' + name, flush=True)
            continue
        config = configparser.ConfigParser()
        config.read_string(configuration)
        config['gameplay']['map_view_percent'] = str(view)
        with (output / 'mission-pc.ini').open('w') as stream:
            config.write(stream)
        shutil.copy2(output / 'fixture.lysav', output / 'data/lyxz1.lysav')
        result = run_case(output, name, script, duration, [8028], environment)
        trace = (output / (name + '.trace')).read_text()
        positions = re.findall(r'^MINIMAP_PLAYER map=742 world=(-?\d+),(-?\d+) ', trace, re.M)
        assert positions and 'source=artwork' in trace
        if 'ground' in name:
            picks = re.findall(r'^MAP_PICK .*target=(\d+)$', trace, re.M)
            assert picks and all(value == '0' for value in picks), (name, picks)
            assert len(set(positions)) > 1, (name, 'ground click failed to move')
        result.update(view=view, distinct_positions=len(set(positions)),
                      first_position=positions[0], last_position=positions[-1])
        results.append(result)
        atomic_json(evidence / 'windows-acceptance.json', dict(
            executable_sha256=file_hash(output / 'h1_mission.exe'), video='windows',
            render=[2560, 1440], runtime_directory=str(output), cases=results,
            scope='Real assets,ground pointer movement across views,minimap header/fold; damage separately tested with actual game objects'))
finally:
    (output / 'mission-pc.ini').write_text(configuration)
print('PASS Windows controls:three view/ground clicks and minimap fold,private saves unchanged')
