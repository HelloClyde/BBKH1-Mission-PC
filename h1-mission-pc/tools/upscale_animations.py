"""Generate reviewable actor animation candidates with temporal SeedVR and a new BiRefNet matte."""

import argparse
from pathlib import Path

from mission_assets.actor_sequences import actor_layouts, restore_direction
from mission_assets.comfy_batch import IndependentBatchClient, atomic_json


def main():
    """Plan every runtime actor; run selected ordered direction sheets resumably."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--assets", type=Path, default=Path(__file__).resolve().parents[2] / "assets/mission"
    )
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--comfy-input", type=Path)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument("--phase", choices=["plan", "run"], default="plan")
    parser.add_argument("--resources", nargs="+", type=int)
    parser.add_argument("--priority", nargs="+", type=int,
                        help="Restore these selected actors first, then shorter direction sets")
    parser.add_argument("--directions", nargs="+", type=int)
    parser.add_argument("--width", type=int, default=2560)
    parser.add_argument("--height", type=int, default=1440)
    parser.add_argument("--hold", type=int, default=4)
    args = parser.parse_args()
    if args.out.resolve().is_relative_to(args.assets.resolve()):
        parser.error("Keep candidates outside original assets")
    if min(args.width, args.height) < 32 or not 1 <= args.hold <= 8:
        parser.error("Use positive render dimensions >=32 and 1..8 held context frames")
    layouts = actor_layouts(args.assets)
    if args.resources:
        known = {layout["image_id"] for layout in layouts}
        if set(args.resources) - known:
            parser.error(f"No runtime actor layout for {sorted(set(args.resources)-known)}")
        layouts = [layout for layout in layouts if layout["image_id"] in args.resources]
    if args.priority:
        selected = {layout["image_id"] for layout in layouts}
        if set(args.priority) - selected:
            parser.error("Priority actors must be part of the selected resources")
        priority = {resource_id: index for index, resource_id in enumerate(args.priority)}
        layouts.sort(key=lambda layout: (priority.get(layout['image_id'], len(priority)),
                                         layout['rows'], layout['image_id']))
    args.out.mkdir(parents=True, exist_ok=True)
    plan = dict(
        format="h1-actor-temporal-plan",
        version=1,
        render=[args.width, args.height],
        hold=args.hold,
        layouts=layouts,
        complete=False,
        note="Context frames are discarded; game IDs, pose count, anchors and timing stay unchanged.",
    )
    atomic_json(args.out / "actors.json", plan)
    print(
        f"Runtime plan: {len(layouts)} actors, {sum(x['rows'] for x in layouts)} direction sheets",
        flush=True,
    )
    if args.phase == "plan":
        return
    if not args.comfy_input:
        parser.error("--comfy-input is required for model execution")
    client = IndependentBatchClient(args.comfy_input, args.server)
    reports = []
    for layout in layouts:
        directions = args.directions if args.directions is not None else range(layout["rows"])
        if any(not 0 <= direction < layout["rows"] for direction in directions):
            parser.error(f"Invalid direction for actor {layout['image_id']}")
        for direction in directions:
            print(f"Restore actor {layout['image_id']} / direction {direction}", flush=True)
            report = restore_direction(
                args.assets,
                args.out,
                layout,
                direction,
                (args.width, args.height),
                client,
                args.hold,
            )
            reports.append(report)
            atomic_json(
                args.out / "progress.json",
                dict(
                    status="visual-review-required",
                    complete=False,
                    completed_direction_jobs=len(reports),
                    reports=reports,
                ),
            )
            print(
                f"Candidate {len(reports)}: {report['original_frames']} poses; review required",
                flush=True,
            )


if __name__ == "__main__":
    main()
