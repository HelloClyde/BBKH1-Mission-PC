"""Load an editor-produced save, equip its new weapon via the original UI, save, and reload."""
import argparse
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
from save_editor.model import SaveDocument
from save_editor.catalog import load_catalog


def verify(build, source_save, output, max_level=False):
    """Keep the supplied save immutable and run real game scenarios in a fresh private directory."""
    build, source_save, output = map(lambda p: Path(p).resolve(), (build, source_save, output))
    if output.exists(): raise ValueError('Use a fresh game verification directory')
    output.mkdir(parents=True)
    def stage(source, destination):
        source, destination = Path(source), Path(destination)
        if source.suffix == '.lysav' or source.name == 'LyxzConfigInf.txt': return shutil.copy2(source, destination)
        try: os.link(source, destination)
        except OSError: shutil.copy2(source, destination)
        return str(destination)
    shutil.copytree(build / 'data', output / 'data', copy_function=stage)
    for name in ('h1_mission.exe', 'SDL2.dll'): shutil.copy2(build / name, output / name)
    target = output / 'data/lyxz1.lysav'; shutil.copy2(source_save, target)
    document = SaveDocument.load(target)
    edits = {'gold': 1234567, 'physique': 100, 'agility': 150, 'constitution': 120,
             'spirit_points': 100, 'skill_points': 100, 'health': 500, 'max_health': 5000,
             'defense': 432, 'attribute_points': 99}
    if max_level:
        # The original editor test deliberately overrides max HP to 5000. Use a normal
        # base maximum for the level-up test so re-equipping does not leave overfilled HP.
        edits['max_health'] = 500 + (5 * edits['physique'] + 3 * document.read_word(0, 0x38)) // 2
    document.update(0, edits); catalog = load_catalog()
    if max_level:
        old_level = document.read_word(0, 0x38)
        old_learning_points = document.values(0)['learning_points']
        old_experience = struct.unpack_from('<I', document.actors, 0x3C)[0]
        document.maximize_level(0)
        leveled = document.to_bytes()
        assert not document.maximize_level(0) and document.to_bytes() == leveled
    document.add_item(0, 6002, 1, catalog); document.add_item(0, 6806, 5, catalog)
    backup = document.save()
    assert backup.read_bytes() == source_save.read_bytes()
    assert target.read_bytes()[16 + 5 * 0x7d8:] == source_save.read_bytes()[16 + 5 * 0x7d8:]
    load = ['300 81 1', '450 81 0', '600 40 1', '750 40 0', '1000 40 1', '1150 40 0']
    def click(time, x, y):
        return [f'{time} 0 {0xc0000000 | y << 16 | x}', f'{time + 80} 0 {0x80000000 | y << 16 | x}']
    inventory = load + ['2400 19 1', '2550 19 0']
    equip = inventory + click(2850, 60, 67) + click(3200, 183, 65)
    equip += ['4000 41 1', '4150 41 0', '4400 41 1', '4550 41 0', '4800 81 1', '4950 81 0',
              '5200 40 1', '5350 40 0', '5800 40 1', '5950 40 0', '6400 40 1', '6550 40 0']
    environment = os.environ.copy(); environment.update(SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    scenarios = []
    for name, duration, lines in [('inventory', 3600, inventory), ('equip-save', 7300, equip),
                                  ('reload-character', 3600, load + ['2400 12 1', '2550 12 0'])]:
        script = output / (name + '.txt'); script.write_text('\n'.join(lines) + '\n')
        result = subprocess.run([str(output / 'h1_mission.exe'), str(duration), name + '.bmp', str(script)],
                                cwd=output, env=environment, capture_output=True, text=True, timeout=45)
        (output / (name + '.log')).write_text(result.stdout + result.stderr, encoding='utf-8')
        assert result.returncode == 0 and 'failed=0' in result.stderr, result.stderr
        scenarios.append({'name': name, 'exit_code': result.returncode})
    restored = SaveDocument.load(target); values = restored.values(0)
    for key in ('gold', 'physique', 'agility', 'constitution', 'spirit_points', 'skill_points', 'attribute_points'):
        assert values[key] == edits[key], (key, values[key])
    if max_level:
        assert restored.read_word(0, 0x38) == 99
        assert values['learning_points'] == old_learning_points + 49 - old_level // 2
        assert struct.unpack_from('<IIII', restored.actors, 0x3C) == (max(old_experience, 93200), 0, 1000, 94200)
    assert restored.read_word(0, 16) == 6002
    assert not any(amount and item == 6002 for amount, item in restored.inventory(0))
    assert any(amount == 5 and item == 6806 for amount, item in restored.inventory(0))
    assert values['defense'] == 50 and values['max_health'] > 589 and values['max_health'] != 5000
    assert values['health'] <= values['max_health']
    report = {'complete': True, 'scenarios': scenarios, 'gold': values['gold'], 'base_attributes_preserved': True,
              'weapon_equipped_by_original_game': restored.read_word(0, 16), 'weapon_removed_from_bag': True,
              'potion_quantity_preserved': 5, 'original_backup_exact': True, 'editor_tail_preserved': True,
              'game_rebuilt_derived_stats': {'max_health': values['max_health'], 'defense': values['defense'],
                                           'attack_min': values['attack_min'], 'attack_max': values['attack_max']}}
    if max_level:
        report['max_level'] = {'level': restored.read_word(0, 0x38), 'learning_points': values['learning_points'],
                               'xp_bar_valid_after_game_save': True, 'duplicate_rewards': False}
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(report))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('build', 'save', 'out'): parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--max-level', action='store_true', help='Validate one-click max level and original rewards')
    args = parser.parse_args(); verify(args.build, args.save, args.out, args.max_level)
