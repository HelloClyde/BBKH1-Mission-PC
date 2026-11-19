"""List, compare and explicitly accept or preserve original RGBA for flagged model outputs."""

import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path

from PIL import Image, ImageDraw

from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png


def comparison(root, key, frame, destination):
    """Show equal-size canvases over neutral gray; never modify the native master."""
    candidate = root / "review" / (key + ".png")
    if not candidate.exists():
        candidate = root / "tiles" / (key + ".png")
    with Image.open(root / "source" / (key + ".png")) as source:
        before = source.convert("RGBA").resize(frame["size"], Image.Resampling.NEAREST)
    with Image.open(candidate) as generated:
        after = generated.convert("RGBA")
    width, height = before.size
    scale = min(1, 1600 / width, 1800 / height)
    size = (max(1, round(width * scale)), max(1, round(height * scale)))
    sheet = Image.new("RGB", (size[0] * 2, size[1] + 30), (96, 96, 96))
    for column, image in enumerate((before, after)):
        image = image.resize(size, Image.Resampling.LANCZOS)
        sheet.paste(image, (column * size[0], 0), image)
    draw = ImageDraw.Draw(sheet)
    draw.text((5, size[1] + 5), "original at physical density", fill="white")
    draw.text((size[0] + 5, size[1] + 5), "generated candidate", fill="white")
    destination.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(destination)


def resolve(root, key, frame, note, fallback=False):
    """Record a visual decision and retain the model master for later editing."""
    qa_path = root / "qa" / (key + ".json")
    qa = json.loads(qa_path.read_text(encoding="utf-8"))
    if fallback:
        with Image.open(root / "source" / (key + ".png")) as source:
            tile = source.convert("RGBA").resize(frame["size"], Image.Resampling.LANCZOS)
        method = "original-rgba-joint-resampling"
    else:
        candidate = root / "review" / (key + ".png")
        if not candidate.exists():
            candidate = root / "tiles" / (key + ".png")
        with Image.open(candidate) as image:
            alpha_valid = (
                image.mode == "RGBA"
                and image.getchannel("A").getextrema()[0] < 255
                and image.getchannel("A").getextrema()[1] > 0
            )
            tile = image.convert("RGBA")
        if not alpha_valid:
            raise ValueError(
                "Invalid native alpha needs editing or explicit original-RGBA preservation"
            )
        method = "accepted-rgba-candidate"
    if tile.size != tuple(frame["size"]):
        raise ValueError("Edited candidate must retain its physical tile dimensions")
    destination = root / "tiles" / (key + ".png")
    atomic_png(tile, destination)
    qa.update(
        needs_review=False,
        visual_review=dict(
            method=method,
            note=note,
            time=datetime.now(timezone.utc).isoformat(),
            final_png_sha256=hashlib.sha256(destination.read_bytes()).hexdigest(),
        ),
    )
    atomic_json(qa_path, qa)


def main():
    """Require a key and reason for accepting a candidate or preserving original material."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, required=True)
    parser.add_argument("--key")
    parser.add_argument("--compare", type=Path)
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--accept", action="store_true")
    action.add_argument("--preserve-original", action="store_true")
    parser.add_argument("--note")
    args = parser.parse_args()
    root = args.root.resolve()
    plan = json.loads((root / "plan.json").read_text(encoding="utf-8"))
    if not args.key:
        flagged = []
        for path in sorted((root / "qa").glob("*.json")):
            qa = json.loads(path.read_text(encoding="utf-8"))
            if qa.get("needs_review"):
                flagged.append(dict(key=path.stem, frames=plan["frames"][path.stem]["uses"], **qa))
        print(json.dumps(flagged, ensure_ascii=False, indent=2))
        return
    if args.key not in plan["frames"]:
        parser.error("Unknown frame key")
    frame = plan["frames"][args.key]
    if args.compare:
        comparison(root, args.key, frame, args.compare)
    if args.accept or args.preserve_original:
        if not args.note or len(args.note.strip()) < 8:
            parser.error("Provide a concrete --note describing the visual review")
        resolve(root, args.key, frame, args.note, args.preserve_original)


if __name__ == "__main__":
    main()
