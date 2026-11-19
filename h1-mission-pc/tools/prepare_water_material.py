"""Project a GPT Image water master and make a selective, source-preserving texture profile."""

import argparse
import hashlib
import json
from pathlib import Path

import numpy as np
from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.materials import isometric_water, water_mosaic


def normalized_pixels(image):
    """Ignore invisible RGB while identifying exact copies of the original water tile."""
    pixels = np.array(image.convert("RGBA"))
    pixels[pixels[:, :, 3] == 0, :3] = 0
    return pixels.tobytes()


def prepare(assets, material, mapping, output, render):
    """Replace only verified duplicates; all other tiles retain their original source artwork."""
    assets, output = Path(assets), Path(output)
    manifest_path = assets / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    entries = {entry["id"]: entry for entry in manifest["entries"] if entry["type"] == 1}
    definition = json.loads(Path(mapping).read_text(encoding="utf-8"))
    width = max(2, round(64 * render[0] / 480))
    height = max(2, round(32 * render[1] / 272))
    with Image.open(material) as master:
        tile = isometric_water(master, (width, height))
    output.mkdir(parents=True, exist_ok=True)
    atomic_png(tile, output / "water.png")
    atomic_png(water_mosaic(tile), output / "mosaic.png")
    fingerprint = hashlib.sha256(manifest_path.read_bytes())
    for entry in manifest["entries"]:
        if entry["type"] == 1:
            fingerprint.update(hashlib.sha256((assets / entry["editable"]).read_bytes()).digest())
    grouped = {}
    for identifier, index in definition["uses"]:
        grouped.setdefault(identifier, []).append(index)
    resources, retained = [], 0
    for identifier, indices in grouped.items():
        entry = entries[identifier]
        meta = entry["image"]
        if (meta["tile_width"], meta["tile_height"]) != (64, 32):
            raise ValueError("Water duplicate has different logical geometry")
        columns, rows = meta["width"] // 64, meta["height"] // 32
        with Image.open(assets / entry["editable"]) as atlas:
            if atlas.size != (meta["width"], meta["height"]):
                raise ValueError("Source atlas changed size; revalidate the water mapping")
            for index in indices:
                x, y = index % columns * 64, index // columns * 32
                frame = atlas.crop((x, y, x + 64, y + 32))
                if (
                    hashlib.sha256(normalized_pixels(frame)).hexdigest()
                    != definition["source_rgba_sha256"]
                ):
                    raise ValueError(f"Source water changed: {identifier}/{index}")
        tiles = [
            "water.png" if index in indices else dict(original_frame=index)
            for index in range(columns * rows)
        ]
        resources.append(
            dict(id=identifier, columns=columns, rows=rows, width=width, height=height, tiles=tiles)
        )
        retained += columns * rows - len(indices)
    profile = dict(
        format="h1-mission-texture-profile",
        version=1,
        complete=True,
        render=list(render),
        source_sha256=fingerprint.hexdigest(),
        provenance=dict(
            method="GPT Image material with periodic UV projection",
            master_sha256=hashlib.sha256(Path(material).read_bytes()).hexdigest(),
            source_mask_reapplied=False,
            full_game_hd=False,
            unchanged_tiles="nearest sampling of original RGBA; not AI enhanced",
        ),
        counts=dict(
            replaced_water_tiles=sum(map(len, grouped.values())),
            unchanged_original_frames=retained,
            texture_resources=len(resources),
        ),
        resources=resources,
    )
    atomic_json(output / "profile.json", profile)
    return profile


def main():
    """Keep the generated master separate from original assets and configurable output density."""
    root = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--assets", type=Path, default=root / "assets/mission")
    parser.add_argument(
        "--material", type=Path, default=root / "assets/materials/water/gpt-water-master.png"
    )
    parser.add_argument(
        "--mapping", type=Path, default=root / "assets/materials/water/source-mapping.json"
    )
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--width", type=int, default=2560)
    parser.add_argument("--height", type=int, default=1440)
    args = parser.parse_args()
    if args.out.resolve().is_relative_to(args.assets.resolve()):
        parser.error("Keep generated material profiles outside original assets")
    if not (480 <= args.width <= 8192 and 272 <= args.height <= 8192):
        parser.error("Use an upscale target within 480..8192 by 272..8192")
    report = prepare(args.assets, args.material, args.mapping, args.out, (args.width, args.height))
    print(json.dumps(report["counts"], ensure_ascii=False), flush=True)


if __name__ == "__main__":
    main()
