"""Recorded Comfy image batches, with explicit independent-still and ordered-video modes."""

import hashlib
import io
import json
from pathlib import Path
import time
import uuid

from PIL import Image
import requests

from .qwen21 import workflow as qwen_workflow
from .seedvr import SeedVRClient


def atomic_json(path, value):
    """Commit a small state file without exposing a partially written JSON document."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + "." + uuid.uuid4().hex + ".tmp")
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    temporary.replace(path)


def independent_workflow(engine, reference, size, prefix, prompt="", steps=40):
    """Split independent stills; an explicit SeedVR video keeps its ordered time dimension."""
    if engine in ("seedvr", "seedvr_video"):
        graph = SeedVRClient().workflow(dict(name=reference), size, "batch", prefix)
        graph["5"]["inputs"]["filename_prefix"] = prefix
        if engine == "seedvr_video":
            return graph
        upstream = ["2", 0]
    elif engine == "qwen":
        graph = qwen_workflow(reference, prompt, size, prefix, steps=steps, cache_device="cpu")
        upstream = ["3", 0]
    elif engine == "birefnet":
        return {
            "1": {
                "class_type": "LoadBackgroundRemovalModel",
                "inputs": {"bg_removal_name": "birefnet.safetensors"},
            },
            "2": {"class_type": "LoadImage", "inputs": {"image": reference}},
            "20": {"class_type": "RebatchImages", "inputs": {"images": ["2", 0], "batch_size": 1}},
            "3": {
                "class_type": "RemoveBackground",
                "inputs": {"bg_removal_model": ["1", 0], "image": ["20", 0]},
            },
            "4": {"class_type": "InvertMask", "inputs": {"mask": ["3", 0]}},
            "6": {
                "class_type": "JoinImageWithAlpha",
                "inputs": {"image": ["20", 0], "alpha": ["4", 0]},
            },
            "5": {
                "class_type": "SaveImage",
                "inputs": {"images": ["6", 0], "filename_prefix": prefix},
            },
        }
    else:
        raise ValueError(f"Unknown restoration engine: {engine}")
    graph["20"] = {"class_type": "RebatchImages", "inputs": {"images": upstream, "batch_size": 1}}
    graph["3" if engine == "seedvr" else "4"]["inputs"]["image"] = ["20", 0]
    return graph


class IndependentBatchClient:
    """Persist the submitted ID before waiting; interrupted callers can recover the same job."""

    def __init__(self, input_directory, url="http://127.0.0.1:8188"):
        self.input_directory = Path(input_directory)
        self.url = url.rstrip("/")
        self.session = requests.Session()
        self.allow_own_queue = False

    def get(self, path):
        response = self.session.get(self.url + path, timeout=45)
        response.raise_for_status()
        return response.json()

    def run(self, engine, images, size, record_path, prompt="", steps=40):
        """Return exact saved PNG bytes in frame order; never convert away native alpha."""
        record_path = Path(record_path)
        if not images or len({image.size for image in images}) != 1:
            raise ValueError("A batch must contain equally sized independent stills")
        temporal = engine == "seedvr_video"
        if temporal:
            indices = list(range(len(images)))
        else:
            unique, indices, seen = [], [], {}
            for image in images:
                content = hashlib.sha256(image.mode.encode() + image.tobytes()).digest()
                if content not in seen:
                    seen[content] = len(unique)
                    unique.append(image)
                indices.append(seen[content])
            images = unique
        buffer = io.BytesIO()
        images[0].save(
            buffer,
            format="PNG",
            save_all=len(images) > 1,
            append_images=images[1:],
            duration=100,
            loop=0,
            compress_level=2,
            # Full SOURCE frames with BACKGROUND disposal preserve identical video frames.
            **({"disposal": 1, "blend": 0} if temporal else {}),
        )
        payload = buffer.getvalue()
        with Image.open(io.BytesIO(payload)) as encoded:
            if getattr(encoded, "n_frames", 1) != len(images):
                raise ValueError("Deduplicate identical inputs before APNG batching")
        identity = dict(
            engine=engine,
            input_sha256=hashlib.sha256(payload).hexdigest(),
            size=list(size),
            frames=len(images),
            steps=1 if temporal else None if engine == "birefnet" else steps,
            prompt=prompt,
            graph_version=2 if engine in ("seedvr_video", "birefnet") else 1,
            output_order=indices,
        )
        key = hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()
        folder = "h1_mission_hybrid"
        directory = self.input_directory / folder
        directory.mkdir(parents=True, exist_ok=True)
        filename = key + ".png"
        input_path = directory / filename
        if not input_path.exists():
            input_path.write_bytes(payload)
        graph = independent_workflow(
            engine, folder + "/" + filename, size, folder + "/" + key, prompt, steps
        )
        if record_path.exists():
            record = json.loads(record_path.read_text(encoding="utf-8"))
            if record["identity"] != identity:
                raise ValueError("A resumed batch has different inputs or settings")
        else:
            # Yield between our batches when another client is already using this server.
            while True:
                queue = self.get("/queue")
                busy = queue.get("queue_running", []) + queue.get("queue_pending", [])
                own_work = busy and all(
                    entry[3].get("client_id", "").startswith("h1-hybrid-") for entry in busy
                )
                if not busy or (self.allow_own_queue and own_work):
                    break
                time.sleep(30)
            response = self.session.post(
                self.url + "/prompt",
                json={"prompt": graph, "client_id": "h1-hybrid-" + key},
                timeout=45,
            )
            response.raise_for_status()
            reply = response.json()
            record = dict(
                identity=identity,
                workflow=graph,
                prompt_id=reply["prompt_id"],
                submitted=time.time(),
                status="submitted",
            )
            atomic_json(record_path, record)
        prompt_id = record["prompt_id"]
        while True:
            try:
                history = self.get("/history/" + prompt_id).get(prompt_id)
            except requests.Timeout:
                # A busy local CUDA stage may temporarily delay the server's event loop.
                history = None
            if history is not None:
                if not history.get("status", {}).get("completed"):
                    record.update(status="failed", server_status=history.get("status"))
                    atomic_json(record_path, record)
                    raise RuntimeError(f"Comfy job failed: {prompt_id}; inspect {record_path}")
                break
            if time.time() - record["submitted"] > 7200:
                raise TimeoutError(f"Still waiting for {prompt_id}; resume, do not resubmit")
            time.sleep(1)  # Avoid a five-second latency floor for short independent still batches.
        outputs = history["outputs"]["5"]["images"]
        if len(outputs) != len(images):
            raise ValueError(f"Expected {len(images)} stills, received {len(outputs)}")
        result = []
        for item in outputs:
            response = self.session.get(self.url + "/view", params=item, timeout=120)
            response.raise_for_status()
            png = response.content
            with Image.open(io.BytesIO(png)) as image:
                if image.size != tuple(size) or (
                    engine in ("qwen", "birefnet") and image.mode != "RGBA"
                ):
                    raise ValueError(f"Wrong output format: {image.mode} {image.size}")
            result.append(png)
        record.update(
            status="complete",
            history_poll_seconds=1,
            seconds=round(time.time() - record["submitted"], 3),
            server_files=outputs,
            output_sha256=[hashlib.sha256(p).hexdigest() for p in result],
            output_mask_reapplied=False,
            source_mask_reapplied=False,
            new_mask_generated=engine == "birefnet",
        )
        atomic_json(record_path, record)
        return [result[index] for index in indices], record
