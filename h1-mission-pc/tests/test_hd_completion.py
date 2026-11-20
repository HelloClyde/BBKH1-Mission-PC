"""Protect complete all-direction actor installation and original runtime slot ordering."""

import json
from pathlib import Path
import sys
import tempfile
import unittest

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from prepare_hd_completion import actors
from mission_assets.faithful_surfaces import menu_cutout, retain_white_trails


class CompletionTests(unittest.TestCase):
    """Keep original artwork and prevent partial direction sets reaching profiles."""

    def test_ui_padding_removed_without_erasing_enclosed_gray_metal(self):
        rgb = Image.new('RGB', (100, 100), (127, 127, 127))
        draw = ImageDraw.Draw(rgb)
        draw.rectangle((10, 10, 90, 90), fill=(55, 35, 20))
        draw.rectangle((20, 20, 80, 80), fill=(127, 127, 127))
        draw.line((10, 10, 90, 10), fill=(240, 180, 50), width=1)
        result = menu_cutout(rgb)
        self.assertEqual(result.getpixel((0, 0))[3], 0)
        self.assertEqual(result.getpixel((50, 50)), (127, 127, 127, 255))
        self.assertEqual(result.getpixel((50, 10)), (240, 180, 50, 255))

    def test_white_trail_retained_without_edge_padding_or_old_mask(self):
        rgb = Image.new('RGB', (100,100), (127,127,127))
        draw = ImageDraw.Draw(rgb)
        draw.rectangle((20,20,30,30), fill=(255,255,255))
        draw.rectangle((40,40,50,50), fill=(191,191,191))
        draw.line((99,0,99,99), fill='white', width=2)
        result = retain_white_trails(rgb, Image.new('L', rgb.size))
        self.assertEqual(result.getpixel((25,25)), (255,255,255,255))
        self.assertTrue(125 <= result.getpixel((45,45))[3] <= 129)
        self.assertEqual(result.getpixel((99,50))[3], 0)
        self.assertEqual(result.getpixel((10,10))[3], 0)

    def test_incomplete_actor_keeps_original_profile_then_preserves_slot_order(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            output, temporal = root / 'out', root / 'temporal'
            output.mkdir(); temporal.mkdir()
            layout = dict(image_id=3001, rows=2, columns=2, frame_width=8, frame_height=8)
            profile = dict(render=[480, 272], resources=[], counts={}, provenance={})
            original = json.dumps(profile)
            (output / 'profile.json').write_text(original, encoding='utf-8')
            (temporal / 'actors.json').write_text(json.dumps(dict(layouts=[layout])), encoding='utf-8')
            for direction in range(2):
                directory = temporal / '03001' / f'direction-{direction}'
                directory.mkdir(parents=True)
                identity = dict(layout=layout, render=[480, 272])
                (directory / 'identity.json').write_text(json.dumps(identity), encoding='utf-8')
                paths = []
                for pose in range(2):
                    path = f'{pose}.png'
                    Image.new('RGBA', (8, 8), (direction * 80, pose * 80, 90, 255)).save(directory / path)
                    paths.append(path)
                result = dict(original_frames=2, rgba=paths, source_mask_reapplied=False,
                              seed_prompt_id='unit-fixture', mask_prompt_id='unit-fixture')
                for name in ['seed-video-job.json', 'birefnet-job.json']:
                    (directory / name).write_text('{}', encoding='utf-8')
                if direction == 0:
                    (directory / 'result.json').write_text(json.dumps(result), encoding='utf-8')
            with self.assertRaises(FileNotFoundError):
                actors(output, temporal, [3001])
            self.assertEqual((output / 'profile.json').read_text(encoding='utf-8'), original)
            (directory / 'result.json').write_text(json.dumps(result), encoding='utf-8')
            actors(output, temporal, [3001])
            resource = json.loads((output / 'profile.json').read_text(encoding='utf-8'))['resources'][0]
            self.assertEqual((resource['columns'], resource['rows']), (2, 2))
            colors = [Image.open(output / path).getpixel((0, 0)) for path in resource['tiles']]
            self.assertEqual(colors, [(0, 0, 90, 255), (0, 80, 90, 255),
                                      (80, 0, 90, 255), (80, 80, 90, 255)])


if __name__ == '__main__':
    unittest.main()
