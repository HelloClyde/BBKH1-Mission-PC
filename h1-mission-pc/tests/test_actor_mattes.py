"""Protect retained blood components and neutral-background exclusion."""
from pathlib import Path
import sys
import unittest
import numpy as np
from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.actor_mattes import retain_red_foreground


class ActorMatteTests(unittest.TestCase):
    def test_disconnected_red_and_optical_edge_survive_semantic_omission(self):
        rgb=np.full((20,24,3),127,dtype=np.uint8)
        rgb[5:12,6:14]=(170,20,20)
        rgb[4,6:14]=(148,74,74) # Half opacity against the neutral background.
        matte=Image.new('L',(24,20));matte.putpixel((19,15),200)
        restored,report=retain_red_foreground(Image.fromarray(rgb),matte)
        self.assertEqual(restored.getpixel((9,8)),255)
        self.assertLessEqual(abs(restored.getpixel((9,4))-128),2)
        self.assertEqual(restored.getpixel((19,15)),200)
        self.assertEqual(restored.getpixel((2,2)),0)
        self.assertGreater(report['added_core_pixels'],0)

    def test_neutral_texture_and_small_chroma_noise_do_not_create_matte(self):
        pixels=np.full((20,20,3),127,dtype=np.uint8)
        pixels[1:19,1:19]=(124,124,124)
        pixels[5:7,5:7]=(170,20,20)
        mask=Image.new('L',(20,20))
        restored,report=retain_red_foreground(Image.fromarray(pixels),mask)
        self.assertIsNone(restored.getbbox())
        self.assertEqual(report['added_core_pixels'],0)

    def test_already_complete_semantic_foreground_is_exact(self):
        rgb=Image.new('RGB',(12,12),(170,20,20));mask=Image.new('L',(12,12),255)
        restored,report=retain_red_foreground(rgb,mask)
        self.assertEqual(restored.tobytes(),mask.tobytes())
        self.assertEqual(report['added_pixels'],0)


if __name__=='__main__':unittest.main()
