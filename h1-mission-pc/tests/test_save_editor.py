"""Protect original save bytes, validate edits atomically and prove backup/conflict behavior."""
import os
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from save_editor.model import SaveDocument, ACTOR_SIZE, ACTOR_END, ENCODE, DECODE, PROGRESSION_FIELDS, FIELD_BY_KEY
from save_editor.catalog import load_catalog
from save_editor.progression import experience_thresholds


def sample_save():
    """Construct legal input state independently of editor update methods."""
    actors = bytearray(5 * ACTOR_SIZE)
    for slot in (0, 1):
        offset = slot * ACTOR_SIZE
        struct.pack_into('<H', actors, offset, 3004 if not slot else 3103)
        struct.pack_into('<H', actors, offset + 0x38, 10)
        struct.pack_into('<I', actors, offset + 4, 650)
        struct.pack_into('<HHH', actors, offset + 0x5A, 100, 80, 60)
        struct.pack_into('<HHH', actors, offset + 0x6C, 200, 100, 80)
        struct.pack_into('<HH', actors, offset + 0x60, 5, 8)
        actors[offset + 0x390:offset + 0x490] = bytes(range(256))
    return b'VERSION-2.0\0\0\0\0\0' + bytes(actors).translate(ENCODE) + bytes(range(256)) * 32


class SaveEditorTests(unittest.TestCase):
    def setUp(self):
        self.raw = sample_save(); self.document = SaveDocument(self.raw); self.catalog = load_catalog()

    def test_unedited_file_is_exact_and_codec_covers_every_byte(self):
        self.assertEqual(self.raw, self.document.to_bytes())
        self.assertEqual(bytes(range(256)), bytes(range(256)).translate(ENCODE).translate(DECODE))

    def test_selected_actor_field_does_not_touch_other_bytes(self):
        self.document.update(1, {'gold': 1234567})
        expected = bytearray(self.raw)
        expected[16 + ACTOR_SIZE + 4:16 + ACTOR_SIZE + 8] = struct.pack('<I', 1234567).translate(ENCODE)
        self.assertEqual(expected, self.document.to_bytes())

    def test_max_level_original_rewards_xp_and_only_selected_actor_bytes(self):
        before = self.document.to_bytes()
        self.assertTrue(self.document.maximize_level(1))
        values = self.document.values(1)
        self.assertEqual(99, self.document.read_word(1, 0x38))
        self.assertEqual((93200, 0, 1000, 94200), struct.unpack_from('<IIII', self.document.actors, ACTOR_SIZE + 0x3C))
        self.assertEqual((99, 44, 267, 333, 233, 124), tuple(values[key] for key in
            ('attribute_points', 'learning_points', 'hit_rating', 'max_health', 'max_spirit', 'max_skill')))
        for resource in ('health', 'spirit', 'skill'):
            self.assertEqual(values[resource], values['max_' + resource])
        keys = ('attribute_points', 'learning_points', 'hit_rating', 'health', 'spirit', 'skill',
                'max_health', 'max_spirit', 'max_skill')
        allowed = set()
        for field in list(PROGRESSION_FIELDS) + [FIELD_BY_KEY[key] for key in keys]:
            allowed.update(range(16 + ACTOR_SIZE + field.offset, 16 + ACTOR_SIZE + field.offset + field.size))
        after = self.document.to_bytes()
        self.assertTrue(all(a == b or index in allowed for index, (a, b) in enumerate(zip(before, after))))
        self.assertFalse(self.document.maximize_level(1))
        self.assertEqual(after, self.document.to_bytes())

    def test_max_level_near_cap_preserves_earned_xp_and_rewards_once(self):
        struct.pack_into('<H', self.document.actors, 0x38, 98)
        struct.pack_into('<I', self.document.actors, 0x3C, 123456)
        self.document.update(0, {'attribute_points': 97, 'learning_points': 110, 'physique': 1})
        self.document.maximize_level(0)
        self.assertEqual(123456, struct.unpack_from('<I', self.document.actors, 0x3C)[0])
        values = self.document.values(0)
        self.assertEqual((99, 110, 202), (values['attribute_points'], values['learning_points'], values['max_health']))

    def test_max_level_from_one_grants_even_level_learning_rewards(self):
        struct.pack_into('<H', self.document.actors, 0x38, 1)
        self.document.maximize_level(0)
        self.assertEqual(49, self.document.values(0)['learning_points'])
        self.assertEqual(99, self.document.values(0)['attribute_points'])

    def test_max_level_overflow_and_invalid_actor_do_not_partially_apply(self):
        self.document.update(0, {'max_health': 30000})
        before = self.document.to_bytes()
        with self.assertRaises(ValueError): self.document.maximize_level(0)
        with self.assertRaises(ValueError): self.document.maximize_level(4)
        self.assertEqual(before, self.document.to_bytes())

    def test_bundled_experience_table_matches_original_script(self):
        # The installed package needs only catalog.json; the source test checks its provenance.
        path = Path(__file__).resolve().parents[2] / 'assets/mission/scripts/00098.script'
        script = path.read_bytes()
        actual = [struct.unpack_from('<I', script, 12 + index * 12)[0] for index in range(99)]
        self.assertEqual(actual, experience_thresholds())

    def test_overflow_repair_keeps_campaign_equipment_and_backups_exact(self):
        struct.pack_into('<HH', self.document.actors, 0x60, 32897, 32908)
        struct.pack_into('<H', self.document.actors, 0x52, 32958)
        struct.pack_into('<H', self.document.actors, 0x6C, 33626)
        raw = self.document.to_bytes()
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'lyxz1.lysav';path.write_bytes(raw)
            document=SaveDocument.load(path);changes=document.repair_combat_values(0)
            self.assertEqual({'attack_min':16000,'attack_max':16000,'defense':30000,'max_health':30000},changes)
            backup=document.save();self.assertEqual(raw,backup.read_bytes())
            repaired=path.read_bytes();allowed=set()
            for key in changes:
                field=FIELD_BY_KEY[key];allowed.update(range(16+field.offset,16+field.offset+field.size))
            self.assertTrue(all(a==b or i in allowed for i,(a,b) in enumerate(zip(raw,repaired))))
            self.assertEqual({},document.repair_combat_values(0))

    def test_invalid_edits_are_transactional(self):
        for invalid in ({'gold': -1}, {'movement_rate': 141}, {'health': 201}, {'attack_min': 9}, {'gold': 123, 'defense': 40000}):
            with self.assertRaises(ValueError): self.document.update(0, invalid)
            self.assertEqual(self.raw, self.document.to_bytes())

    def test_add_original_weapon_and_preserve_dynamic_items(self):
        struct.pack_into('<HH', self.document.actors, 0xB8, 1, 0x4001)
        self.assertEqual(1, self.document.add_item(0, 6004, 1, self.catalog))
        self.document.add_item(0, 6004, 2, self.catalog)
        self.assertEqual([(1, 0x4001), (3, 6004)], self.document.inventory(0)[:2])
        output = self.document.to_bytes()
        self.assertEqual(self.raw[ACTOR_END:], output[ACTOR_END:])
        self.assertEqual(self.raw[16 + ACTOR_SIZE:ACTOR_END], output[16 + ACTOR_SIZE:ACTOR_END])

    def test_remove_stack_compacts_and_preserves_other_items(self):
        for item in (6002, 6004): self.document.add_item(0, item, 1, self.catalog)
        self.document.set_quantity(0, 0, 0)
        self.assertEqual([(1, 6004), (0, 0)], self.document.inventory(0)[:2])

    def test_full_bag_rejects_insertion_without_mutation(self):
        for index in range(51): struct.pack_into('<HH', self.document.actors, 0xB8 + index * 4, 32767, 6002)
        before = self.document.to_bytes()
        with self.assertRaises(ValueError): self.document.add_item(0, 6004, 1, self.catalog)
        self.assertEqual(before, self.document.to_bytes())

    def test_unknown_template_is_rejected(self):
        with self.assertRaises(ValueError): self.document.add_item(0, 65535, 1, self.catalog)

    def test_backup_matches_original_and_second_save_is_also_backed_up(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'lyxz1.lysav'; path.write_bytes(self.raw)
            document = SaveDocument.load(path); document.update(0, {'gold': 99999})
            backup = document.save()
            self.assertEqual(self.raw, backup.read_bytes())
            first = path.read_bytes(); document.update(0, {'gold': 88888}); second = document.save()
            self.assertNotEqual(backup, second); self.assertEqual(first, second.read_bytes())
            self.assertEqual(88888, SaveDocument.load(path).values(0)['gold'])

    def test_external_change_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'lyxz1.lysav'; path.write_bytes(self.raw)
            document = SaveDocument.load(path); path.write_bytes(self.raw + b'changed')
            with self.assertRaisesRegex(ValueError, '重新打开'): document.save()
            self.assertEqual(self.raw + b'changed', path.read_bytes())

    def test_failed_atomic_replace_preserves_source_and_backup(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'lyxz1.lysav'; path.write_bytes(self.raw)
            document = SaveDocument.load(path); document.update(0, {'gold': 111})
            with patch('save_editor.model.os.replace', side_effect=OSError('test write failure')):
                with self.assertRaises(OSError): document.save()
            self.assertEqual(self.raw, path.read_bytes())
            self.assertEqual(self.raw, next(Path(directory).glob('*.bak')).read_bytes())
            self.assertFalse(list(Path(directory).glob('*.tmp')))

    def test_unsupported_and_incomplete_inputs_are_rejected(self):
        for raw in (b'', self.raw[:1000], self.raw[:16797], b'not-a-save-file!!' + self.raw[16:]):
            with self.assertRaises(ValueError): SaveDocument(raw)

    def test_old_header_and_its_padding_are_preserved(self):
        raw = b'VERSION-1.0\0\xcd\xcd\xcd\xcd' + self.raw[16:]
        self.assertEqual(raw, SaveDocument(raw).to_bytes())

    def test_save_as_does_not_touch_input(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'lyxz1.lysav'; path.write_bytes(self.raw)
            document = SaveDocument.load(path); document.update(0, {'gold': 1234})
            other = path.with_name('lyxz2.lysav'); self.assertIsNone(document.save(other))
            self.assertEqual(self.raw, path.read_bytes())
            self.assertEqual(1234, SaveDocument.load(other).values(0)['gold'])


if __name__ == '__main__': unittest.main()
