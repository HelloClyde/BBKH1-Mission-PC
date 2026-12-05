"""Load the bundled names and requirements extracted from original item records."""
import json
from pathlib import Path

SLOT_NAMES = {1: '头部', 2: '身体', 3: '手部', 4: '足部', 5: '武器', 6: '副手',
              7: '手镯', 8: '护身符', 9: '项链', 10: '戒指'}


def load_catalog():
    """The checked catalog is bundled with both the source tool and its executable."""
    data = json.loads(Path(__file__).with_name('catalog.json').read_text(encoding='utf-8'))
    return {item['id']: item for item in data['items']}


def item_name(item_id, catalog):
    """Retain unknown/random items rather than silently replacing them with base equipment."""
    return catalog.get(item_id, {}).get('name', f'随机／未知物品 #{item_id}') if item_id else '空'
