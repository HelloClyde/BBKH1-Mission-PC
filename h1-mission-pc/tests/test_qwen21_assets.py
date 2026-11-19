"""Protect native RGBA output boundaries; model and edge quality need actual image trials."""
import io
from pathlib import Path
import sys
import unittest

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from mission_assets.qwen21 import inspect_native_rgba, workflow, VAE


def png(image):
    """Encode a small file fixture with its actual channel mode intact."""
    buffer = io.BytesIO()
    image.save(buffer, format="PNG")
    return buffer.getvalue()


class NativeRGBAContractTests(unittest.TestCase):
    def test_output_is_sampled_rgba_not_a_restored_input_mask(self):
        graph = workflow("source.png", "Transparent sprite", (800, 800), "trial")
        save = next(node for node in graph.values() if node["class_type"] == "SaveImage")
        decoded = graph[save["inputs"]["images"][0]]
        self.assertEqual(decoded["class_type"], "VAEDecode")
        sampler = graph[decoded["inputs"]["samples"][0]]
        self.assertEqual(sampler["class_type"], "KSampler")
        self.assertEqual(sampler["inputs"]["denoise"], 1.0)
        conditioning = graph[sampler["inputs"]["latent_image"][0]]
        self.assertEqual(conditioning["class_type"], "TextEncodeQwenImage21")
        self.assertEqual(sampler["inputs"]["latent_image"][1], 2)
        self.assertEqual(graph[decoded["inputs"]["vae"][0]]["inputs"]["vae_name"], VAE)
        joins = [node for node in graph.values() if node["class_type"] == "JoinImageWithAlpha"]
        self.assertEqual(len(joins), 1)
        self.assertEqual(graph[joins[0]["inputs"]["image"][0]]["class_type"], "LoadImage")

    def test_rgba_file_is_required_and_partial_opacity_is_accepted(self):
        image = Image.new("RGBA", (3, 3), (80, 120, 160, 0))
        image.putpixel((1, 1), (20, 40, 60, 255))
        image.putpixel((1, 2), (30, 50, 70, 128))
        self.assertTrue(inspect_native_rgba(png(image), (3, 3))["native_rgba"])
        with self.assertRaisesRegex(ValueError, "got RGB"):
            inspect_native_rgba(png(image.convert("RGB")), (3, 3))
        with self.assertRaisesRegex(ValueError, "fully opaque"):
            inspect_native_rgba(png(Image.new("RGBA", (3, 3), (128, 128, 128, 255))), (3, 3))
        self.assertTrue(inspect_native_rgba(png(Image.new("RGBA", (3, 3), (255, 255, 255, 128))), (3, 3))["native_rgba"])
        with self.assertRaisesRegex(ValueError, "entirely invisible"):
            inspect_native_rgba(png(Image.new("RGBA", (3, 3), (0, 0, 0, 0))), (3, 3))
        with self.assertRaisesRegex(ValueError, "Expected native RGBA"):
            inspect_native_rgba(png(image), (4, 4))


if __name__ == "__main__":
    unittest.main()
