"""Check new UI matte inference and fixed text layout preservation."""
import json
from pathlib import Path
import sys
import unittest

import numpy as np
from PIL import Image,ImageDraw

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.ui_restore import ui_matte,label_regions,ending_lettering,draw_labels,erase_label_residue,vector_slot_frame,traced_lettering


class UiRestoreTests(unittest.TestCase):
    def test_handwriting_keeps_single_pixel_strokes_and_dots(self):
        original=Image.new('RGB',(16,12),(220,190,100))
        draw=ImageDraw.Draw(original);draw.line((3,2,3,9),fill=(20,15,8));draw.point((10,5),fill=(20,15,8))
        result=traced_lettering(original,(0,0,16,12),(160,120))
        alpha=np.asarray(result.getchannel('A'))
        self.assertGreater(int(alpha[55,35]),240)
        self.assertGreater(int(alpha[55,105]),240)
        self.assertEqual(int(alpha[55,75]),0)

    def test_new_matte_follows_new_rgb_and_keeps_white_icon(self):
        original=Image.new('RGBA',(80,80))
        d=ImageDraw.Draw(original);d.rectangle((10,10,69,69),fill=(150,100,20,255))
        d.rectangle((30,30,49,49),fill=(0,0,0,0))
        # The new artwork has moved its left boundary and expanded an inner opening.
        rgb=Image.new('RGB',(160,160),'white');d=ImageDraw.Draw(rgb)
        d.rectangle((28,20,139,139),fill=(150,100,20))
        d.rectangle((58,58,101,101),fill='white')
        d.rectangle((112,30,128,46),fill='white')
        result=ui_matte(rgb,original,(160,160));a=np.asarray(result.getchannel('A'))
        self.assertEqual(int(a[40,24]),0)
        self.assertEqual(int(a[40,32]),255)
        self.assertEqual(int(a[59,59]),0)
        self.assertEqual(int(a[38,120]),255)
        self.assertTrue(np.all(np.asarray(result)[a==0]==0))

    def test_all_fixed_label_boxes_fit_original_resources(self):
        repo=Path(__file__).resolve().parents[2]
        definitions=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))
        for rid in definitions:
            with Image.open(repo/f'assets/mission/images/{int(rid):05d}.png') as source:
                for text,box,*style in label_regions(definitions,int(rid)):
                    self.assertTrue(text)
                    self.assertTrue(0<=box[0]<box[2]<=source.width,(rid,box))
                    self.assertTrue(0<=box[1]<box[3]<=source.height,(rid,box))

    def test_ending_has_all_fourteen_original_lines(self):
        repo=Path(__file__).resolve().parents[2]
        source=np.array(Image.open(repo/'assets/mission/images/00057.png').convert('RGBA'))
        source[np.all(source[:,:,:3]==[255,0,255],axis=2)]=0
        lines=json.loads((repo/'workflows/mission-ui-ending-lines.json').read_text(encoding='utf-8'))
        result=ending_lettering(Image.fromarray(source),(608,774),repo/'assets/fonts/NotoSansCJKsc-Regular.otf',lines)
        self.assertEqual(result.size,(608,774));self.assertEqual(len(lines),14)
        occupied=np.asarray(result.getchannel('A')).max(axis=1)>16
        starts=np.count_nonzero(occupied & ~np.r_[False,occupied[:-1]])
        self.assertEqual(starts,14)

    def test_dynamic_number_template_is_left_for_the_C_digit_renderer(self):
        original=Image.new('RGBA',(40,24),'black');base=Image.new('RGBA',(200,120),'black')
        labels=[['00',[10,5,26,19],'white','dynamic']]
        result=draw_labels(base,original,labels,Path('not-used-for-dynamic-numbers.otf'))
        self.assertEqual(result.tobytes(),base.tobytes())

    def test_old_text_ink_beyond_nominal_box_is_removed(self):
        original=Image.new('RGBA',(40,24),(70,45,20,255))
        ImageDraw.Draw(original).rectangle((14,6,16,14),fill=(230,190,15,255))
        restored=original.convert('RGB').resize((200,120),Image.Resampling.NEAREST)
        result=erase_label_residue(restored,original,[['数',[2,5,14,17]]])
        pixels=np.asarray(result)
        self.assertLess(int(pixels[50,77,0]),100)

    def test_analytic_slot_keeps_original_frame_and_empty_center(self):
        repo=Path(__file__).resolve().parents[2]
        source=np.array(Image.open(repo/'assets/mission/images/00061.png').convert('RGBA'))
        source[np.all(source[:,:,:3]==[255,0,255],axis=2)]=0
        original=Image.fromarray(source);result=vector_slot_frame(original,(160,159))
        actual=np.asarray(result.getchannel('A'))>16
        expected=np.asarray(original.getchannel('A').resize(result.size,Image.Resampling.NEAREST))>16
        self.assertGreater(float((actual&expected).sum()/(actual|expected).sum()),.9)
        self.assertEqual(int(np.asarray(result)[79,80,3]),0)
        self.assertTrue(np.all(np.asarray(result)[~actual & (np.asarray(result.getchannel('A'))==0)]==0))


if __name__=='__main__':unittest.main()
