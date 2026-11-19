"""ComfyUI's model-upscale workflow, with per-frame batching and explicit alpha restoration."""
import asyncio
import copy
import hashlib
import io
import json
from pathlib import Path
import time
import uuid

import aiohttp
import numpy as np
from PIL import Image
import requests
from scipy.ndimage import distance_transform_edt

API_WORKFLOW = {
    "1": {"class_type": "UpscaleModelLoader", "inputs": {"model_name": "RealESRGAN_x4plus.safetensors"}},
    "2": {"class_type": "LoadImage", "inputs": {"image": "h1_mission_input.png"}},
    "3": {"class_type": "ImageUpscaleWithModel", "inputs": {"upscale_model": ["1", 0], "image": ["2", 0]}},
    "4": {"class_type": "ImageScale", "inputs": {"image": ["3", 0], "upscale_method": "lanczos", "width": 2560, "height": 1440, "crop": "disabled"}},
    "5": {"class_type": "SaveImage", "inputs": {"images": ["4", 0], "filename_prefix": "h1_mission_2k"}},
}


def padded_rgb(frame):
    """Extend nearest visible colors through transparent pixels to avoid magenta model halos."""
    array = np.array(frame.convert("RGBA"))
    visible = array[:, :, 3] > 0
    if visible.any() and not visible.all():
        nearest = distance_transform_edt(~visible, return_distances=False, return_indices=True)
        array[:, :, :3] = array[nearest[0], nearest[1], :3]
    return Image.fromarray(array[:, :, :3], "RGB")


def restore_alpha(rgb, source, size):
    """Legacy copied-alpha baseline; it cannot fit a contour changed by RGB restoration."""
    output = rgb.convert("RGBA")
    if output.size != size:
        raise ValueError(f"Comfy output size mismatch: {output.size}, expected {size}")
    alpha = source.getchannel("A").resize(size, Image.Resampling.LANCZOS)
    output.putalpha(alpha)
    array = np.array(output)
    array[array[:, :, 3] == 0, :3] = 0  # Avoid storing invisible GAN detail in PNG files.
    return Image.fromarray(array, "RGBA")


class ComfyClient:
    """Queue only this job; use completion events and never restart or interrupt the server."""
    def __init__(self, url="http://127.0.0.1:8188", model="RealESRGAN_x4plus.safetensors", input_directory=None):
        self.url = url.rstrip("/")
        self.model = model
        self.session = requests.Session()
        self.input_directory = Path(input_directory).resolve() if input_directory else None
        self.websocket_heartbeat = 30

    def get(self, path):
        response = self.session.get(self.url + path, timeout=30)
        response.raise_for_status()
        return response.json()

    def workflow(self, uploaded, size, request_id, output_prefix):
        """Build one model-specific graph; node 5 always saves the final exact-size RGB."""
        graph = copy.deepcopy(API_WORKFLOW)
        graph["1"]["inputs"]["model_name"] = self.model
        graph["2"]["inputs"]["image"] = "/".join(part for part in
            (uploaded.get("subfolder", ""), uploaded["name"]) if part)
        graph["4"]["inputs"].update(width=size[0], height=size[1])
        graph["5"]["inputs"]["filename_prefix"] = output_prefix + "/" + request_id
        return graph

    async def _execute(self, graph):
        client_id = "h1-mission-" + uuid.uuid4().hex
        websocket_url = self.url.replace("http://", "ws://").replace("https://", "wss://")
        timeout = aiohttp.ClientTimeout(total=3600)
        async with aiohttp.ClientSession(timeout=timeout) as session:
            async with session.ws_connect(websocket_url + "/ws?clientId=" + client_id,
                                          heartbeat=self.websocket_heartbeat) as socket:
                async with session.post(self.url + "/prompt", json={"prompt": graph, "client_id": client_id}) as response:
                    result = await response.json()
                    if response.status != 200:
                        raise RuntimeError(f"Comfy workflow rejected: {result}")
                    prompt_id = result["prompt_id"]
                async for message in socket:
                    if message.type != aiohttp.WSMsgType.TEXT:
                        continue
                    event = json.loads(message.data)
                    data = event.get("data", {})
                    if data.get("prompt_id") != prompt_id:
                        continue
                    kind = event.get("type")
                    if kind in ("execution_error", "execution_interrupted"):
                        raise RuntimeError(f"Comfy job {prompt_id} failed: {data}")
                    if kind == "execution_success" or (kind == "executing" and data.get("node") is None):
                        return prompt_id
        raise RuntimeError(f"Comfy completion socket closed before job {prompt_id} finished; "
                           "check its history before submitting again")

    def upscale(self, images, size, output_prefix="h1_mission_2k"):
        """Upload an APNG batch so each animation frame receives independent model inference."""
        buffer = io.BytesIO()
        images[0].save(buffer, format="PNG", save_all=len(images) > 1,
                       append_images=images[1:], duration=100, loop=0, compress_level=2)
        payload = buffer.getvalue()
        with Image.open(io.BytesIO(payload)) as encoded:
            if getattr(encoded, "n_frames", 1) != len(images):
                raise ValueError("APNG merged duplicate frames; deduplicate before submitting")
        request_id = hashlib.sha256(payload).hexdigest()[:24] + "-" + uuid.uuid4().hex[:8]
        if self.input_directory:
            directory = self.input_directory / "h1_mission_2k"
            directory.mkdir(parents=True, exist_ok=True)
            (directory / (request_id + ".png")).write_bytes(payload)
            uploaded = dict(name=request_id + ".png", subfolder="h1_mission_2k", type="input")
        else:
            response = self.session.post(self.url + "/upload/image",
                files={"image": (request_id + ".png", payload, "image/png")},
                data={"subfolder": "h1_mission_2k", "type": "input", "overwrite": "true"}, timeout=120)
            response.raise_for_status()
            uploaded = response.json()
        graph = self.workflow(uploaded, size, request_id, output_prefix)
        started = time.monotonic()
        prompt_id = asyncio.run(self._execute(graph))
        history = None
        for attempt in range(20):
            history = self.get("/history/" + prompt_id).get(prompt_id)
            if history is not None:
                break
            time.sleep(0.25)  # Queue history may be committed just after the completion event.
        if history is None:
            raise RuntimeError("Comfy completed but did not commit its history record")
        outputs = history["outputs"]["5"]["images"]
        if len(outputs) != len(images):
            raise ValueError(f"Comfy returned {len(outputs)} frames for {len(images)} inputs")
        result = []
        for item in outputs:
            response = self.session.get(self.url + "/view", params=item, timeout=120)
            response.raise_for_status()
            with Image.open(io.BytesIO(response.content)) as image:
                result.append(image.convert("RGB"))
        record = dict(prompt_id=prompt_id, seconds=round(time.monotonic()-started, 3),
                      frames=len(images), output_size=list(size), workflow=graph,
                      server_files=outputs, uploaded=uploaded)
        return result, record
