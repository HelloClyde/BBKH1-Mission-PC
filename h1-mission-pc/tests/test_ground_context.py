"""Terrain checks cover real map parity, coverage planning and exported seam geometry."""
import struct
import sys
from pathlib import Path
import unittest

import numpy as np
from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.ground_context import map_cells, context_plan, context_image, extract_ground, fuse_ground_detail
from mission_assets.materials import isometric_water


class GroundContextTests(unittest.TestCase):
    def test_staggered_rows_match_production_draw_positions(self):
        data=bytearray(36+4*6*4)
        struct.pack_into('<H2xHH',data,2,741,4,6)
        for i in range(24):struct.pack_into('<H',data,36+4*i,i)
        image_id,cols,rows,cells=map_cells(data,24)
        self.assertEqual((image_id,cols,rows),(741,4,6))
        self.assertEqual([(c['slot'],c['x'],c['y']) for c in cells],
                         [(0,0,0),(2,64,0),(9,32,16),(11,96,16),(16,0,32),(18,64,32)])
        with self.assertRaises(ValueError):map_cells(data[:-1],24)
        with self.assertRaises(ValueError):map_cells(data,18)

    def test_boundary_frames_are_planned_with_context_margin(self):
        cells=[dict(slot=0,x=0,y=0),dict(slot=1,x=256,y=160)]
        resource=dict(tiles=['tiles/a.png','tiles/b.png'])
        plan=context_plan(cells,resource,{'a','b'},(400,240))
        self.assertEqual({key for item in plan for key in item['frames']},{'a','b'})
        for item in plan:
            for cell in item['frames'].values():
                self.assertGreaterEqual(cell['x']-item['x'],8)
                self.assertGreaterEqual(cell['y']-item['y'],8)

    def test_off_map_padding_is_opaque_existing_color(self):
        image=Image.new('RGBA',(400,240),(70,100,40,255))
        image.paste((0,0,0,0),(0,0,400,4))
        patch=context_image(image,dict(x=-32,y=-32,width=360,height=192))
        self.assertTrue(np.all(np.asarray(patch)==[70,100,40]))

    def test_export_uses_fixed_diamond_and_source_color_at_seams(self):
        original=isometric_water(Image.new('RGB',(2,2),(80,90,50)),(64,32))
        context=dict(x=0,y=0,width=360,height=192)
        restored=Image.new('RGB',(1920,1024),(190,140,100))
        actual=extract_ground(restored,original,dict(x=64,y=32),context,(341,169))
        pixels=np.asarray(actual)
        alpha=np.asarray(isometric_water(Image.new('RGB',(2,2)),actual.size).getchannel('A'))
        self.assertTrue(np.array_equal(pixels[:,:,3],alpha))
        self.assertTrue(np.all(pixels[alpha==0]==0))
        self.assertTrue(np.array_equal(pixels[84,170,:3],[190,140,100]))
        self.assertTrue(np.all(np.abs(pixels[84,1,:3].astype(int)-[80,90,50])<4))

    def test_fusion_does_not_transfer_large_new_structures(self):
        initializer=Image.new('RGB',(192,128),(130,120,95))
        invented=initializer.copy()
        from PIL import ImageDraw
        ImageDraw.Draw(invented).rectangle((70,35,110,90),fill=(20,20,20))
        actual,base=fuse_ground_detail(invented,initializer,initializer)
        difference=np.asarray(actual,dtype=np.int16)-np.asarray(base,dtype=np.int16)
        # A new dark object in the generator cannot replace the original soil structure.
        self.assertLess(float(np.abs(difference).mean()),.5)
        self.assertLess(int(np.abs(difference).max()),12)

    def test_fusion_transfers_existing_fine_detail_without_hue_shift(self):
        initializer=Image.new('RGB',(192,128),(130,120,95))
        rgb=np.asarray(initializer).copy()
        rgb[::2,::2]=[132,122,97];rgb[1::2,1::2]=[128,118,93]
        actual,base=fuse_ground_detail(Image.fromarray(rgb),initializer,initializer)
        difference=np.asarray(actual,dtype=np.int16)-np.asarray(base,dtype=np.int16)
        self.assertGreater(float(np.abs(difference).mean()),.1)
        self.assertLess(float(np.abs(difference.mean(axis=(0,1))).max()),1)


if __name__=='__main__':unittest.main()
