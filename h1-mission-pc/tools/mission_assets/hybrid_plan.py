"""Plan editable QHD stills while retaining every original atlas slot and logical anchor."""

from collections import Counter
import hashlib
import json
from pathlib import Path
import struct

import numpy as np
from PIL import Image

from .comfy_batch import atomic_json

PLAN_VERSION = 1
MODEL_HASHES = {
    "seedvr": "5aa0d25fc9d35e449b659d0c9a5dcb22e2a4fa04032101b95a39da42b32c1be6",
    "seedvr_vae": "20678548f420d98d26f11442d3528f8b8c94e57ee046ef93dbb7633da8612ca1",
    "qwen": "cb74113cb03faecd79611b01fd7fd642f0aa60d6f0b95086abee214d75eaa57d",
    "qwen_text": "8bfd0f6e12abf2d2d697ecc888e5e90b0d6741d6708f05799f53afa560452e8f",
    "qwen_vae": "bb21f7473051e1ac368515dd3f2e15cd44d7a11748ee8823e1ddca3e4876b7c9",
}


def atomic_png(image, path):
    """Save an editable PNG only after the entire encoded file is available."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix(".tmp")
    image.save(temporary, format="PNG", compress_level=4)
    temporary.replace(path)


def plan_assets(assets, output, render=(2560, 1440)):
    """Deduplicate exact RGBA frames, never infer empties, and separate known glow failures."""
    assets, output = Path(assets), Path(output)
    manifest_bytes = (assets / "manifest.json").read_bytes()
    manifest = json.loads(manifest_bytes)
    fingerprint = hashlib.sha256(manifest_bytes)
    resources, frames, counts = [], {}, Counter()
    for entry in manifest["entries"]:
        if entry["type"] != 1:
            continue
        source = assets / entry["editable"]
        fingerprint.update(hashlib.sha256(source.read_bytes()).digest())
        meta = entry["image"]
        logical = (meta["tile_width"], meta["tile_height"])
        columns, rows = meta["width"] // logical[0], meta["height"] // logical[1]
        target = (
            max(1, round(logical[0] * render[0] / 480)),
            max(1, round(logical[1] * render[1] / 272)),
        )
        resource = dict(
            id=entry["id"], columns=columns, rows=rows, width=target[0], height=target[1], tiles=[]
        )
        with Image.open(source) as master:
            if master.size != (meta["width"], meta["height"]):
                raise ValueError(f"Source atlas geometry changed: {entry['id']}")
            atlas = master.convert("RGBA")
        for index in range(columns * rows):
            counts["total_frames"] += 1
            x, y = index % columns * logical[0], index // columns * logical[1]
            frame = atlas.crop((x, y, x + logical[0], y + logical[1]))
            alpha = frame.getchannel("A")
            if not alpha.getbbox():
                resource["tiles"].append(dict(solid=[0, 0, 0, 0]))
                counts["empty_frames"] += 1
                continue
            if all(low == high for low, high in frame.getextrema()):
                resource["tiles"].append(dict(solid=list(frame.getpixel((0, 0)))))
                counts["solid_frames"] += 1
                continue
            pixels = np.array(frame)
            pixels[pixels[:, :, 3] == 0, :3] = 0
            # Invisible magenta is not part of the editable object's identity.
            key = hashlib.sha256(
                struct.pack("<4I", *logical, *target) + pixels.tobytes()
            ).hexdigest()
            resource["tiles"].append("tiles/" + key + ".png")
            if key in frames:
                counts["duplicate_frames"] += 1
                frames[key]["uses"].append([entry["id"], index])
                continue
            visible = pixels[:, :, :3][pixels[:, :, 3] > 0]
            if np.all(visible == visible[0]):
                engine = "shape"
            elif 65 <= entry["id"] <= 79:
                engine = "glow_preserve"  # Qwen demonstrably changed these rays into opaque shapes.
            elif alpha.getextrema()[0] == 255:
                engine = "seedvr"
            else:
                engine = "hybrid"
            frame = Image.fromarray(pixels)
            path = output / "source" / (key + ".png")
            if not path.exists():
                atomic_png(frame, path)
            frames[key] = dict(
                size=list(target),
                source_size=list(logical),
                engine=engine,
                bbox=list(alpha.getbbox()),
                uses=[[entry["id"], index]],
            )
            counts[engine + "_unique"] += 1
        resources.append(resource)
        if len(resources) % 200 == 0:
            print(f"Plan {len(resources)} resources / {len(frames)} unique stills", flush=True)
    identity = dict(
        version=PLAN_VERSION,
        render=list(render),
        source_sha256=fingerprint.hexdigest(),
        models_sha256=MODEL_HASHES,
        seed=42,
        qwen_steps=40,
        qwen_cache="cpu",
        rgba_output="native-decoder-no-source-mask",
        independent_stills=True,
    )
    plan = dict(identity=identity, resources=resources, frames=frames, counts=dict(counts))
    atomic_json(output / "plan.json", plan)
    atomic_json(
        output / "progress.json", dict(status="planned", counts=dict(counts), complete=False)
    )
    return plan
