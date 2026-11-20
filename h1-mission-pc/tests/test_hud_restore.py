"""Keep source HUD lettering and black fill while restoring tiny exterior corners from new RGB."""
import sys,unittest
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.hud_restore import direct_ui_input,padded_ui_cutout


class HudOriginalTests(unittest.TestCase):
    def test_input_keeps_every_opaque_source_pixel_including_inscription(self):
        original=Image.new('RGBA',(20,30),(130,95,24,255));ImageDraw.Draw(original).rectangle((5,24,14,27),fill=(28,22,8,255))
        before=original.tobytes();model=direct_ui_input(original,4)
        self.assertEqual(model.crop((4,4,24,34)).tobytes(),original.convert('RGB').tobytes())
        self.assertEqual(original.tobytes(),before);self.assertEqual(model.getpixel((0,0)),(255,255,255))

    def test_black_fill_and_enclosed_white_separators_remain_opaque(self):
        model=Image.new('RGB',(50,60),'white');draw=ImageDraw.Draw(model)
        draw.rectangle((6,6,43,53),fill=(180,125,28));draw.rectangle((9,9,40,45),fill='black')
        draw.rectangle((15,20,17,22),fill='white')
        result=padded_ui_cutout(model)
        self.assertEqual(result.getpixel((0,0))[3],0)
        self.assertEqual(result.getpixel((25,30)),(0,0,0,255))
        self.assertEqual(result.getpixel((16,21)),(255,255,255,255))

    def test_single_pixel_corner_is_found_without_eroded_old_mask_seeds(self):
        original=Image.new('RGBA',(12,14),(160,110,25,255));original.putpixel((0,0),(0,0,0,0))
        padded=direct_ui_input(original,4);result=padded_ui_cutout(padded).crop((4,4,16,18))
        self.assertEqual(result.getpixel((0,0))[3],0)
        self.assertEqual(result.getpixel((6,7)),(160,110,25,255))


if __name__=='__main__':unittest.main()
