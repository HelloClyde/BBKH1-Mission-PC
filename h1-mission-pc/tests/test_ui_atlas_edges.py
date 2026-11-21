"""Guard contaminated borders while retaining glyphs, interiors and alpha."""
import sys
import unittest
from pathlib import Path
import numpy as np
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from repair_ui_atlas_edges import extend_past_gutter,match_exterior_background,physical_region,original_gutter_edges


class AtlasEdges(unittest.TestCase):
    def test_guard_extension_does_not_touch_interior_white_letter(self):
        image=np.full((24,36,4),[30,15,0,255],dtype=np.uint8)
        image[0,:,:3]=255;image[:,0,:3]=255
        image[10:14,12:16,:3]=255
        output,edges=extend_past_gutter(image,[5,5])
        self.assertEqual({edge['edge'] for edge in edges},{'top','left'})
        np.testing.assert_array_equal(output[10:14,12:16],image[10:14,12:16])
        self.assertFalse((output[0,:,:3]==255).any())
        np.testing.assert_array_equal(output[:,:,3],image[:,:,3])

    def test_background_match_is_exterior_connected_only(self):
        image=np.full((30,40,4),[45,22,0,255],dtype=np.uint8)
        image[5:25,5:35,:3]=[180,130,20]
        image[8:22,8:32,:3]=[45,22,0]
        background=np.full_like(image,[32,16,0,255])
        output,count=match_exterior_background(image,background)
        self.assertGreater(count,0)
        np.testing.assert_array_equal(output[10,10],image[10,10])
        np.testing.assert_array_equal(output[0,0],background[0,0])
        np.testing.assert_array_equal(output[:,:,3],image[:,:,3])

    def test_pixel_center_bounds_exclude_neighbouring_gutter(self):
        self.assertEqual(physical_region([0,88,111,43],[111,175],[592,926]),(0,466,592,693))

    def test_original_separator_also_protects_against_grey_generated_halo(self):
        original=np.full((10,12,4),[30,15,0,255],dtype=np.uint8);original[1,:,:3]=255
        edges=original_gutter_edges(original,[0,2,12,6])
        self.assertEqual(edges,['top'])
        crop=np.full((30,60,4),[30,15,0,255],dtype=np.uint8);crop[0,:,:3]=100
        output,record=extend_past_gutter(crop,[5,5],edges)
        np.testing.assert_array_equal(output[0],output[2])
        self.assertEqual(record,[dict(edge='top',physical_pixels=2)])


if __name__=='__main__':unittest.main()
