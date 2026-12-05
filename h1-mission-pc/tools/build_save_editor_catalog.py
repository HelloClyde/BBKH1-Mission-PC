"""Generate the editor catalog from original item records, without a runtime game dependency."""
import json
import hashlib
from pathlib import Path
import struct


def main():
    """Read the original item definition layout used by item_definition_read."""
    root = Path(__file__).resolve().parents[2]
    items = []
    for path in sorted((root / 'assets/mission/records/type-06').glob('*.record')):
        data = path.read_bytes()
        if len(data) < 64:
            raise ValueError('Incomplete item record: ' + path.name)
        category, slot = data[:2]
        group = ('武器' if slot == 5 else '护甲／饰品') if category == 1 else {2: '药水', 3: '卷轴', 4: '任务物品', 5: '宝石'}.get(category, '其他')
        items.append({'id': int(path.stem), 'name': data[4:20].split(b'\0')[0].decode('gbk'),
                      'category': category, 'slot': slot, 'group': group,
                      'required_level': struct.unpack_from('<H', data, 20)[0] if category == 1 else 0,
                      'required_physique': struct.unpack_from('<H', data, 22)[0] if category == 1 else 0})
    script_path = root / 'assets/mission/scripts/00098.script'
    script = script_path.read_bytes()
    if script[:10] != b'SCRIPT\0\0\0\0':
        raise ValueError('Invalid original level script header')
    thresholds = []
    # script_run_resource(98, 2, level - 1) starts at offset 10 + 12*(level-1) + 1.
    for level in range(1, 100):
        cursor = 10 + (level - 1) * 12 + 1
        if script[cursor] != 0x27 or script[cursor + 5] != 3:
            raise ValueError('Invalid experience entry for level ' + str(level))
        thresholds.append(struct.unpack_from('<I', script, cursor + 1)[0])
    if not all(0 < a < b for a, b in zip(thresholds, thresholds[1:])):
        raise ValueError('Experience thresholds must increase')
    progression = {'source': 'assets/mission/scripts/00098.script',
                   'sha256': hashlib.sha256(script).hexdigest(), 'thresholds': thresholds}
    output = root / 'h1-mission-pc/tools/save_editor/catalog.json'
    output.write_text(json.dumps({'format': 1, 'source': 'assets/mission/records/type-06',
                                 'items': items, 'progression': progression}, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(f'Generated {len(items)} original item definitions')


if __name__ == '__main__':
    main()
