"""Check that tree colour restoration does not replace alpha or learn background colours."""

from pathlib import Path
import sys
import unittest
import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/"tools"))
from mission_assets.tree_palette import match_tree_colors


def tree(leaf, branch, trunk, background):
    """Make distinguishable material regions with a semitransparent edge pixel."""
    image = Image.new("RGBA", (80, 96), (*background, 0))
    draw = ImageDraw.Draw(image)
    draw.rectangle((12, 4, 67, 42), fill=(*leaf, 255))
    draw.rectangle((36, 36, 43, 65), fill=(*branch, 255))
    draw.rectangle((34, 62, 45, 93), fill=(*trunk, 255))
    image.putpixel((11, 20), (*leaf, 96))
    return image


class TreePaletteTests(unittest.TestCase):
    """Protect the accepted geometry and material-specific colour correction contract."""

    def test_restores_green_and_grey_without_changing_transparency(self):
        reference = tree((65, 130, 22), (105, 65, 25), (115, 118, 108), (255, 255, 255))
        target = tree((100, 116, 35), (105, 80, 38), (120, 85, 40), (0, 0, 0))
        result, report = match_tree_colors(reference, target)
        self.assertEqual(result.size, target.size)
        np.testing.assert_array_equal(np.array(result.getchannel("A")), np.array(target.getchannel("A")))
        for point in [(20, 15), (39, 80)]:
            expected = np.array(reference.getpixel(point)[:3], dtype=float)
            before = np.linalg.norm(np.array(target.getpixel(point)[:3])-expected)
            after = np.linalg.norm(np.array(result.getpixel(point)[:3])-expected)
            self.assertLess(after, before*.4)
        self.assertTrue(report["alpha_bit_identical"])

    def test_invisible_white_or_magenta_never_changes_the_foreground_match(self):
        reference_white = tree((65, 130, 22), (105, 65, 25), (115, 118, 108), (255, 255, 255))
        reference_magenta = tree((65, 130, 22), (105, 65, 25), (115, 118, 108), (255, 0, 255))
        target = tree((100, 116, 35), (105, 80, 38), (120, 85, 40), (0, 0, 0))
        white_result, _ = match_tree_colors(reference_white, target)
        magenta_result, _ = match_tree_colors(reference_magenta, target)
        np.testing.assert_array_equal(np.array(white_result), np.array(magenta_result))


if __name__ == "__main__":
    unittest.main()
