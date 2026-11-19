"""Pure preprocessing/cache tests. Real model execution is verified separately in job records."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from mission_assets.comfy import padded_rgb, restore_alpha
from upscale_comfy import plan_assets
from mission_assets.seedvr import SeedVRClient, neutral_rgb


class ComfyPreprocessingTests(unittest.TestCase):
    def test_seedvr_independent_tiles_and_neutral_alpha_context(self):
        original = Image.new("RGBA", (2, 2), (255, 0, 255, 0))
        original.putpixel((1, 1), (20, 40, 60, 255))
        context = neutral_rgb(original)
        self.assertEqual(context.getpixel((0, 0)), (127, 127, 127))
        self.assertEqual(context.getpixel((1, 1)), (20, 40, 60))
        client = SeedVRClient(seed=42)
        graph = client.workflow(dict(name="a.png", subfolder=""), (800, 794), "test", "test")
        self.assertEqual(graph["2"]["inputs"]["image"], "a.png")
        self.assertEqual(graph["10"]["inputs"]["seed"], 42)
        self.assertEqual(graph["3"]["inputs"]["height"], 794)
        self.assertEqual(graph["5"]["inputs"]["images"], ["4", 0])
        with self.assertRaisesRegex(ValueError, "one at a time"):
            client.upscale([context, context], (800, 794))
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); source = root / "source"; source.mkdir()
            original.save(source / "image.png")
            metadata = dict(width=2, height=2, tile_width=2, tile_height=2, tile_count=1)
            (source / "manifest.json").write_text(json.dumps({"entries": [
                dict(id=1, type=1, editable="image.png", image=metadata)]}))
            plan = plan_assets(source, root / "output", 960, 544, "a" * 64,
                               engine="seedvr2", vae_sha="b" * 64)
            self.assertEqual(plan["identity"]["seed"], 42)
            self.assertEqual(plan["identity"]["vae_sha256"], "b" * 64)
            job = next(iter(plan["jobs"]))
            self.assertEqual(plan["jobs"][job]["flat_rgb"], [20, 40, 60])
            with Image.open(root / "output/cache/input" / (job + ".png")) as encoded:
                self.assertEqual(encoded.tobytes(), context.tobytes())
            with self.assertRaisesRegex(ValueError, "different source/model"):
                plan_assets(source, root / "output", 960, 544, "a" * 64,
                            engine="seedvr2", seed=43, vae_sha="b" * 64)

    def test_transparent_color_padding_and_separate_alpha(self):
        original = Image.new("RGBA", (3, 3), (255, 0, 255, 0))
        original.putpixel((1, 1), (10, 20, 30, 200))
        before = original.tobytes()
        rgb = padded_rgb(original)
        self.assertEqual(set(rgb.getdata()), {(10, 20, 30)})
        enhanced = Image.new("RGB", (12, 12), (40, 50, 60))
        result = restore_alpha(enhanced, original, (12, 12))
        self.assertEqual(result.getchannel("A").tobytes(),
                         original.getchannel("A").resize((12, 12), Image.Resampling.LANCZOS).tobytes())
        values = np.array(result)
        self.assertTrue(np.all(values[values[:, :, 3] == 0, :3] == 0))
        self.assertEqual(original.tobytes(), before)

    def test_rgb_dedup_preserves_distinct_alpha_and_logical_order(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); source = root / "source"; source.mkdir()
            atlas = Image.new("RGBA", (6, 2))
            first = Image.new("RGBA", (2, 2))
            first.putdata([(10, 20, 30, 255), (30, 20, 10, 255), (10, 20, 30, 128), (30, 20, 10, 128)])
            second = first.copy(); second.putalpha(Image.new("L", (2, 2), 64))
            atlas.paste(first, (0, 0)); atlas.paste(second, (2, 0)); atlas.paste(first, (4, 0))
            atlas.save(source / "image.png")
            metadata = dict(width=6, height=2, tile_width=2, tile_height=2, tile_count=3)
            (source / "manifest.json").write_text(json.dumps({"entries": [dict(id=1, type=1, editable="image.png", image=metadata)]}))
            plan = plan_assets(source, root / "output", 960, 544, "a" * 64)
            self.assertEqual(len(plan["jobs"]), 1)
            self.assertEqual(len(plan["frames"]), 2)
            tiles = plan["resources"][0]["tiles"]
            self.assertEqual(tiles[0], tiles[2]); self.assertNotEqual(tiles[0], tiles[1])
            self.assertEqual(plan["resources"][0]["columns"], 3)
            self.assertEqual(plan["resources"][0]["width"], 4)
            with self.assertRaisesRegex(ValueError, "different source/model"):
                plan_assets(source, root / "output", 1280, 720, "a" * 64)


if __name__ == "__main__":
    unittest.main()
