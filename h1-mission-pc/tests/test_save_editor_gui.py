"""Exercise real Tk widgets/commands on private test saves; no OS input injection is used."""
import os
from pathlib import Path
import sys
import tempfile
import struct
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from test_save_editor import sample_save
from save_editor.model import SaveDocument


@unittest.skipUnless(os.name == 'nt' or os.environ.get('DISPLAY'), 'Tk desktop display required')
class SaveEditorGuiTests(unittest.TestCase):
    def setUp(self):
        import tkinter as tk
        from save_editor.app import Editor
        self.directory = tempfile.TemporaryDirectory()
        self.path = Path(self.directory.name) / 'lyxz1.lysav'; self.path.write_bytes(sample_save())
        self.root = tk.Tk(); self.root.withdraw()
        self.errors = []; self.error_patch = patch('save_editor.app.messagebox.showerror', side_effect=lambda *args, **kwargs: self.errors.append(args))
        self.error_patch.start(); self.editor = Editor(self.root, self.path); self.root.update_idletasks()

    def tearDown(self):
        try: self.root.destroy()
        except Exception: pass
        self.error_patch.stop(); self.directory.cleanup()

    def button(self, text):
        """Find the actual widget by its user-visible label and invoke its bound command."""
        def children(widget):
            for child in widget.winfo_children():
                yield child
                yield from children(child)
        return next(widget for widget in children(self.root) if widget.winfo_class() == 'TButton' and widget.cget('text') == text)

    def test_attribute_button_save_and_backup(self):
        self.editor.variables['gold'].set('7654321')
        self.button('保存并备份').invoke()
        self.assertFalse(self.errors)
        self.assertEqual(7654321, SaveDocument.load(self.path).values(0)['gold'])
        self.assertEqual(sample_save(), next(self.path.parent.glob('*.bak')).read_bytes())

    def test_visible_max_level_button_stages_rewards_and_saves_with_backup(self):
        self.editor.variables['learning_points'].set('3')
        self.editor.variables['gold'].set('12345')
        self.button('一键满级（99级）').invoke()
        self.assertIn('99', self.editor.summary.get())
        self.assertEqual('47', self.editor.variables['learning_points'].get())
        self.assertTrue(self.editor.dirty)
        self.assertEqual(sample_save(), self.path.read_bytes())
        self.button('一键满级（99级）').invoke()
        self.assertEqual('47', self.editor.variables['learning_points'].get())
        self.button('保存并备份').invoke()
        restored = SaveDocument.load(self.path)
        self.assertEqual(99, restored.read_word(0, 0x38))
        self.assertEqual(10, restored.read_word(1, 0x38))
        self.assertEqual(12345, restored.values(0)['gold'])
        self.assertEqual(sample_save(), next(self.path.parent.glob('*.bak')).read_bytes())
        self.assertFalse(self.errors)

    def test_repair_button_handles_already_overflowed_save(self):
        document=SaveDocument.load(self.path)
        struct.pack_into('<HH',document.actors,0x60,32897,32908)
        original=document.to_bytes();self.path.write_bytes(original);self.editor.load(self.path)
        self.button('修复战斗溢出数值').invoke()
        self.button('保存并备份').invoke()
        self.assertFalse(self.errors)
        self.assertEqual(16000,SaveDocument.load(self.path).values(0)['attack_max'])
        self.assertEqual(original,next(self.path.parent.glob('*.bak')).read_bytes())

    def test_item_search_add_and_quantity_widgets(self):
        self.editor.search.set('窄剑'); self.assertEqual(('6004',), self.editor.catalog_tree.get_children())
        self.editor.catalog_tree.selection_set('6004'); self.editor.add_quantity.set('2')
        self.button('放入背包').invoke(); self.editor.bag_tree.selection_set('0'); self.editor.select_stack()
        self.assertEqual('2', self.editor.stack_quantity.get())
        self.editor.stack_quantity.set('3'); self.button('更新数量').invoke()
        self.button('保存并备份').invoke()
        self.assertFalse(self.errors)
        self.assertEqual((3, 6004), SaveDocument.load(self.path).inventory(0)[0])

    def test_switching_actors_preserves_each_edit(self):
        self.editor.variables['gold'].set('1234')
        self.editor.actor_box.current(1); self.editor.select_actor()
        self.editor.variables['gold'].set('5678'); self.button('保存并备份').invoke()
        document = SaveDocument.load(self.path)
        self.assertEqual([1234, 5678], [document.values(slot)['gold'] for slot in [0, 1]])
        self.assertFalse(self.errors)

    def test_cancel_save_as_and_invalid_fields_leave_original(self):
        self.editor.variables['gold'].set('8888')
        with patch('save_editor.app.filedialog.asksaveasfilename', return_value=''): self.editor.save(True)
        self.assertEqual(sample_save(), self.path.read_bytes()); self.assertTrue(self.editor.dirty)
        self.editor.variables['health'].set('9999'); self.button('保存并备份').invoke()
        self.assertTrue(self.errors); self.assertEqual(sample_save(), self.path.read_bytes())

    def test_fill_resources_and_current_equipment_panel(self):
        self.button('补满生命与能量').invoke(); self.button('保存并备份').invoke()
        values = SaveDocument.load(self.path).values(0)
        for current, maximum in [('health', 'max_health'), ('spirit', 'max_spirit'), ('skill', 'max_skill')]:
            self.assertEqual(values[current], values[maximum])
        self.assertEqual(10, len(self.editor.equipped_tree.get_children()))
        self.assertFalse(self.errors)


if __name__ == '__main__': unittest.main()
