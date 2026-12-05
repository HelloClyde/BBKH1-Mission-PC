"""Read the original save encoding and patch only confirmed actor fields and bags."""
from dataclasses import dataclass
from datetime import datetime
import os
from pathlib import Path
import struct
import tempfile
from .progression import MAX_LEVEL, experience_thresholds, level_stat_gains

ACTOR_SIZE = 0x7D8
ACTOR_COUNT = 5
HEADER_SIZE = 16
ACTOR_END = HEADER_SIZE + ACTOR_SIZE * ACTOR_COUNT
BAGS = {'backpack': (0xB8, 51), 'storage': (0x184, 32)}
SAFE_ATTACK_MAX = 16000
SAFE_RESOURCE_MAX = 30000


def decode_byte(value):
    """Original savegame_decode_bytes permutation, including its zero/255 sentinels."""
    if value == 0 or value == 255:
        return value
    for limit, delta in ((8, -43), (21, 104), (44, -56), (132, 81),
                         (154, 124), (164, 90), (230, 138), (254, 48)):
        if value <= limit:
            return (value + delta) & 255
    raise AssertionError(value)


DECODE = bytes(decode_byte(value) for value in range(256))
assert len(set(DECODE)) == 256
inverse = bytearray(256)
for encoded, decoded in enumerate(DECODE):
    inverse[decoded] = encoded
ENCODE = bytes(inverse)


@dataclass(frozen=True)
class Field:
    key: str
    label: str
    offset: int
    maximum: int = 32767
    size: int = 2


FIELDS = (
    Field('gold', '金币', 4, 2147483647, 4),
    Field('physique', '体格', 0x1C, 999), Field('agility', '敏捷', 0x1E, 999),
    Field('constitution', '体质', 0x20, 999), Field('spirit_points', '基础灵气', 0x22, 999),
    Field('skill_points', '基础技能', 0x24, 999),
    Field('health', '生命', 0x5A, SAFE_RESOURCE_MAX), Field('max_health', '生命上限', 0x6C, SAFE_RESOURCE_MAX),
    Field('spirit', '灵气', 0x5C, SAFE_RESOURCE_MAX), Field('max_spirit', '灵气上限', 0x6E, SAFE_RESOURCE_MAX),
    Field('skill', '技能值', 0x5E, SAFE_RESOURCE_MAX), Field('max_skill', '技能值上限', 0x70, SAFE_RESOURCE_MAX),
    Field('attribute_points', '可分配属性点', 0x72, 99), Field('learning_points', '修炼点', 0x76),
    Field('attack_min', '攻击下限', 0x60, SAFE_ATTACK_MAX), Field('attack_max', '攻击上限', 0x62, SAFE_ATTACK_MAX),
    Field('spirit_attack_min', '灵气攻击下限', 0x64, SAFE_ATTACK_MAX), Field('spirit_attack_max', '灵气攻击上限', 0x66, SAFE_ATTACK_MAX),
    Field('skill_attack_min', '技能攻击下限', 0x68, SAFE_ATTACK_MAX), Field('skill_attack_max', '技能攻击上限', 0x6A, SAFE_ATTACK_MAX),
    Field('defense', '防御', 0x52, SAFE_RESOURCE_MAX), Field('spirit_defense', '灵气防御', 0x54, SAFE_RESOURCE_MAX),
    Field('skill_defense', '技能防御', 0x56, SAFE_RESOURCE_MAX), Field('evasion_rating', '闪避', 0x58),
    Field('hit_rating', '命中', 0x4C), Field('agility_rating', '行动属性', 0x4E),
    Field('movement_rate', '移动属性', 0x50, 140),
)
FIELD_BY_KEY = {field.key: field for field in FIELDS}
PROGRESSION_FIELDS = (
    Field('level', '等级', 0x38, 99),
    Field('experience', '累计经验', 0x3C, 0xFFFFFFFF, 4),
    Field('level_experience', '本级经验', 0x40, 0xFFFFFFFF, 4),
    Field('experience_span', '升级经验差值', 0x44, 0xFFFFFFFF, 4),
    Field('next_level_experience', '下级经验阈值', 0x48, 0xFFFFFFFF, 4),
)


class SaveDocument:
    """Keep the complete original tail and unknown actor bytes intact."""

    def __init__(self, raw, path=None):
        self.original = bytes(raw)
        self.path = Path(path).resolve() if path else None
        if not ACTOR_END + 150 <= len(raw) <= 16 * 1024 * 1024:
            raise ValueError('存档大小不正确或文件不完整。')
        version = raw[:HEADER_SIZE].split(b'\0', 1)[0]
        if version not in (b'VERSION-1.0', b'VERSION-2.0'):
            raise ValueError('只支持原版 VERSION-1.0 / VERSION-2.0 的 .lysav 存档。')
        if version == b'VERSION-2.0' and len(raw) < 16798:
            raise ValueError('VERSION-2.0 存档尾部不完整，请使用完整文件。')
        self.actors = bytearray(raw[HEADER_SIZE:ACTOR_END].translate(DECODE))
        if not self.active_slots():
            raise ValueError('没有找到有效角色，请确认选择的是游戏存档。')

    @classmethod
    def load(cls, path):
        """Read a bounded save without changing any files."""
        path = Path(path)
        if path.stat().st_size > 16 * 1024 * 1024:
            raise ValueError('文件过大，不像使命存档。')
        return cls(path.read_bytes(), path)

    def read_word(self, slot, offset):
        """Read a little-endian word from a validated actor slot."""
        if not 0 <= slot < ACTOR_COUNT:
            raise ValueError('角色编号无效。')
        return struct.unpack_from('<H', self.actors, slot * ACTOR_SIZE + offset)[0]

    def active_slots(self):
        """Expose only existing characters with a legal original level."""
        return [slot for slot in range(ACTOR_COUNT)
                if self.read_word(slot, 0) and 1 <= self.read_word(slot, 0x38) <= 99]

    def values(self, slot):
        """Return the confirmed editable fields, without interpreting unknown bytes."""
        return {field.key: struct.unpack_from('<I' if field.size == 4 else '<H',
                self.actors, slot * ACTOR_SIZE + field.offset)[0] for field in FIELDS}

    def update(self, slot, values):
        """Validate the whole edit before mutating any actor fields."""
        if slot not in self.active_slots():
            raise ValueError('请选择存档中的有效角色。')
        candidate = self.values(slot)
        for key, value in values.items():
            if key not in FIELD_BY_KEY:
                raise ValueError('不支持的属性：' + key)
            field = FIELD_BY_KEY[key]
            if type(value) is not int or not 0 <= value <= field.maximum:
                raise ValueError(f'{field.label}应为 0～{field.maximum} 的整数。')
            candidate[key] = value
        for current, maximum in (('health', 'max_health'), ('spirit', 'max_spirit'), ('skill', 'max_skill')):
            # Existing out-of-range values are preserved unless this pair is edited.
            if {current, maximum} & values.keys() and candidate[current] > candidate[maximum]:
                raise ValueError(FIELD_BY_KEY[current].label + '不能高于上限。')
        for low, high in (('attack_min', 'attack_max'), ('spirit_attack_min', 'spirit_attack_max'), ('skill_attack_min', 'skill_attack_max')):
            if {low, high} & values.keys() and candidate[low] > candidate[high]:
                raise ValueError(FIELD_BY_KEY[low].label + '不能高于攻击上限。')
        for key, value in values.items():
            field = FIELD_BY_KEY[key]
            struct.pack_into('<I' if field.size == 4 else '<H', self.actors,
                             slot * ACTOR_SIZE + field.offset, value)

    def inventory(self, slot, bag='backpack'):
        """Return quantity/item pairs in original order, including unknown dynamic items."""
        offset, count = BAGS[bag]
        return [struct.unpack_from('<HH', self.actors, slot * ACTOR_SIZE + offset + index * 4)
                for index in range(count)]

    def maximize_level(self, slot):
        """Advance to 99 in memory, award original points once and keep the XP bar valid."""
        if slot not in self.active_slots():
            raise ValueError('请选择存档中的有效角色。')
        old_level = self.read_word(slot, 0x38)
        if old_level == MAX_LEVEL:
            return False
        thresholds = experience_thresholds()
        current = self.values(slot)
        changes = {key: current[key] + gain for key, gain in
                   level_stat_gains(old_level, MAX_LEVEL, current['physique']).items()}
        changes['attribute_points'] = min(99, current['attribute_points'] + 5 * (MAX_LEVEL - old_level))
        changes['learning_points'] = current['learning_points'] + MAX_LEVEL // 2 - old_level // 2
        for resource in ('health', 'spirit', 'skill'):
            changes[resource] = changes['max_' + resource]
        # Validate on a private copy so an overflowing old/hacked stat cannot partially level up.
        candidate = SaveDocument(self.to_bytes())
        candidate.update(slot, changes)
        offset = slot * ACTOR_SIZE
        old_experience = struct.unpack_from('<I', self.actors, offset + 0x3C)[0]
        progression = (MAX_LEVEL, max(old_experience, thresholds[MAX_LEVEL - 2]), 0,
                       thresholds[MAX_LEVEL - 1] - thresholds[MAX_LEVEL - 2], thresholds[MAX_LEVEL - 1])
        for field, value in zip(PROGRESSION_FIELDS, progression):
            struct.pack_into('<I' if field.size == 4 else '<H', candidate.actors, offset + field.offset, value)
        self.actors = candidate.actors
        return True

    def combat_repairs(self, slot, displayed=None):
        """Describe bounded cache repairs without touching level, equipment or campaign bytes."""
        if slot not in self.active_slots():
            raise ValueError('请选择存档中的有效角色。')
        values = self.values(slot)
        if displayed is not None:
            values.update(displayed)
        keys = ('attack_min', 'attack_max', 'spirit_attack_min', 'spirit_attack_max',
                'skill_attack_min', 'skill_attack_max', 'defense', 'spirit_defense',
                'skill_defense', 'health', 'max_health', 'spirit', 'max_spirit', 'skill', 'max_skill')
        repaired = {key: max(0, min(values[key], FIELD_BY_KEY[key].maximum)) for key in keys}
        for current, maximum in (('health', 'max_health'), ('spirit', 'max_spirit'), ('skill', 'max_skill'),
                                 ('attack_min', 'attack_max'), ('spirit_attack_min', 'spirit_attack_max'),
                                 ('skill_attack_min', 'skill_attack_max')):
            repaired[current] = min(repaired[current], repaired[maximum])
        return {key: value for key, value in repaired.items() if value != values[key]}

    def repair_combat_values(self, slot):
        """Stage a conservative repair; normal Save still creates a byte-exact original backup."""
        changes = self.combat_repairs(slot)
        self.update(slot, changes)
        return changes

    def set_quantity(self, slot, index, quantity, bag='backpack'):
        """Change an existing stack, compacting the bag when its quantity reaches zero."""
        if slot not in self.active_slots():
            raise ValueError('角色无效。')
        offset, count = BAGS[bag]
        if not 0 <= index < count or type(quantity) is not int or not 0 <= quantity <= 32767:
            raise ValueError('物品位置或数量无效。')
        entries = self.inventory(slot, bag)
        old_quantity, item_id = entries[index]
        if not old_quantity or not item_id:
            raise ValueError('请选择已有物品。')
        entries[index] = (quantity, item_id) if quantity else (0, 0)
        entries = [entry for entry in entries if entry[0] and entry[1]]
        entries.extend([(0, 0)] * (count - len(entries)))
        for number, entry in enumerate(entries):
            struct.pack_into('<HH', self.actors, slot * ACTOR_SIZE + offset + number * 4, *entry)

    def add_item(self, slot, item_id, quantity, catalog, bag='backpack'):
        """Add a verified original template; never invent dynamic-item pointers or equipment caches."""
        if slot not in self.active_slots() or item_id not in catalog:
            raise ValueError('请选择目录中的原版物品。')
        if type(quantity) is not int or not 1 <= quantity <= 32767:
            raise ValueError('数量应为 1～32767。')
        offset, count = BAGS[bag]
        entries = self.inventory(slot, bag)
        matches = [i for i, (amount, item) in enumerate(entries) if amount and item == item_id and amount + quantity <= 32767]
        empty = [i for i, (amount, item) in enumerate(entries) if not amount and not item]
        if not matches and not empty:
            raise ValueError('背包已满，或同类物品数量达到上限。')
        index = (matches or empty)[0]
        struct.pack_into('<HH', self.actors, slot * ACTOR_SIZE + offset + index * 4,
                         (entries[index][0] if matches else 0) + quantity, item_id)
        return index

    def to_bytes(self):
        """Re-encode only the actor block; untouched sections remain byte-for-byte identical."""
        return self.original[:HEADER_SIZE] + bytes(self.actors).translate(ENCODE) + self.original[ACTOR_END:]

    def save(self, destination=None):
        """Detect external changes, back up any replaced file, and write via an atomic rename."""
        target = Path(destination or self.path).resolve()
        output = self.to_bytes()
        if self.path and target == self.path and target.read_bytes() != self.original:
            raise ValueError('原存档已被游戏或其他程序修改，请重新打开后再编辑。')
        backup = None
        if target.exists():
            previous = target.read_bytes()
            suffix = datetime.now().strftime('%Y%m%d-%H%M%S-%f')
            backup = target.with_name(target.name + '.' + suffix + '.bak')
            with backup.open('xb') as stream:
                stream.write(previous)
                stream.flush(); os.fsync(stream.fileno())
        descriptor, temporary = tempfile.mkstemp(prefix='.' + target.name + '-', suffix='.tmp', dir=target.parent)
        try:
            with os.fdopen(descriptor, 'wb') as stream:
                stream.write(output); stream.flush(); os.fsync(stream.fileno())
            os.replace(temporary, target)
        finally:
            Path(temporary).unlink(missing_ok=True)
        self.path = target; self.original = output
        return backup
