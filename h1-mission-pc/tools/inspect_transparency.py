"""Inspect native RGBA on contrasting backgrounds without modifying the original PNG."""
import argparse
import hashlib
import json
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageOps


def checker(size):
    """Build a display background; it never becomes part of the native asset."""
    y, x = np.indices((size[1], size[0]))
    values = np.where((x // 24 + y // 24) % 2, 192, 240).astype(np.uint8)
    return Image.fromarray(np.repeat(values[:, :, None], 3, axis=2), "RGB").convert("RGBA")


def composite(foreground, background):
    """Composite straight-alpha PNG pixels over an opaque inspection surface."""
    result = background.copy().convert("RGBA")
    result.alpha_composite(foreground)
    return result.convert("RGB")


def main():
    """Export full-canvas checks and a separate cropped comparison, retaining native bytes."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, required=True)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--against", type=Path, help="Previous SeedVR copied-alpha result")
    parser.add_argument("--against-label", default="SeedVR2 + old alpha")
    parser.add_argument("--background", type=Path, required=True, help="Existing game screenshot for a labeled composite")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--label", default="Qwen Image 2.1 native RGBA")
    args = parser.parse_args()
    native_bytes = args.image.read_bytes()
    with Image.open(args.image) as opened:
        if opened.mode != "RGBA":
            parser.error("Image has no native RGBA channels")
        image = opened.copy()
    with Image.open(args.source) as opened:
        source = opened.convert("RGBA").resize(image.size, Image.Resampling.LANCZOS)
    args.out.mkdir(parents=True, exist_ok=True)
    alpha = np.asarray(image.getchannel("A"))
    old = np.asarray(source.getchannel("A"))
    current_mask, old_mask = alpha >= 128, old >= 128
    report = dict(png_sha256=hashlib.sha256(native_bytes).hexdigest(), mode="RGBA", size=list(image.size),
                  alpha_min=int(alpha.min()), alpha_max=int(alpha.max()),
                  transparent_pixels=int((alpha == 0).sum()), opaque_pixels=int((alpha == 255).sum()),
                  partial_alpha_pixels=int(((alpha > 0) & (alpha < 255)).sum()),
                  resized_source_alpha_diff_pixels=int((alpha != old).sum()),
                  silhouette_iou=float((current_mask & old_mask).sum() / max(1, (current_mask | old_mask).sum())))
    game = Image.open(args.background).convert("RGBA")
    game = game.crop((0, 0, min(game.size), min(game.size)))
    game = game.resize(image.size, Image.Resampling.LANCZOS)
    backgrounds = [Image.new("RGBA", image.size, "black"), Image.new("RGBA", image.size, "white"), checker(image.size), game]
    font = ImageFont.truetype("C:/Windows/Fonts/arial.ttf", 22) if Path("C:/Windows/Fonts/arial.ttf").exists() else ImageFont.load_default()
    width, height = image.size
    panel = Image.new("RGB", (width * 2, (height + 42) * 2), (40, 40, 40))
    draw = ImageDraw.Draw(panel)
    labels = ["Black background", "White background", "Checkerboard display", "Game background composite (not a runtime capture)"]
    for index, (background, label) in enumerate(zip(backgrounds, labels)):
        x, y = index % 2 * width, index // 2 * (height + 42)
        panel.paste(composite(image, background), (x, y + 42))
        draw.text((x + 12, y + 8), label, fill="white", font=font)
    panel.save(args.out / "native-alpha-background-checks.png")
    Image.fromarray(alpha, "L").save(args.out / "native-alpha.png")
    union = Image.fromarray(((current_mask | old_mask) * 255).astype(np.uint8))
    bounds = union.getbbox()
    if not bounds:
        raise ValueError("No visible foreground")
    left, top, right, bottom = bounds
    margin = max(12, (bottom - top) // 12)
    bounds = max(0, left-margin), max(0, top-margin), min(width, right+margin), min(height, bottom+margin)
    images = [(source, "Original + Lanczos")]
    if args.against:
        with Image.open(args.against) as opened:
            images.append((opened.convert("RGBA").resize(image.size, Image.Resampling.LANCZOS), args.against_label))
    images.append((image, args.label))
    comparison = Image.new("RGB", (512 * len(images), 682), (40, 40, 40))
    draw = ImageDraw.Draw(comparison)
    for index, (foreground, label) in enumerate(images):
        crop = composite(foreground, checker(image.size)).crop(bounds)
        crop = ImageOps.contain(crop, (512, 640), Image.Resampling.LANCZOS)
        comparison.paste(crop, (index*512+(512-crop.width)//2, 42+(640-crop.height)//2))
        draw.text((index*512+8, 8), label, fill="white", font=font)
    comparison.save(args.out / "native-rgba-comparison.png")
    assert args.image.read_bytes() == native_bytes, "Inspection modified the native asset"
    (args.out / "alpha-inspection.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(report))


if __name__ == "__main__":
    main()
