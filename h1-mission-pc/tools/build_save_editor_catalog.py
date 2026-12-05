"""Generate the editor catalog from original item records, without a runtime game dependency."""
import json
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
    output = root / 'h1-mission-pc/tools/save_editor/catalog.json'
    output.write_text(json.dumps({'format': 1, 'source': 'assets/mission/records/type-06', 'items': items}, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(f'Generated {len(items)} original item definitions')


if __name__ == '__main__':
    main()
