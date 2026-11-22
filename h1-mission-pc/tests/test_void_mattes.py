"""Protect genuine gray details while opening a newly inferred background component."""
import sys,unittest
from pathlib import Path
import numpy as np
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.void_mattes import recover_background_void


class VoidMatteTests(unittest.TestCase):
    def test_seeded_opening_keeps_separate_gray_paint_and_outside_pixels(self):
        pixels=np.full((70,80,3),(170,138,90),dtype=np.uint8)
        pixels[20:50,30:50]=127;pixels[25:35,60:65]=127
        rgb=Image.fromarray(pixels);rgba=rgb.convert('RGBA')
        fixed,report=recover_background_void(rgb,rgba,[40,35],[20,10,70,60])
        self.assertEqual(fixed.getpixel((40,35))[3],0)
        self.assertEqual(fixed.getpixel((62,30)),rgba.getpixel((62,30)))
        self.assertEqual(fixed.getpixel((5,5)),rgba.getpixel((5,5)))
        self.assertFalse(report['original_mask_used'])
        self.assertTrue(report['outside_region_byte_exact'])

    def test_new_rgb_half_opacity_edge_is_solved_instead_of_hard_cut(self):
        pixels=np.full((50,60,3),(191,63,31),dtype=np.uint8)
        pixels[15:35,25:40]=127;pixels[15:35,24]=(159,95,79)
        rgb=Image.fromarray(pixels);rgba=rgb.convert('RGBA')
        fixed,_=recover_background_void(rgb,rgba,[30,25],[18,10,46,40])
        self.assertLessEqual(abs(fixed.getpixel((24,25))[3]-128),2)
        self.assertEqual(fixed.getpixel((30,25))[3],0)
        self.assertEqual(fixed.getpixel((20,25)),rgba.getpixel((20,25)))

    def test_non_background_seed_is_rejected_without_mutating_input(self):
        rgb=Image.new('RGB',(30,30),(191,63,31));rgba=rgb.convert('RGBA');before=rgba.tobytes()
        with self.assertRaises(ValueError):recover_background_void(rgb,rgba,[15,15],[5,5,25,25])
        self.assertEqual(rgba.tobytes(),before)


if __name__=='__main__':unittest.main()
