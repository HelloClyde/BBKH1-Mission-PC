"""Run real SeedVR2 trials on selected original tiles, keeping alpha and exact 2K footprints."""
import argparse
import hashlib
import json
from pathlib import Path
import time

from PIL import Image

from mission_assets.comfy import padded_rgb, restore_alpha
from mission_assets.seedvr import SeedVRClient, neutral_rgb

ROOT = Path(__file__).resolve().parents[1]


def main():
    """Save original/result PNGs and actual ComfyUI job evidence for visual review."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--assets", type=Path, default=ROOT.parent / "assets/mission")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument("--comfy-input", type=Path)
    parser.add_argument("--id", type=int, action="append", dest="ids")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--model", default="seedvr2_7b_int8_convrot.safetensors")
    parser.add_argument("--alpha-background", choices=["gray", "nearest"], default="gray",
                        help="Neutral context for diffusion, or the legacy GAN edge-extension baseline")
    args = parser.parse_args()
    output = args.out.resolve()
    if output.is_relative_to(args.assets.resolve()):
        parser.error("Keep trial outputs outside original assets")
    output.mkdir(parents=True, exist_ok=True)
    manifest = json.loads((args.assets / "manifest.json").read_text(encoding="utf-8"))
    client = SeedVRClient(args.server, args.model, args.comfy_input, args.seed)
    records = []
    for resource_id in args.ids or [1, 3001, 65]:
        entry = next(item for item in manifest["entries"] if item["id"] == resource_id and item["type"] == 1)
        metadata = entry["image"]
        with Image.open(args.assets / entry["editable"]) as atlas:
            original = atlas.convert("RGBA").crop((0, 0, metadata["tile_width"], metadata["tile_height"]))
        target = (max(1, round(original.width * 2560 / 480)), max(1, round(original.height * 1440 / 272)))
        while client.get("/queue").get("queue_running") or client.get("/queue").get("queue_pending"):
            print("Waiting for the shared ComfyUI queue", flush=True)
            time.sleep(30)
        print(f"SeedVR2 {args.model}: resource {resource_id}, tile 0, {original.size} -> {target}", flush=True)
        if args.alpha_background == "gray":
            rgb = neutral_rgb(original)
        else:
            rgb = padded_rgb(original)
        results, record = client.upscale([rgb], target)
        enhanced = restore_alpha(results[0], original, target)
        assert enhanced.getchannel("A").tobytes() == original.getchannel("A").resize(target, Image.Resampling.LANCZOS).tobytes()
        if max(high - low for low, high in enhanced.convert("RGB").getextrema()) < 10:
            raise ValueError("SeedVR2 returned a flat/black image; preserve evidence and inspect the attention backend")
        original.save(output / f"{resource_id:05d}-source.png")
        path = output / f"{resource_id:05d}-seedvr2.png"
        enhanced.save(path)
        record.update(resource_id=resource_id, tile=0, model=args.model, seed=args.seed,
                      alpha_background=args.alpha_background,
                      original_rgba_sha256=hashlib.sha256(original.tobytes()).hexdigest(),
                      result_sha256=hashlib.sha256(path.read_bytes()).hexdigest(), alpha_matches=True)
        records.append(record)
        (output / "trials.json").write_text(json.dumps(records, indent=2) + "\n", encoding="utf-8")
        print(f"Saved {path}; {record['seconds']} s", flush=True)
    print(f"Completed {len(records)} trial tiles; this is not a full replacement asset set", flush=True)


if __name__ == "__main__":
    main()
