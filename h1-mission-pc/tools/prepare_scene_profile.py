"""Build the static-scene playtest profile from a completed SeedVR cache.

Actor animations deliberately stay outside this profile: they require ordered,
shared-context restoration across all directions before integration.
"""

import argparse
from collections import Counter, defaultdict
import hashlib
import io
import json
from pathlib import Path

import numpy as np
from PIL import Image

from mission_assets.comfy_batch import IndependentBatchClient, atomic_json
from mission_assets.hybrid import batches, placement
from mission_assets.hybrid_plan import atomic_png
from mission_assets.temporal import inferred_cutout, place_cutout


def cached_method(cache, key, frame):
    """Describe reused artwork without calling a resized source an AI restoration."""
    qa_path = cache / "qa" / (key + ".json")
    qa = json.loads(qa_path.read_text(encoding="utf-8")) if qa_path.exists() else {}
    review = qa.get("visual_review", {}).get("method")
    if review:
        return review
    return {"shape": "original-shape-resampling", "glow_preserve": "original-glow-preserved",
            "seedvr": "SeedVR-opaque-RGB"}.get(frame["engine"], "reviewed-native-RGBA-cache")


def prepare(cache, output, client, batch_size=12):
    """Resume static matting and publish only a fully populated, editable profile."""
    plan = json.loads((cache / "plan.json").read_text(encoding="utf-8"))
    resources = [r for r in plan["resources"]
                 if (r["id"] < 3000 or 8000 <= r["id"] < 9000) and r["id"] != 17]
    keys = {Path(t).stem for r in resources for t in r["tiles"] if isinstance(t, str)}
    output.mkdir(parents=True, exist_ok=True)
    state_path = output / "sources.json"
    state = json.loads(state_path.read_text(encoding="utf-8")) if state_path.exists() else {}
    identity = plan["identity"]
    identity_path = output / "source-identity.json"
    if identity_path.exists():
        if json.loads(identity_path.read_text(encoding="utf-8")) != identity:
            raise ValueError("Output belongs to a different source plan or resolution")
    atomic_json(identity_path, identity)
    groups = defaultdict(list)
    for key in sorted(keys):
        frame = plan["frames"][key]
        destination = output / "tiles" / (key + ".png")
        if destination.exists():
            if key not in state:
                raise ValueError(f"Untracked output tile: {key}")
            if state[key]["method"] == "existing-reviewed-or-opaque-cache":
                state[key]["method"] = cached_method(cache, key, frame)
            continue
        cached = cache / "tiles" / (key + ".png")
        qa_path = cache / "qa" / (key + ".json")
        qa = json.loads(qa_path.read_text(encoding="utf-8")) if qa_path.exists() else {}
        accepted = cached.exists() and (frame["engine"] in ("shape", "glow_preserve", "seedvr")
                                        or not qa.get("needs_review", True))
        if accepted:
            with Image.open(cached) as image:
                atomic_png(image.convert("RGBA"), destination)
            state[key] = {"method": cached_method(cache, key, frame)}
        elif all(resource_id < 101 for resource_id, _ in frame["uses"]):
            # Segmentation removes letters and thin UI borders. Preserve them jointly.
            with Image.open(cache / "source" / (key + ".png")) as image:
                atomic_png(image.convert("RGBA").resize(frame["size"], Image.Resampling.LANCZOS),
                           destination)
            state[key] = {"method": "original-UI-preserved"}
        else:
            with Image.open(cache / "seedvr" / (key + ".png")) as image:
                groups[image.size].append(key)
    atomic_json(state_path, state)
    total, done = sum(map(len, groups.values())), 0
    print(f"Scene: {len(resources)} resources, {len(keys)} unique frames, {total} new mattes", flush=True)
    for size, group in batches(groups, batch_size, 2_500_000):
        images = []
        for key in group:
            with Image.open(cache / "seedvr" / (key + ".png")) as image:
                images.append(image.convert("RGB"))
        batch_id = hashlib.sha256("".join(group).encode()).hexdigest()
        pngs, record = client.run("birefnet", images, size, output / "jobs" / (batch_id + ".json"))
        for key, image, png in zip(group, images, pngs):
            frame = plan["frames"][key]
            alpha = Image.open(io.BytesIO(png)).getchannel("A")
            cutout = np.array(inferred_cutout(image, alpha))
            cutout[cutout[:, :, 3] <= 2] = 0
            tile = place_cutout(Image.fromarray(cutout), frame["size"], placement(frame)[1])
            mask = np.array(tile.getchannel("A")) > 16
            with Image.open(cache / "source" / (key + ".png")) as original_image:
                original = original_image.convert("RGBA")
            source_mask = np.array(original.getchannel("A").resize(frame["size"],
                                   Image.Resampling.NEAREST)) > 16
            iou = float(np.logical_and(mask, source_mask).sum() /
                        max(1, np.logical_or(mask, source_mask).sum()))
            ratio = float(mask.sum() / max(1, source_mask.sum()))
            method = "SeedVR RGB + new BiRefNet alpha"
            if iou < .7 or not .65 < ratio < 1.5:
                tile = original.resize(frame["size"], Image.Resampling.LANCZOS)
                method = "original-RGBA-fallback-rejected-matte"
            atomic_png(tile, output / "tiles" / (key + ".png"))
            state[key] = dict(method=method, iou=iou, area_ratio=ratio,
                              prompt_id=record["prompt_id"])
        done += len(group)
        atomic_json(state_path, state)
        print(f"Static mattes {done}/{total}", flush=True)
    # Validate reused files too, without submitting another GPU job.
    for key in keys:
        with Image.open(output / "tiles" / (key + ".png")) as image:
            if image.size != tuple(plan["frames"][key]["size"]) or image.mode != "RGBA":
                raise ValueError(f"Invalid profile tile: {key}")
    profile = dict(format="h1-mission-texture-profile", version=1, complete=True,
                   render=identity["render"], source_sha256=identity["source_sha256"],
                   resources=resources,
                   provenance=dict(scope="Menu, maps and static scenery; actor animations excluded",
                                   review_status="playtest-candidate", sources="sources.json",
                                   identity="source-identity.json", source_mask_reapplied=False),
                   counts=dict(resources=len(resources), unique_frames=len(keys),
                               methods=dict(Counter(state[key]["method"] for key in keys))))
    atomic_json(output / "profile.json", profile)
    return profile


def main():
    """Keep source cache, output and the shared ComfyUI location explicit."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True, help="SeedVR plan/source/seedvr/tiles cache")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--comfy-input", type=Path, required=True)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument("--batch-size", type=int, default=12)
    args = parser.parse_args()
    cache, output = args.cache.resolve(), args.out.resolve()
    if output == cache or output.is_relative_to(cache) or not 1 <= args.batch_size <= 32:
        parser.error("Use a separate output directory and batch size 1..32")
    result = prepare(cache, output, IndependentBatchClient(args.comfy_input, args.server), args.batch_size)
    print(json.dumps(result["counts"], ensure_ascii=False), flush=True)


if __name__ == "__main__":
    main()
