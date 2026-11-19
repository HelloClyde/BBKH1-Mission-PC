"""Protect video ordering, held low-FPS context, runtime pose grids and newly inferred alpha."""

import io
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from mission_assets.actor_sequences import actor_layouts, direction_frames
from mission_assets.comfy_batch import IndependentBatchClient, independent_workflow
from mission_assets.temporal import held_context, inferred_cutout, place_cutout, shared_placement


class Reply:
    """Minimal recorded HTTP response for exercising actual APNG serialization."""

    def __init__(self, value=None, content=None):
        self.value, self.content = value, content

    def raise_for_status(self):
        pass

    def json(self):
        return self.value


class FrameEcho:
    """Return each uploaded APNG frame individually, exposing deduplication or ordering bugs."""

    def __init__(self, client):
        self.client = client

    def post(self, *args, **kwargs):
        graph = kwargs["json"]["prompt"]
        reference = graph["2"]["inputs"]["image"]
        with Image.open(self.client.input_directory / reference) as image:
            self.frames = []
            for i in range(image.n_frames):
                image.seek(i)
                buffer = io.BytesIO()
                image.convert("RGB").save(buffer, format="PNG")
                self.frames.append(buffer.getvalue())
        return Reply({"prompt_id": "echo"})

    def get(self, url, params, **kwargs):
        return Reply(content=self.frames[params["frame"]])


class EchoClient(IndependentBatchClient):
    """Exercise client file handling and history validation without substituting GPU results."""

    def __init__(self, directory):
        super().__init__(directory)
        self.session = FrameEcho(self)

    def get(self, path):
        if path == "/queue":
            return {}
        return {
            "echo": {
                "status": {"completed": True},
                "outputs": {
                    "5": {"images": [{"frame": i} for i in range(len(self.session.frames))]}
                },
            }
        }


class TemporalAssetTests(unittest.TestCase):
    def test_video_keeps_time_axis_before_vae(self):
        graph = independent_workflow("seedvr_video", "sequence.png", (320, 480), "test")
        self.assertNotIn("RebatchImages", [node["class_type"] for node in graph.values()])
        self.assertEqual(graph["3"]["inputs"]["image"], ["2", 0])
        self.assertEqual(graph["8"]["inputs"]["pixels"], ["7", 0])

    def test_identical_holds_survive_real_apng_roundtrip(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            client = EchoClient(root)
            colors = [(40, 20, 10)] * 4 + [(10, 80, 90)] * 4 + [(40, 20, 10)]
            inputs = [Image.new("RGB", (16, 16), color) for color in colors]
            pngs, record = client.run("seedvr_video", inputs, (16, 16), root / "job.json")
            self.assertEqual([Image.open(io.BytesIO(p)).getpixel((0, 0)) for p in pngs], colors)
            self.assertEqual(record["identity"]["frames"], 9)
            self.assertEqual(record["identity"]["output_order"], list(range(9)))

    def test_held_context_keeps_pose_order_and_valid_temporal_length(self):
        sequence, chosen = held_context(list(range(21)), hold=4)
        self.assertEqual(len(sequence) % 4, 1)
        self.assertEqual([sequence[chosen[i]] for i in range(21)], list(range(21)))
        self.assertTrue(all(sequence[chosen[i] - 1 : chosen[i] + 2] == [i] * 3 for i in range(21)))
        loop, selected = held_context([0, 1, 2, 1], hold=4, loop=True)
        self.assertEqual(loop[:4], [1] * 4)
        self.assertEqual(loop[-1], 0)
        self.assertEqual([loop[selected[i]] for i in range(3)], [0, 1, 2])

    def test_new_matte_has_no_original_mask_input(self):
        graph = independent_workflow("birefnet", "rgb.png", (320, 480), "test")
        self.assertEqual(graph["3"]["inputs"]["image"], ["20", 0])
        self.assertEqual(graph["4"]["inputs"]["mask"], ["3", 0])
        self.assertEqual(graph["6"]["inputs"]["alpha"], ["4", 0])
        self.assertNotIn(["2", 1], [v for node in graph.values() for v in node["inputs"].values()])

    def test_shared_geometry_retains_anchor_and_new_contour(self):
        first, second = Image.new("RGBA", (40, 40)), Image.new("RGBA", (40, 40))
        ImageDraw.Draw(first).rectangle((12, 12, 20, 25), fill="white")
        ImageDraw.Draw(second).rectangle((10, 10, 24, 27), fill="white")
        logical, physical = shared_placement([first, second], (80, 120))
        self.assertEqual(physical[:2], (logical[0] * 2, logical[1] * 3))
        new = Image.new("RGBA", (physical[2] - physical[0], physical[3] - physical[1]))
        new.putpixel((0, 0), (12, 34, 56, 128))
        tile = place_cutout(new, (80, 120), physical)
        self.assertEqual(tile.getpixel(physical[:2]), (12, 34, 56, 128))

    def test_foreground_unmix_preserves_opaque_rgb_and_cleans_gray_edges(self):
        rgb = Image.new("RGB", (3, 1))
        rgb.putdata([(10, 20, 30), (164, 114, 89), (127, 127, 127)])
        alpha = Image.new("L", (3, 1))
        alpha.putdata([255, 128, 0])
        result = inferred_cutout(rgb, alpha)
        self.assertEqual(result.getpixel((0, 0)), (10, 20, 30, 255))
        self.assertTrue(
            all(abs(a - b) <= 2 for a, b in zip(result.getpixel((1, 0))[:3], (200, 100, 50)))
        )
        self.assertEqual(result.getpixel((2, 0)), (0, 0, 0, 0))

    def test_runtime_grid_can_differ_from_compression_grid(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            image = Image.new("RGBA", (6, 2))
            for x, color in enumerate(["red", "green", "blue"]):
                image.paste(color, (x * 2, 0, x * 2 + 2, 2))
            image.save(root / "actor.png")
            descriptor = struct.pack("<hh4H", -1, 2, 2, 2, 3001, 3002) + bytes(8)
            (root / "actor.record").write_bytes(descriptor)
            manifest = dict(
                entries=[
                    dict(
                        id=3001,
                        type=1,
                        editable="actor.png",
                        image=dict(width=6, height=2, tile_width=6, tile_height=2),
                    ),
                    dict(id=3003, type=4, editable="actor.record"),
                    dict(id=3004, type=5, editable="actor.record"),
                ]
            )
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            layouts = actor_layouts(root)
            self.assertEqual(len(layouts), 1)
            self.assertEqual(layouts[0]["anchor"], [-1, 2])
            frames = direction_frames(root, layouts[0], 0)
            self.assertEqual(
                [im.getpixel((0, 0))[:3] for im in frames], [(255, 0, 0), (0, 128, 0), (0, 0, 255)]
            )


if __name__ == "__main__":
    unittest.main()
