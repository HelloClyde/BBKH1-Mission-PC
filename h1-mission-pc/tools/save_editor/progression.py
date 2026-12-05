"""Original level thresholds and the level-dependent part of actor stats."""
import json
from pathlib import Path

MAX_LEVEL = 99


def experience_thresholds():
    """Load the original script table bundled with the standalone editor."""
    data = json.loads(Path(__file__).with_name('catalog.json').read_text(encoding='utf-8'))
    thresholds = data['progression']['thresholds']
    if len(thresholds) != MAX_LEVEL or not all(type(value) is int for value in thresholds):
        raise ValueError('升级经验表不完整，请重新安装完整修改器。')
    if not all(0 < a < b < 2**32 for a, b in zip(thresholds, thresholds[1:])):
        raise ValueError('升级经验表无效。')
    return thresholds


def level_stat_gains(old_level, new_level, physique):
    """Apply stats.c's exact integer level gains, retaining existing equipment bonuses."""
    return {
        'hit_rating': 3 * (new_level - old_level),
        'max_health': (5 * physique + 3 * new_level) // 2 - (5 * physique + 3 * old_level) // 2,
        'max_spirit': 3 * new_level // 2 - 3 * old_level // 2,
        'max_skill': new_level // 2 - old_level // 2,
    }
