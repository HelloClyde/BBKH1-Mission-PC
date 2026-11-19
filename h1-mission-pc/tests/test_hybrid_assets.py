"""Protect independent poses, generated alpha, fixed anchors, and incomplete-profile rejection."""

import io
import json
from pathlib import Path
import sys
import tempfile
import unittest

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from mission_assets.comfy_batch import independent_workflow
from mission_assets.hybrid import finish_native, finalize, placement, seed_phase


class HybridAssetTests(unittest.TestCase):
    def test_gpt_water_override_is_not_counted_as_native_qwen_acceptance(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tiles").mkdir()
            (root / "qa").mkdir()
            Image.new("RGBA", (2, 2), "cyan").save(root / "tiles/water.png")
            (root / "qa/water.json").write_text(json.dumps(dict(needs_review=False,
                visual_review=dict(method="gpt-image-water-projection", note="fixture"))))
            plan = dict(frames=dict(water=dict(engine="hybrid")), resources=[],
                        counts=dict(hybrid_unique=1),
                        identity=dict(render=[2560, 1440], source_sha256="fixture"))
            profile = finalize(root, plan)
            self.assertEqual(profile["counts"]["accepted_native_unique"], 0)
            self.assertEqual(profile["counts"]["reviewed_material_override_unique"], 1)
            self.assertIn("water", profile["provenance"]["reviewed_material_overrides"])

    def test_native_digit_resource_is_not_submitted_for_ai_restoration(self):
        from mission_assets.hybrid_plan import plan_assets

        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            assets, output = root / "assets", root / "output"
            assets.mkdir()
            Image.new("RGBA", (8, 240), "white").save(assets / "digits.png")
            manifest = dict(
                entries=[
                    dict(
                        id=17,
                        type=1,
                        editable="digits.png",
                        image=dict(width=8, height=240, tile_width=8, tile_height=240),
                    )
                ]
            )
            (assets / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            plan = plan_assets(assets, output)
            self.assertEqual(plan["frames"], {})
            self.assertEqual(plan["resources"], [])
            self.assertEqual(plan["counts"]["runtime_c_digit_resources"], 1)
            self.assertFalse((output / "source").exists())

    def test_singleton_mapping_precedes_both_model_specific_encoders(self):
        for engine in ("seedvr", "qwen"):
            graph = independent_workflow(engine, "stills.png", (320, 544), "test")
            node = "3" if engine == "seedvr" else "4"
            self.assertEqual(graph[node]["inputs"]["image"], ["20", 0])
            self.assertEqual(graph["20"]["inputs"]["batch_size"], 1)
        graph = independent_workflow("qwen", "stills.png", (320, 544), "test")
        self.assertEqual(graph[graph["5"]["inputs"]["images"][0]]["class_type"], "VAEDecode")
        self.assertEqual(graph["9"]["inputs"]["device"], "cpu")

    def test_new_contour_and_partial_alpha_survive_rectangular_placement(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "source").mkdir()
            source = Image.new("RGBA", (40, 40))
            source.paste((80, 90, 100, 255), (15, 15, 25, 25))
            source.save(root / "source/frame.png")
            frame = dict(
                source_size=[40, 40],
                size=[80, 80],
                bbox=[15, 15, 25, 25],
                engine="hybrid",
                uses=[[3001, 0]],
            )
            _, box = placement(frame)
            generated = Image.new("RGBA", (64, 64), (255, 0, 255, 2))
            generated.paste((10, 100, 200, 255), (16, 16, 38, 38))
            generated.putpixel((15, 22), (20, 110, 220, 128))
            buffer = io.BytesIO()
            generated.save(buffer, format="PNG")
            finish_native(root, "frame", frame, buffer.getvalue())
            # Select the produced tile, excluding the original source fixture.
            tile_path = (
                (root / "tiles/frame.png")
                if (root / "tiles/frame.png").exists()
                else root / "review/frame.png"
            )
            with Image.open(tile_path) as image:
                self.assertEqual(image.getpixel((box[0] + 15, box[1] + 22)), (20, 110, 220, 128))
                self.assertEqual(image.getpixel((box[0], box[1])), (0, 0, 0, 0))
            qa = json.loads((root / "qa/frame.json").read_text(encoding="utf-8"))
            self.assertFalse(qa["output_mask_reapplied"])

    def test_rejected_or_missing_frames_never_create_a_complete_profile(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            plan = dict(frames={"missing": {"engine": "hybrid"}}, counts={}, identity={})
            with self.assertRaisesRegex(ValueError, "no complete profile"):
                finalize(root, plan)
            self.assertFalse((root / "profile.json").exists())
            self.assertFalse(json.loads((root / "progress.json").read_text())["complete"])

    def test_legitimate_canvas_edge_is_not_mistaken_for_a_clipped_contour(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "source").mkdir()
            source = Image.new("RGBA", (40, 40))
            source.paste((50, 90, 120, 255), (0, 0, 32, 32))
            source.save(root / "source/frame.png")
            frame = dict(
                source_size=[40, 40],
                size=[80, 80],
                bbox=[0, 0, 32, 32],
                engine="hybrid",
                uses=[[407, 0]],
            )
            generated = source.resize((80, 80), Image.Resampling.NEAREST)
            buffer = io.BytesIO()
            generated.save(buffer, format="PNG")
            qa = finish_native(root, "frame", frame, buffer.getvalue())
            self.assertEqual(qa["border_alpha_max"], 255)
            self.assertEqual(qa["empty_margin_alpha_max"], 0)
            self.assertFalse(qa["needs_review"])

    def test_resume_keeps_a_hand_edited_opaque_tile(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "seedvr").mkdir()
            (root / "tiles").mkdir()
            Image.new("RGB", (80, 80), (5, 10, 15)).save(root / "seedvr/frame.png")
            edited = root / "tiles/frame.png"
            Image.new("RGBA", (80, 80), (80, 90, 100, 255)).save(edited)
            before = edited.read_bytes()
            frame = dict(source_size=[40, 40], size=[80, 80], engine="seedvr")
            seed_phase(root, dict(frames={"frame": frame}), None)
            self.assertEqual(edited.read_bytes(), before)

    def test_identical_ui_alpha_does_not_certify_generated_text(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "source").mkdir()
            source = Image.new("RGBA", (40, 40))
            source.paste((50, 90, 120, 255), (8, 8, 32, 32))
            ImageDraw.Draw(source).text((10, 12), "OK", fill="white")
            source.save(root / "source/frame.png")
            generated = source.copy()
            generated.paste((50, 90, 120, 255), (8, 8, 32, 32))
            ImageDraw.Draw(generated).text((10, 12), "NO", fill="white")
            buffer = io.BytesIO()
            generated.save(buffer, format="PNG")
            frame = dict(
                source_size=[40, 40],
                size=[40, 40],
                bbox=[8, 8, 32, 32],
                engine="hybrid",
                uses=[[64, 0]],
            )
            qa = finish_native(root, "frame", frame, buffer.getvalue())
            self.assertEqual(qa["iou"], 1.0)
            self.assertTrue(qa["text_review_required"])
            self.assertTrue(qa["needs_review"])
            self.assertFalse((root / "tiles/frame.png").exists())

    def test_unusable_native_alpha_is_held_for_review_without_stopping_other_frames(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "source").mkdir()
            source = Image.new("RGBA", (40, 40))
            source.paste((50, 90, 120, 255), (8, 8, 32, 32))
            frame = dict(
                source_size=[40, 40],
                size=[40, 40],
                bbox=[8, 8, 32, 32],
                engine="hybrid",
                uses=[[3001, 0]],
            )
            for alpha in (0, 255):
                key = str(alpha)
                source.save(root / "source" / (key + ".png"))
                generated = Image.new("RGBA", (64, 64), (20, 40, 60, alpha))
                buffer = io.BytesIO()
                generated.save(buffer, format="PNG")
                qa = finish_native(root, key, frame, buffer.getvalue())
                self.assertFalse(qa["native_alpha_valid"])
                self.assertTrue(qa["needs_review"])
                self.assertFalse((root / "tiles" / (key + ".png")).exists())
                self.assertTrue((root / "review" / (key + ".png")).exists())

    def test_translucent_effect_cannot_silently_become_an_opaque_shape(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "source").mkdir()
            source = Image.new("RGBA", (40, 40))
            source.paste((240, 160, 50, 64), (8, 8, 32, 32))
            source.save(root / "source/frame.png")
            generated = Image.new("RGBA", (64, 64))
            generated.paste((240, 160, 50, 255), (8, 8, 32, 32))
            buffer = io.BytesIO()
            generated.save(buffer, format="PNG")
            frame = dict(
                source_size=[40, 40],
                size=[40, 40],
                bbox=[8, 8, 32, 32],
                engine="hybrid",
                uses=[[5541, 0]],
            )
            qa = finish_native(root, "frame", frame, buffer.getvalue())
            self.assertEqual(qa["iou"], 1.0)
            self.assertTrue(qa["opacity_review_required"])
            self.assertTrue(qa["needs_review"])
            # A failed opacity check must hold the actual output, not silently paste old alpha.
            with Image.open(root / "review/frame.png") as candidate:
                self.assertEqual(candidate.getpixel((16, 16))[3], 255)


if __name__ == "__main__":
    unittest.main()
