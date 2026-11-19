"""Restore one actor/action/direction clip using stable geometry and cyclic temporal context."""

import math

import numpy as np

from PIL import Image

from .seedvr import neutral_rgb


def shared_placement(frames, target):
    """Keep one padded rectangle and one original anchor across all frames of a clip."""
    boxes = [frame.getchannel("A").getbbox() for frame in frames]
    boxes = [box for box in boxes if box is not None]
    if not boxes:
        raise ValueError("An entirely empty animation does not need inference")
    width, height = frames[0].size
    left = max(0, min(box[0] for box in boxes) - 8)
    top = max(0, min(box[1] for box in boxes) - 8)
    right = min(width, max(box[2] for box in boxes) + 8)
    bottom = min(height, max(box[3] for box in boxes) + 8)
    right = left + math.ceil((right - left) / 8) * 8
    bottom = top + math.ceil((bottom - top) / 8) * 8
    logical = (left, top, right, bottom)
    physical = tuple(
        round(value * target[axis % 2] / (width, height)[axis % 2])
        for axis, value in enumerate(logical)
    )
    return logical, physical


def cyclic_context(cycle, minimum=17):
    """Supply complete loop context, retain holds/reversals, and meet SeedVR's 4n+1 rule."""
    if not cycle:
        raise ValueError("An animation cycle must contain frames")
    repeats = max(2, math.ceil((minimum - 1) / len(cycle)))
    while (repeats * len(cycle)) % 4:
        repeats += 1
    sequence = list(cycle) * repeats + [cycle[0]]
    start = (repeats // 2) * len(cycle)
    chosen = {frame: start + cycle.index(frame) for frame in dict.fromkeys(cycle)}
    return sequence, chosen


def clip_inputs(frames, target, cycle):
    """Composite RGB once and crop every ordered source frame using the shared rectangle."""
    logical, physical = shared_placement(frames, target)
    sequence, chosen = cyclic_context(cycle)
    images = [neutral_rgb(frames[index].crop(logical)) for index in sequence]
    size = (physical[2] - physical[0], physical[3] - physical[1])
    return (
        images,
        size,
        chosen,
        dict(
            logical=logical,
            physical=physical,
            sequence=sequence,
            selected=chosen,
            target=list(target),
        ),
    )


def held_context(cycle, hold=4, loop=False):
    """Expand sparse poses for the video VAE, retaining only the middle of each pose hold.

    Context frames never become new game frames. Constant ends are appropriate for an
    action sheet containing several moves; true loops receive their neighboring poses.
    """
    if not cycle or not 1 <= hold <= 8:
        raise ValueError("Use a nonempty sequence and 1..8 context frames per pose")
    first, last = cycle[0], cycle[-1]
    sequence = [last if loop else first] * hold
    chosen = {}
    for index in cycle:
        chosen.setdefault(index, len(sequence) + hold // 2)
        sequence.extend([index] * hold)
    sequence.extend([first if loop else last] * hold)
    while len(sequence) % 4 != 1:
        sequence.append(sequence[-1])
    return sequence, chosen


def inferred_cutout(rgb, alpha, background=127):
    """Remove known neutral-background contamination using only the newly inferred alpha.

    BiRefNet predicts a matte, not foreground color. Unmixing prevents gray fringes
    when that matte is later composited over white or black. Opaque RGB stays exact.
    """
    values = np.asarray(rgb.convert("RGB"), dtype=np.float32)
    matte = np.asarray(alpha, dtype=np.float32) / 255
    foreground = (values - (1 - matte[:, :, None]) * background) / np.maximum(
        matte[:, :, None], 1 / 255
    )
    pixels = np.dstack((np.clip(np.rint(foreground), 0, 255).astype(np.uint8), np.array(alpha)))
    pixels[pixels[:, :, 3] == 0, :3] = 0
    return Image.fromarray(pixels)


def place_cutout(cutout, target, physical):
    """Return a fixed-size game tile without clipping to any original silhouette."""
    tile = Image.new("RGBA", tuple(target))
    tile.paste(cutout.convert("RGBA"), tuple(physical[:2]))
    return tile
