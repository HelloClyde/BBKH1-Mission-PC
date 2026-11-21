"""Protect retained blood components and neutral-background exclusion."""
from pathlib import Path
import sys
import unittest
import numpy as np
from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.actor_mattes import retain_chromatic_foreground,retain_white_background_foreground,retain_contrast_background_foreground


class ActorMatteTests(unittest.TestCase):
    def test_neutral_weapon_recovery_keeps_previously_recovered_green_component(self):
        pixels=np.full((40,50,3),127,dtype=np.uint8)
        pixels[5:15,5:16]=(180,180,180) # Gray axe omitted by semantic matting.
        pixels[4,5:16]=(154,154,154) # Its half-opacity optical edge.
        pixels[20:31,5:16]=(245,245,245) # Disconnected white motion slash.
        pixels[22:34,30:43]=(95,140,100) # Chroma recovery sees this; contrast40 does not.
        rgb=Image.fromarray(pixels);raw=Image.new('L',(50,40))
        baseline,_=retain_chromatic_foreground(rgb,raw)
        self.assertEqual(baseline.getpixel((35,27)),255)
        restored,report=retain_contrast_background_foreground(rgb,baseline,[127,127,127],40)
        self.assertEqual(restored.getpixel((10,10)),255)
        self.assertLessEqual(abs(restored.getpixel((10,4))-130),3)
        self.assertEqual(restored.getpixel((10,25)),255)
        self.assertEqual(restored.getpixel((35,27)),255)
        self.assertTrue(np.all(np.asarray(restored)>=np.asarray(baseline)))
        self.assertEqual(restored.getpixel((48,2)),0)
        self.assertFalse(report['original_mask_used'])

    def test_navy_background_recovers_dark_boot_with_half_opacity_edge(self):
        background=np.array((16,24,64))
        foreground=np.array((72,58,35))
        pixels=np.tile(background.astype(np.uint8),(24,30,1))
        pixels[7:17,9:20]=foreground
        pixels[6,9:20]=np.rint((background+foreground)/2).astype(np.uint8)
        mask=Image.new('L',(30,24));mask.putpixel((25,20),240)
        restored,report=retain_contrast_background_foreground(Image.fromarray(pixels),mask,background,40)
        self.assertEqual(restored.getpixel((13,11)),255)
        self.assertLessEqual(abs(restored.getpixel((13,6))-128),3)
        self.assertEqual(restored.getpixel((25,20)),240)
        self.assertEqual(restored.getpixel((2,2)),0)
        self.assertFalse(report['original_mask_used'])

    def test_navy_noise_and_complete_soft_matte_are_preserved(self):
        background=(16,24,64)
        pixels=np.tile(np.array((22,30,70),dtype=np.uint8),(24,30,1))
        pixels[5:7,5:7]=(70,55,30)
        mask=Image.new('L',(30,24))
        restored,_=retain_contrast_background_foreground(Image.fromarray(pixels),mask,background,40)
        self.assertEqual(restored.tobytes(),mask.tobytes())
        rgb=Image.new('RGB',(20,20),(70,55,30));mask=Image.new('L',(20,20),240)
        restored,_=retain_contrast_background_foreground(rgb,mask,background,40)
        self.assertEqual(restored.tobytes(),mask.tobytes())

    def test_white_background_recovers_dark_foot_and_preserves_optical_edge(self):
        pixels=np.full((24,30,3),255,dtype=np.uint8)
        pixels[7:17,9:20]=(35,30,25)
        pixels[6,9:20]=(145,142,140)
        mask=Image.new('L',(30,24));mask.putpixel((25,20),240)
        restored,report=retain_white_background_foreground(Image.fromarray(pixels),mask)
        self.assertEqual(restored.getpixel((13,11)),255)
        self.assertLessEqual(abs(restored.getpixel((13,6))-128),2)
        self.assertEqual(restored.getpixel((25,20)),240)
        self.assertEqual(restored.getpixel((2,2)),0)
        self.assertGreater(report['added_core_pixels'],0)

    def test_white_background_noise_and_complete_soft_matte_are_unchanged(self):
        pixels=np.full((24,30,3),245,dtype=np.uint8)
        pixels[5:7,5:7]=(20,20,20)
        mask=Image.new('L',(30,24))
        restored,_=retain_white_background_foreground(Image.fromarray(pixels),mask)
        self.assertEqual(restored.tobytes(),mask.tobytes())
        rgb=Image.new('RGB',(20,20),(40,30,20));mask=Image.new('L',(20,20),240)
        restored,_=retain_white_background_foreground(rgb,mask)
        self.assertEqual(restored.tobytes(),mask.tobytes())

    def test_disconnected_red_and_optical_edge_survive_semantic_omission(self):
        rgb=np.full((20,24,3),127,dtype=np.uint8)
        rgb[5:12,6:14]=(170,20,20)
        rgb[4,6:14]=(148,74,74) # Half opacity against the neutral background.
        matte=Image.new('L',(24,20));matte.putpixel((19,15),200)
        restored,report=retain_chromatic_foreground(Image.fromarray(rgb),matte)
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
        restored,report=retain_chromatic_foreground(Image.fromarray(pixels),mask)
        self.assertIsNone(restored.getbbox())
        self.assertEqual(report['added_core_pixels'],0)

    def test_already_complete_semantic_foreground_is_exact(self):
        rgb=Image.new('RGB',(12,12),(170,20,20));mask=Image.new('L',(12,12),255)
        restored,report=retain_chromatic_foreground(rgb,mask)
        self.assertEqual(restored.tobytes(),mask.tobytes())
        self.assertEqual(report['added_pixels'],0)

    def test_complete_soft_semantic_foreground_is_not_made_opaque(self):
        rgb=Image.new('RGB',(12,12),(20,40,170));mask=Image.new('L',(12,12),240)
        restored,report=retain_chromatic_foreground(rgb,mask)
        self.assertEqual(restored.tobytes(),mask.tobytes())
        self.assertEqual(report['added_pixels'],0)

    def test_purple_green_and_blue_foregrounds_are_not_discarded(self):
        for color in ((90,20,180),(20,140,45),(20,40,170)):
            with self.subTest(color=color):
                pixels=np.full((20,24,3),127,dtype=np.uint8)
                pixels[5:12,6:14]=color
                pixels[4,6:14]=np.rint((np.array(color)+127)/2).astype(np.uint8)
                mask=Image.new('L',(24,20))
                restored,_=retain_chromatic_foreground(Image.fromarray(pixels),mask)
                self.assertEqual(restored.getpixel((9,8)),255)
                self.assertLessEqual(abs(restored.getpixel((9,4))-128),2)
                self.assertEqual(restored.getpixel((2,2)),0)


if __name__=='__main__':unittest.main()
