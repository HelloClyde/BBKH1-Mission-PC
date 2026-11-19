"""Qwen Image 2.1 generates RGB and alpha jointly; no output mask is reapplied."""
import asyncio
import hashlib
import io
import json
import time
import uuid

from PIL import Image

from .comfy import ComfyClient

MODEL = "qwen_image_2.1_int8_convrot.safetensors"
TEXT_ENCODER = "qwen3vl_8b_int8_convrot.safetensors"
VAE = "qwen_image_2.1_vae_bf16.safetensors"


def inspect_native_rgba(png, size):
    """Reject RGB/opaque PNGs without manufacturing alpha; translucent effects remain valid."""
    with Image.open(io.BytesIO(png)) as image:
        if image.mode != "RGBA" or image.size != tuple(size):
            raise ValueError(f"Expected native RGBA {size}, got {image.mode} {image.size}")
        low, high = image.getchannel("A").getextrema()
        if low == 255 or high == 0:
            raise ValueError(f"Native alpha is fully opaque or entirely invisible: {low, high}")
        return dict(native_rgba=True, alpha_min=low, alpha_max=high)


def workflow(reference_name, prompt, size, prefix, seed=42, steps=25, cache_device="auto"):
    """Encode RGBA only as a reference, then sample a fresh four-channel image latent."""
    if any(value < 32 or value % 32 for value in size):
        raise ValueError("Qwen reference dimensions must be positive multiples of 32")
    return {
        "1": {"class_type": "UNETLoader", "inputs": {"unet_name": MODEL, "weight_dtype": "default"}},
        "2": {"class_type": "LoadImage", "inputs": {"image": reference_name}},
        "3": {"class_type": "JoinImageWithAlpha", "inputs": {"image": ["2", 0], "alpha": ["2", 1]}},
        "4": {"class_type": "ImageScale", "inputs": {"image": ["3", 0], "upscale_method": "lanczos", "width": size[0], "height": size[1], "crop": "disabled"}},
        "6": {"class_type": "CLIPLoader", "inputs": {"clip_name": TEXT_ENCODER, "type": "qwen_image", "device": "default"}},
        "7": {"class_type": "VAELoader", "inputs": {"vae_name": VAE}},
        "8": {"class_type": "TextEncodeQwenImage21", "inputs": {"clip": ["6", 0], "vae": ["7", 0], "prompt": prompt, "negative_prompt": "", "resolution": 0, "images.image_1": ["4", 0]}},
        "9": {"class_type": "QwenImage21Cache", "inputs": {"model": ["1", 0], "device": cache_device, "dtype": "default"}},
        "10": {"class_type": "KSampler", "inputs": {"model": ["9", 0], "positive": ["8", 0], "negative": ["8", 1], "latent_image": ["8", 2], "seed": seed, "steps": steps, "cfg": 1.0, "sampler_name": "euler", "scheduler": "simple", "denoise": 1.0}},
        "11": {"class_type": "VAEDecode", "inputs": {"samples": ["10", 0], "vae": ["7", 0]}},
        "5": {"class_type": "SaveImage", "inputs": {"images": ["11", 0], "filename_prefix": prefix}},
    }


class Qwen21Client(ComfyClient):
    """Keep the saved native RGBA PNG bytes and source metadata for alpha inspection."""

    def __init__(self, url="http://127.0.0.1:8188", input_directory=None):
        super().__init__(url, MODEL, input_directory)
        self.websocket_heartbeat = 180  # Large reference/VAE stages can block the server briefly.

    def generate(self, reference, prompt, size, seed=42, steps=25, cache_device="auto"):
        """Return the unmodified server PNG for validation at the caller."""
        buffer = io.BytesIO()
        reference.save(buffer, format="PNG")
        payload = buffer.getvalue()
        request_id = uuid.uuid4().hex
        filename = request_id + ".png"
        folder = "h1_mission_qwen21"
        if self.input_directory:
            directory = self.input_directory / folder
            directory.mkdir(parents=True, exist_ok=True)
            (directory / filename).write_bytes(payload)
        else:
            response = self.session.post(self.url + "/upload/image",
                files={"image": (filename, payload, "image/png")},
                data={"subfolder": folder, "type": "input"}, timeout=120)
            response.raise_for_status()
        graph = workflow(folder + "/" + filename, prompt, size,
                         folder + "/" + request_id, seed, steps, cache_device)
        started = time.monotonic()
        prompt_id = asyncio.run(self._execute(graph))
        history = None
        for attempt in range(20):
            history = self.get("/history/" + prompt_id).get(prompt_id)
            if history is not None:
                break
            time.sleep(0.25)
        if history is None:
            raise RuntimeError("Qwen job completed without a committed history record")
        outputs = history["outputs"]["5"]["images"]
        if len(outputs) != 1:
            raise ValueError("Expected one native RGBA output")
        response = self.session.get(self.url + "/view", params=outputs[0], timeout=120)
        response.raise_for_status()
        png = response.content
        record = dict(prompt_id=prompt_id, seconds=round(time.monotonic()-started, 3),
                      workflow=graph, server_file=outputs[0],
                      output_mask_reapplied=False, png_sha256=hashlib.sha256(png).hexdigest())
        return png, record
