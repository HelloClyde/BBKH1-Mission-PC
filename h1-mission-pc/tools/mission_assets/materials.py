"""Project an AI-created continuous material into the game's fixed isometric tile geometry."""

import math

import numpy as np
from PIL import Image


def isometric_water(material, size):
    """Sample a periodic opaque surface; the diamond is geometry, not an old silhouette mask.

    Use a mip level suited to the projected area, then wrap bilinear sampling across
    opposite borders. A half-texel guard band covers rounding between adjacent cells.
    No texture details are procedurally invented, sharpened or color corrected here.
    """
    width, height = size
    resolution = max(2, round(math.sqrt(width * height / 2)))
    surface = np.asarray(
        material.convert("RGB").resize((resolution, resolution), Image.Resampling.LANCZOS),
        dtype=np.float32,
    )
    y, x = np.mgrid[:height, :width]
    u = (x + 0.5) / width + (y + 0.5) / height - 0.5
    v = -(x + 0.5) / width + (y + 0.5) / height + 0.5
    guard = 0.5 / width + 0.5 / height
    inside = (u >= -guard) & (u <= 1 + guard) & (v >= -guard) & (v <= 1 + guard)
    tx, ty = u * resolution - 0.5, v * resolution - 0.5
    ix, iy = np.floor(tx).astype(int), np.floor(ty).astype(int)
    fx, fy = (tx - ix)[:, :, None], (ty - iy)[:, :, None]
    rgb = (
        (1 - fx) * (1 - fy) * surface[iy % resolution, ix % resolution]
        + fx * (1 - fy) * surface[iy % resolution, (ix + 1) % resolution]
        + (1 - fx) * fy * surface[(iy + 1) % resolution, ix % resolution]
        + fx * fy * surface[(iy + 1) % resolution, (ix + 1) % resolution]
    )
    rgba = np.dstack((np.rint(rgb).clip(0, 255).astype(np.uint8), inside.astype(np.uint8) * 255))
    rgba[~inside] = 0
    return Image.fromarray(rgba)


def water_mosaic(tile, count=5):
    """Stamp the actual exported PNG repeatedly, exposing alpha gaps and visible cell boundaries."""
    width, height = tile.size
    canvas = Image.new("RGBA", (count * width, count * height), (16, 16, 16, 255))
    for row in range(count):
        for column in range(count):
            x = round((column - row + count - 1) * width / 2)
            y = round((column + row) * height / 2)
            canvas.alpha_composite(tile, (x, y))
    return canvas.convert("RGB")
