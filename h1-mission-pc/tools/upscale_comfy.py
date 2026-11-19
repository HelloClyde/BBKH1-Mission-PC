"""Build a resumable per-frame 2K asset profile through the existing ComfyUI server."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import struct
import time

import numpy as np
from PIL import Image

from mission_assets.comfy import API_WORKFLOW, ComfyClient, padded_rgb, restore_alpha
from mission_assets.seedvr import SeedVRClient, neutral_rgb

ROOT = Path(__file__).resolve().parents[1]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def atomic_json(path, value):
    temporary = path.with_suffix(".tmp")
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    temporary.replace(path)


def atomic_png(image, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix(".tmp")
    image.save(temporary, format="PNG", compress_level=6)
    temporary.replace(path)


def plan_assets(source, output, width, height, model_sha, engine="realesrgan", seed=42,
                vae_sha=None, model_name="seedvr2_7b_int8_convrot.safetensors"):
    """Keep logical grids, deduplicate RGB/alpha independently, and never infer empty frames."""
    manifest = json.loads((source / "manifest.json").read_text(encoding="utf-8"))
    entries = [entry for entry in manifest["entries"] if entry["type"] == 1]
    fingerprint = hashlib.sha256((source / "manifest.json").read_bytes())
    for entry in entries:
        fingerprint.update(hashlib.sha256((source / entry["editable"]).read_bytes()).digest())
    identity = dict(source_sha256=fingerprint.hexdigest(), render=[width, height],
                    model_sha256=model_sha, workflow_sha256=digest(json.dumps(API_WORKFLOW, sort_keys=True).encode()),
                    preprocessing="nearest-visible-rgb-alpha-lanczos-v1")
    if engine == "seedvr2":
        if not vae_sha:
            raise ValueError("SeedVR2 profiles also require the VAE SHA-256")
        graph = SeedVRClient(model=model_name, seed=seed).workflow(
            dict(name="input.png", subfolder=""), (width, height), "identity", "identity")
        identity.update(engine="seedvr2", seed=seed, vae_sha256=vae_sha,
                        workflow_sha256=digest(json.dumps(graph, sort_keys=True).encode()),
                        preprocessing="neutral-gray-alpha-lanczos-v1")
    plan_path = output / "plan.json"
    if plan_path.exists():
        previous = json.loads(plan_path.read_text(encoding="utf-8"))
        if previous["identity"] != identity:
            raise ValueError("Output directory belongs to different source/model/settings; use another output directory")
        return previous
    output.mkdir(parents=True, exist_ok=True)
    for folder in ("cache/input", "cache/alpha", "cache/rgb", "tiles"):
        (output / folder).mkdir(parents=True, exist_ok=True)
    jobs, frames, resources, counts = {}, {}, [], defaultdict(int)
    for number, entry in enumerate(entries, 1):
        metadata = entry["image"]
        tile_width, tile_height = metadata["tile_width"], metadata["tile_height"]
        columns, rows = metadata["width"] // tile_width, metadata["height"] // tile_height
        target = (max(1, round(tile_width * width / 480)), max(1, round(tile_height * height / 272)))
        resource = dict(id=entry["id"], columns=columns, rows=rows, width=target[0], height=target[1], tiles=[])
        with Image.open(source / entry["editable"]) as master:
            atlas = master.convert("RGBA")
        if atlas.size != (metadata["width"], metadata["height"]):
            raise ValueError(f'Upscale source must be the original logical atlas: ID {entry["id"]}')
        for index in range(metadata["tile_count"]):
            counts["total_frames"] += 1
            x, y = index % columns * tile_width, index // columns * tile_height
            frame = atlas.crop((x, y, x + tile_width, y + tile_height))
            alpha = frame.getchannel("A")
            if alpha.getbbox() is None:
                resource["tiles"].append({"solid": [0, 0, 0, 0]})
                counts["empty_frames"] += 1
                continue
            extrema = frame.getextrema()
            if all(low == high for low, high in extrema):
                resource["tiles"].append({"solid": list(frame.getpixel((0, 0)))})
                counts["solid_frames"] += 1
                continue
            rgb = neutral_rgb(frame) if engine == "seedvr2" else padded_rgb(frame)
            rgb_key = digest(bytes.fromhex(model_sha) + struct.pack("<4I", *rgb.size, *target) + rgb.tobytes())
            alpha_key = digest(struct.pack("<2I", *alpha.size) + alpha.tobytes())
            frame_key = digest(bytes.fromhex(rgb_key) + bytes.fromhex(alpha_key))
            resource["tiles"].append("tiles/" + frame_key + ".png")
            if frame_key in frames:
                counts["duplicate_frames"] += 1
                continue
            frames[frame_key] = dict(rgb=rgb_key, alpha=alpha_key, size=list(target))
            alpha_path = output / "cache/alpha" / (alpha_key + ".png")
            if not alpha_path.exists():
                atomic_png(alpha, alpha_path)
            if rgb_key not in jobs:
                input_path = output / "cache/input" / (rgb_key + ".png")
                atomic_png(rgb, input_path)
                flat = all(low == high for low, high in rgb.getextrema())
                flat_rgb = list(rgb.getpixel((0, 0))) if flat else None
                if engine == "seedvr2":
                    # A one-color silhouette needs its original alpha, not a
                    # diffusion pass over a potentially enormous gray canvas.
                    pixels = np.asarray(frame)
                    visible = pixels[:, :, :3][pixels[:, :, 3] > 0]
                    if np.all(visible == visible[0]):
                        flat_rgb = visible[0].tolist()
                jobs[rgb_key] = dict(source_size=list(rgb.size), size=list(target), frames=[],
                                     flat_rgb=flat_rgb)
            jobs[rgb_key]["frames"].append(frame_key)
        resources.append(resource)
        if number % 100 == 0:
            print(f"Planning {number}/{len(entries)} resources, {len(frames)} unique visible frames", flush=True)
    plan = dict(identity=identity, resources=resources, frames=frames, jobs=jobs, counts=dict(counts))
    atomic_json(plan_path, plan)
    return plan


def finish_frames(output, plan, key, rgb):
    """Write final PNGs atomically; the same inferred RGB may have multiple source alpha masks."""
    for frame_key in plan["jobs"][key]["frames"]:
        target = output / "tiles" / (frame_key + ".png")
        if target.exists():
            continue
        frame = plan["frames"][frame_key]
        with Image.open(output / "cache/alpha" / (frame["alpha"] + ".png")) as source:
            alpha = source.convert("L")
        original = Image.new("RGBA", alpha.size)
        original.putalpha(alpha)
        atomic_png(restore_alpha(rgb, original, tuple(frame["size"])), target)


def run_plan(output, plan, client, batch_size, max_batch_pixels):
    groups = defaultdict(list)
    for key, job in plan["jobs"].items():
        if all((output / "tiles" / (frame + ".png")).exists() for frame in job["frames"]):
            continue
        cached = output / "cache/rgb" / (key + ".png")
        if cached.exists():
            with Image.open(cached) as rgb:
                finish_frames(output, plan, key, rgb)
            continue
        if job["flat_rgb"] is not None:
            finish_frames(output, plan, key, Image.new("RGB", tuple(job["size"]), tuple(job["flat_rgb"])))
            continue
        groups[tuple(job["source_size"] + job["size"])].append(key)
    total = sum(len(keys) for keys in groups.values())
    completed = 0
    started = time.monotonic()
    for dimensions, keys in groups.items():
        width, height = dimensions[2:]
        count = max(1, min(batch_size, max_batch_pixels // (width * height)))
        for offset in range(0, len(keys), count):
            batch = keys[offset:offset + count]
            # Leave room for unrelated work already waiting on this shared server.
            while True:
                queue = client.get("/queue")
                if not queue.get("queue_running") and not queue.get("queue_pending"):
                    break
                atomic_json(output / "progress.json", dict(status="waiting_for_shared_queue", completed=completed, total=total))
                time.sleep(30)
            inputs = []
            for key in batch:
                with Image.open(output / "cache/input" / (key + ".png")) as image:
                    inputs.append(image.convert("RGB"))
            results, record = client.upscale(inputs, (width, height))
            record["keys"] = batch
            with (output / "jobs.jsonl").open("a", encoding="utf-8") as log:
                log.write(json.dumps(record) + "\n")
            for key, rgb in zip(batch, results):
                atomic_png(rgb, output / "cache/rgb" / (key + ".png"))
                finish_frames(output, plan, key, rgb)
            completed += len(batch)
            progress = dict(status="upscaling", completed=completed, total=total,
                            seconds=round(time.monotonic() - started, 1), last_prompt_id=record["prompt_id"])
            atomic_json(output / "progress.json", progress)
            print(f"ComfyUI {completed}/{total} unique RGB frames; elapsed {progress['seconds']} s", flush=True)
    missing = [key for key in plan["frames"] if not (output / "tiles" / (key + ".png")).is_file()]
    if missing:
        raise ValueError(f"Incomplete output: {len(missing)} frame files missing")
    profile = dict(format="h1-mission-texture-profile", version=1, complete=True,
                   render=plan["identity"]["render"], source_sha256=plan["identity"]["source_sha256"],
                   provenance=plan["identity"], counts=plan["counts"], resources=plan["resources"])
    atomic_json(output / "profile.json", profile)
    atomic_json(output / "progress.json", dict(status="complete", resources=len(profile["resources"]),
                                              frames=plan["counts"]["total_frames"], unique_frames=len(plan["frames"])))
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--assets", type=Path, default=ROOT.parent / "assets/mission")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument("--comfy-input", type=Path, help="Local ComfyUI input directory; avoids HTTP multipart temporary files")
    parser.add_argument("--engine", choices=["realesrgan", "seedvr2"], default="realesrgan")
    parser.add_argument("--model", help="Model filename; defaults to RealESRGAN x4plus or SeedVR2 7B INT8")
    parser.add_argument("--model-sha256", required=True)
    parser.add_argument("--vae-sha256", help="Required for SeedVR2; fingerprint of seedvr2_ema_vae_fp16.safetensors")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--width", type=int, default=2560)
    parser.add_argument("--height", type=int, default=1440)
    parser.add_argument("--batch-size", type=int, default=64)
    parser.add_argument("--max-batch-pixels", type=int, default=64000000)
    args = parser.parse_args()
    args.model = args.model or ("seedvr2_7b_int8_convrot.safetensors" if args.engine == "seedvr2"
                                else "RealESRGAN_x4plus.safetensors")
    if args.engine == "seedvr2" and not args.vae_sha256:
        parser.error("--engine seedvr2 requires --vae-sha256")
    if not 0 <= args.seed < 2 ** 64:
        parser.error("Seed must fit an unsigned 64-bit integer")
    if (not 1 <= args.width <= 8192 or not 1 <= args.height <= 8192 or args.batch_size < 1
            or args.width * args.height > 16777216):
        parser.error("Invalid render size or batch size")
    output = args.out.resolve()
    if output.is_relative_to(args.assets.resolve()):
        parser.error("Keep generated profiles outside original assets")
    plan = plan_assets(args.assets, output, args.width, args.height, args.model_sha256,
                       args.engine, args.seed, args.vae_sha256, args.model)
    if (output / "profile.json").exists():
        previous = json.loads((output / "profile.json").read_text(encoding="utf-8"))
        if previous.get("complete") and previous.get("provenance") == plan["identity"]:
            print(json.dumps(dict(status="already-complete", profile=str(output / "profile.json"))))
            return  # Preserve any deliberate per-frame edits made after inference finished.
    print(f"Planned {len(plan['resources'])} resources, {plan['counts']['total_frames']} frames, "
          f"{len(plan['jobs'])} unique RGB jobs", flush=True)
    client = (SeedVRClient(args.server, args.model, args.comfy_input, args.seed) if args.engine == "seedvr2"
              else ComfyClient(args.server, args.model, args.comfy_input))
    batch_size = 1 if args.engine == "seedvr2" else args.batch_size
    profile = run_plan(output, plan, client, batch_size, args.max_batch_pixels)
    print(json.dumps(dict(status="complete", resources=len(profile["resources"]), profile=str(output / "profile.json"))))


if __name__ == "__main__":
    main()
