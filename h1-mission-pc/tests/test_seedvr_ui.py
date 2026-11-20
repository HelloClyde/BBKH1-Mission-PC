"""Check original-art preparation before SeedVR without inferring or accepting model output."""
from pathlib import Path
import sys
import unittest
import numpy as np
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from restore_seedvr_ui import prepare_seedvr_ui


class SeedVRUiInputTests(unittest.TestCase):
    def test_complete_text_box_removed_without_black_transparent_bleed(self):
        pixels=np.zeros((32,48,4),np.uint8);pixels[3:29,3:45]=[190,145,45,255]
        pixels[12:20,12:30,:3]=[15,10,5]
        original=Image.fromarray(pixels);before=original.tobytes()
        clean,rgb=prepare_seedvr_ui(original,[['文字',[12,12,30,20],'dark']])
        a=np.asarray(clean);b=np.asarray(rgb)
        self.assertGreater(int(a[15,18,:3].min()),30)
        self.assertTrue(np.array_equal(a[:,:,3],pixels[:,:,3]))
        self.assertTrue(np.all(b[pixels[:,:,3]==0]==255))
        self.assertEqual(original.tobytes(),before)

    def test_unlettered_original_artwork_not_modified(self):
        original=Image.new('RGBA',(16,16),(125,85,30,255))
        clean,rgb=prepare_seedvr_ui(original,[])
        self.assertEqual(clean.tobytes(),original.tobytes())
        self.assertEqual(rgb.getpixel((8,8)),(125,85,30))

    def test_empty_artwork_rejected(self):
        with self.assertRaises(ValueError):prepare_seedvr_ui(Image.new('RGBA',(16,16)),[])

    def test_brass_plate_retained_when_surrounding_border_is_dark(self):
        pixels=np.zeros((32,64,4),np.uint8);pixels[:,:,3]=255
        pixels[10:22,10:52,:3]=[204,170,68]
        pixels[12:20,14:48,:3]=[20,15,8]
        clean,_=prepare_seedvr_ui(Image.fromarray(pixels),[['整理',[10,10,52,22],'dark']])
        region=np.asarray(clean)[12:20,14:48,:3]
        self.assertTrue(np.all(region[:,:,0]>180))
        self.assertTrue(np.all(region[:,:,1]>140))


if __name__=='__main__':unittest.main()
