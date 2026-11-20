"""Guard travel-book text removal, real font lettering and new-RGB paper transparency."""
import sys
from pathlib import Path
import unittest
import numpy as np
from PIL import Image,ImageDraw

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.book_restore import prepare_book_input,book_cutout,finish_book


class BookRestoreTests(unittest.TestCase):
    def test_footer_inpainting_does_not_import_transparent_black(self):
        source=Image.new('RGBA',(40,30))
        draw=ImageDraw.Draw(source);draw.rectangle((2,2,37,28),fill=(210,180,105,255))
        draw.rectangle((20,23,32,28),fill='white')
        clean,rgb=prepare_book_input(source,[['下一页',[19,22,34,30],'white']])
        pixels=np.asarray(clean)
        self.assertGreater(int(pixels[25,25,0]),180)
        self.assertGreater(int(pixels[25,25,1]),145)
        self.assertEqual(clean.getchannel('A').tobytes(),source.getchannel('A').tobytes())
        self.assertEqual(rgb.getpixel((0,0)),(127,127,127))

    def test_matte_tracks_new_paper_and_removes_disconnected_specks(self):
        rgb=Image.new('RGB',(160,120),(127,127,127));d=ImageDraw.Draw(rgb)
        d.rounded_rectangle((18,12,145,108),radius=9,fill=(220,185,100))
        d.rectangle((3,3,5,5),fill=(255,0,255))
        cut=book_cutout(rgb);a=np.asarray(cut.getchannel('A'))
        self.assertEqual(int(a[40,20]),255)
        self.assertEqual(int(a[40,10]),0)
        self.assertEqual(int(a[4,4]),0)
        self.assertTrue(np.all(np.asarray(cut)[a==0,:3]==0))

    def test_source_ink_holes_do_not_define_new_font(self):
        repo=Path(__file__).resolve().parents[2]
        rgb=Image.new('RGB',(320,180),(127,127,127));ImageDraw.Draw(rgb).rectangle((5,5,314,174),fill=(220,185,100))
        a=Image.new('RGBA',(80,45),(220,185,100,255));b=a.copy()
        ImageDraw.Draw(b).rectangle((10,5,60,18),fill=(0,0,0,255))
        labels=[['光明草原',[10,5,60,18],'dark']]
        args=(labels,repo/'assets/fonts/NotoSansCJKsc-Regular.otf')
        first=finish_book(rgb,a,a,*args);second=finish_book(rgb,b,a,*args)
        self.assertEqual(first.tobytes(),second.tobytes())

    def test_low_resolution_tracing_is_rejected(self):
        rgb=Image.new('RGB',(32,24),(127,127,127))
        with self.assertRaisesRegex(ValueError,'never a traced'):
            finish_book(rgb,rgb,rgb,[['光明草原',[0,0,10,10],'traced']],Path('unused'))

    def test_enclosed_neutral_holes_and_color_key_residue_are_removed(self):
        rgb=Image.new('RGB',(100,80),(127,127,127));d=ImageDraw.Draw(rgb)
        d.rectangle((5,5,94,74),fill=(220,185,100))
        d.rectangle((12,35,18,40),fill=(127,127,127))
        d.rectangle((48,5,50,7),fill=(255,0,255))
        a=np.asarray(book_cutout(rgb).getchannel('A'))
        self.assertEqual(int(a[37,15]),0)
        self.assertEqual(int(a[6,49]),0)
        self.assertEqual(int(a[55,50]),255)


if __name__=='__main__':unittest.main()
