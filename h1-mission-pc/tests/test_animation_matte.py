"""Check soft-edge recovery without removing thin parts or changing opaque interiors."""
from pathlib import Path
import sys
import unittest
import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from mission_assets.animation_matte import refine_boundary


class AnimationMatteTest(unittest.TestCase):
    def test_background_recomposition_and_coverage(self):
        background = np.array([16, 24, 64], dtype=np.float32)
        foreground = np.array([180, 210, 80], dtype=np.float32)
        pixels = np.zeros((32, 32, 4), dtype=np.uint8)
        pixels[4:28, 4:28, :3] = foreground
        pixels[4:28, 4:28, 3] = 255
        pixels[4, 4:28, :3] = np.rint(foreground*.5+background*.5)
        result = np.asarray(refine_boundary(Image.fromarray(pixels), background))
        self.assertLess(int(result[4, 16, 3]), 200)
        np.testing.assert_array_equal(result[10:22, 10:22], pixels[10:22, 10:22])
        old_alpha = pixels[..., 3:4] / 255
        new_alpha = result[..., 3:4] / 255
        before = pixels[..., :3]*old_alpha+background*(1-old_alpha)
        after = result[..., :3]*new_alpha+background*(1-new_alpha)
        self.assertLessEqual(float(np.max(np.abs(before-after))), 1.1)

    def test_thin_feature_without_core_is_retained(self):
        pixels = np.zeros((24, 24, 4), dtype=np.uint8)
        pixels[3:21, 10:12] = [180, 220, 100, 255]
        result = np.asarray(refine_boundary(Image.fromarray(pixels), [16, 24, 64]))
        np.testing.assert_array_equal(result, pixels)

    def test_blank_canvas_geometry_is_retained(self):
        image = Image.new('RGBA', (73, 51))
        result = refine_boundary(image, [16, 24, 64])
        self.assertEqual(result.size, image.size)
        self.assertIsNone(result.getchannel('A').getbbox())


if __name__ == '__main__': unittest.main()
