"""Native ComfyUI SeedVR2 image restoration, matching its official one-step workflow."""
from .comfy import ComfyClient
from PIL import Image


def neutral_rgb(original):
    """Give diffusion a neutral background instead of repeating edge colors into empty space."""
    context = Image.new("RGBA", original.size, (127, 127, 127, 255))
    context.alpha_composite(original.convert("RGBA"))
    return context.convert("RGB")


class SeedVRClient(ComfyClient):
    """Restore one independent game tile at a time; unrelated poses are never video frames."""

    def __init__(self, url="http://127.0.0.1:8188", model="seedvr2_7b_int8_convrot.safetensors",
                 input_directory=None, seed=42):
        super().__init__(url, model, input_directory)
        self.seed = seed

    def workflow(self, uploaded, size, request_id, output_prefix):
        """Use tiled VAE, one Euler step and Lab color matching without added sharpening."""
        return {
            "1": {"class_type": "UNETLoader", "inputs": {"unet_name": self.model, "weight_dtype": "default"}},
            "2": {"class_type": "LoadImage", "inputs": {"image": "/".join(part for part in
                (uploaded.get("subfolder", ""), uploaded["name"]) if part)}},
            "3": {"class_type": "ImageScale", "inputs": {"image": ["2", 0], "upscale_method": "lanczos", "width": size[0], "height": size[1], "crop": "disabled"}},
            "6": {"class_type": "VAELoader", "inputs": {"vae_name": "seedvr2_ema_vae_fp16.safetensors"}},
            "7": {"class_type": "SeedVR2Preprocess", "inputs": {"resized_images": ["3", 0]}},
            "8": {"class_type": "VAEEncodeTiled", "inputs": {"pixels": ["7", 0], "vae": ["6", 0], "tile_size": 512, "overlap": 128, "temporal_size": 4096, "temporal_overlap": 8}},
            "9": {"class_type": "SeedVR2Conditioning", "inputs": {"model": ["1", 0], "vae_conditioning": ["8", 0]}},
            "10": {"class_type": "KSampler", "inputs": {"model": ["1", 0], "positive": ["9", 0], "negative": ["9", 1], "latent_image": ["8", 0], "seed": self.seed, "steps": 1, "cfg": 1.0, "sampler_name": "euler", "scheduler": "simple", "denoise": 1.0}},
            "11": {"class_type": "VAEDecodeTiled", "inputs": {"samples": ["10", 0], "vae": ["6", 0], "tile_size": 512, "overlap": 128, "temporal_size": 4096, "temporal_overlap": 8}},
            "12": {"class_type": "SeedVR2PostProcessing", "inputs": {"images": ["11", 0], "original_resized_images": ["3", 0], "color_correction_method": "lab"}},
            "4": {"class_type": "ImageScale", "inputs": {"image": ["12", 0], "upscale_method": "lanczos", "width": size[0], "height": size[1], "crop": "disabled"}},
            "5": {"class_type": "SaveImage", "inputs": {"images": ["4", 0], "filename_prefix": output_prefix + "/" + request_id}},
        }

    def upscale(self, images, size, output_prefix="h1_mission_seedvr2"):
        """Enforce independent inference because SeedVR2 treats APNG batches as video."""
        if len(images) != 1:
            raise ValueError("SeedVR2 game tiles must be submitted one at a time")
        return super().upscale(images, size, output_prefix)
