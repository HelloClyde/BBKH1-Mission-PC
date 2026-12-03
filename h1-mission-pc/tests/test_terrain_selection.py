"""An atlas update must not be hidden by stale generated world/detail files."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from mission_assets.archive import pack_terrain_assets


class TerrainSelectionTests(unittest.TestCase):
    def test_atlas_selects_new_textures_without_deleting_old_editable_world(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            source = root / 'masters'; terrain = root / 'runtime/terrain'
            (source / 'world-ground').mkdir(parents=True)
            terrain.mkdir(parents=True)
            # A world manifest must not even be parsed when its replacement atlas is selected.
            original = source / 'world-ground/manifest.json'; original.write_text('historical master')
            for name in ('world-00741.h1wg', 'grass-detail.h1td', 'world-00999.h1wg'):
                (terrain / name).write_bytes(b'old')
            profile = {'resources': [{'id':741}], 'terrain': {'mode':'atlas','resource_ids':[741]}}
            report = pack_terrain_assets(source, root / 'runtime', profile)
            self.assertEqual(report['terrain_atlas']['resource_ids'], [741])
            self.assertEqual((terrain / 'atlas-ground.h1at').read_bytes(), b'H1AT\x01\x00\x00\x00\x01\x00\x00\x00\xe5\x02\x00\x00')
            self.assertFalse((terrain / 'world-00741.h1wg').exists())
            self.assertFalse((terrain / 'grass-detail.h1td').exists())
            self.assertEqual((terrain / 'world-00999.h1wg').read_bytes(), b'old')
            self.assertEqual(original.read_text(), 'historical master')

    def test_unknown_atlas_ids_fail_before_changing_the_runtime(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder); terrain=root/'terrain'; terrain.mkdir()
            old=terrain/'world-00741.h1wg'; old.write_bytes(b'keep')
            with self.assertRaises(ValueError):
                pack_terrain_assets(root,root,{'resources':[{'id':741}], 'terrain':{'mode':'atlas','resource_ids':[742]}})
            self.assertEqual(old.read_bytes(),b'keep')


if __name__=='__main__':unittest.main()
