"""World adjacency, shared output pixels, original-water exclusion and offline packing."""
import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np
from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from restore_world_ground import blend_core,land_mask,map_fingerprint
from mission_assets.ground_world import prepare_continuous_rgb
from mission_assets.ground_world_pack import HEADER,pack_world_ground


class WorldGroundTests(unittest.TestCase):
    def test_overlapping_crops_share_one_world_prediction(self):
        with tempfile.TemporaryDirectory() as folder:
            patches=[]
            for index,x in enumerate([0,8]):
                path=Path(folder)/f'{index}.png'
                Image.new('RGB',(24,24),(40+index*50,90,30)).save(path)
                patches.append(dict(x=x,y=0,context_width=12,context_height=12,rgb=str(path)))
            full,weights=blend_core(patches,0,0,16,8,2,2)
            part,part_weights=blend_core(patches,6,1,6,4,2,2)
            np.testing.assert_array_equal(part,full[2:10,12:24])
            np.testing.assert_array_equal(part_weights,weights[2:10,12:24])
            self.assertTrue((weights>0).all())

    def test_original_water_and_empty_cells_are_excluded(self):
        cells=np.ones((12,4),np.uint32);cells[0,0]=12
        mask=land_mask(cells,4,12,0,0,128,64,1,{0,12})
        self.assertFalse(mask[16,32]);self.assertTrue(mask[48,96])
        cells[:]=0
        self.assertFalse(land_mask(cells,4,12,0,0,128,64,2,{0,12}).any())

    def test_map_hash_excludes_flags_and_includes_original_tile_change(self):
        import struct
        raw=bytearray(36+16);struct.pack_into('<4I',raw,36,1,2,3,4)
        original=map_fingerprint(raw,2,2)
        struct.pack_into('<I',raw,36,0x80000001)
        self.assertEqual(original,map_fingerprint(raw,2,2))
        struct.pack_into('<I',raw,40,8)
        self.assertNotEqual(original,map_fingerprint(raw,2,2))

    def test_preparation_preserves_flat_palette_and_source_grain(self):
        flat=Image.new('RGB',(128,64),(100,140,80))
        np.testing.assert_array_equal(np.asarray(prepare_continuous_rgb(flat)),np.asarray(flat))
        rng=np.random.default_rng(8)
        noise=rng.integers(-12,13,(64,128,1))
        rgb=np.clip(np.asarray(flat).astype(np.int16)+noise,0,255).astype(np.uint8)
        result=np.asarray(prepare_continuous_rgb(Image.fromarray(rgb)))
        self.assertGreater(result[:,:,1].std(),rgb[:,:,1].std()*.6)

    def test_offline_pack_reconstructs_bgra_and_rejects_gaps_or_changed_masters(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);source=root/'source';source.mkdir();chunks=[]
            for x in [0,32]:
                path=source/f'{x}.png';Image.new('RGBA',(64,80),(10+x,30,70,255 if x==0 else 0)).save(path)
                chunks.append(dict(x=x,y=0,width=32,height=40,png=path.name,sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
            meta=dict(format='h1-seedvr-world-ground',version=1,complete=True,
                resource_id=741,map_hash=123,columns=1,rows=1,density=2,
                logical_size=[64,40],core_size=[32,40],chunks=chunks)
            manifest=source/'manifest.json';manifest.write_text(json.dumps(meta))
            result=pack_world_ground(source,root/'out');data=(root/'out'/result['file']).read_bytes()
            header=HEADER.unpack_from(data);self.assertEqual(header[:7],(b'H1WG',1,741,123,1,1,2))
            self.assertEqual(data[HEADER.size:HEADER.size+4],bytes([70,30,10,255]))
            self.assertEqual(data[HEADER.size+256:HEADER.size+260],bytes([70,30,42,0]))
            snapshot=data
            meta['chunks']=chunks[:1];manifest.write_text(json.dumps(meta))
            with self.assertRaises(ValueError):pack_world_ground(source,root/'out')
            meta['chunks']=chunks;chunks[0]['sha256']='0'*64;manifest.write_text(json.dumps(meta))
            with self.assertRaises(ValueError):pack_world_ground(source,root/'out')
            self.assertEqual((root/'out'/result['file']).read_bytes(),snapshot)


if __name__=='__main__':unittest.main()
