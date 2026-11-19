"""Build a resumable QHD profile: SeedVR for opaque stills; SeedVR then native Qwen RGBA for cutouts."""

import argparse
import json
from pathlib import Path

from mission_assets.comfy_batch import IndependentBatchClient
from mission_assets.hybrid import finalize, preserve_shapes, qwen_phase, seed_phase
from mission_assets.hybrid_plan import plan_assets


def main():
    """Keep phases explicit so long GPU runs can resume without regenerating accepted files."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--assets", type=Path, default=Path(__file__).resolve().parents[2] / "assets/mission"
    )
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--comfy-input", type=Path, required=True)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument(
        "--phase", choices=["plan", "shape", "seedvr", "qwen", "finish", "all"], default="all"
    )
    parser.add_argument("--width", type=int, default=2560)
    parser.add_argument("--height", type=int, default=1440)
    parser.add_argument("--batch-size", type=int, default=16)
    args = parser.parse_args()
    output = args.out.resolve()
    if output.is_relative_to(args.assets.resolve()):
        parser.error("Generated files must remain outside original assets")
    if args.width < 480 or args.height < 272 or not 1 <= args.batch_size <= 32:
        parser.error("Use an upscale resolution and 1..32 independent stills per batch")
    output.mkdir(parents=True, exist_ok=True)
    plan_path = output / "plan.json"
    plan = (
        json.loads(plan_path.read_text(encoding="utf-8"))
        if plan_path.exists()
        else plan_assets(args.assets, output, (args.width, args.height))
    )
    if plan["identity"]["render"] != [args.width, args.height]:
        parser.error("This output already belongs to a different resolution")
    client = IndependentBatchClient(args.comfy_input, args.server)
    if args.phase in ("shape", "all"):
        print("Preserved shape frames:", preserve_shapes(output, plan), flush=True)
    if args.phase in ("seedvr", "all"):
        seed_phase(output, plan, client, args.batch_size)
    if args.phase in ("qwen", "all"):
        qwen_phase(output, plan, client, args.batch_size)
    if args.phase in ("finish", "all"):
        finalize(output, plan)


if __name__ == "__main__":
    main()
