"""Preserve original menu artwork and restore ground with the established SeedVR graph."""

from collections import deque

import numpy as np
from PIL import Image

from .temporal import inferred_cutout


def edge_connected(neutral):
    """Find only selected pixels connected to the rectangular inference boundary."""
    height, width = neutral.shape
    seen = np.zeros((height, width), dtype=bool)
    pending = deque()
    for x in range(width):
        for y in (0, height - 1):
            if neutral[y, x]: pending.append((x, y)); seen[y, x] = True
    for y in range(1, height - 1):
        for x in (0, width - 1):
            if neutral[y, x]: pending.append((x, y)); seen[y, x] = True
    while pending:
        x, y = pending.popleft()
        for xx, yy in ((x-1, y), (x+1, y), (x, y-1), (x, y+1)):
            if 0 <= xx < width and 0 <= yy < height and neutral[yy, xx] and not seen[yy, xx]:
                seen[yy, xx] = True
                pending.append((xx, yy))
    return seen


def menu_cutout(rgb, background=127):
    """Remove neutral padding from new RGB without erasing enclosed gray metal or filigree."""
    pixels = np.array(rgb.convert('RGB'), dtype=np.int16)
    distance = np.abs(pixels - background).max(axis=2)
    neutral = (distance < 28) & ((pixels.max(axis=2) - pixels.min(axis=2)) < 20)
    alpha = Image.fromarray((~edge_connected(neutral)).astype('uint8') * 255)
    return inferred_cutout(rgb, alpha, background)


def retain_white_trails(rgb, inferred_alpha, background=127):
    """Retain an actor's white sword trails that general object segmentation discarded.

    Infer the extra alpha from restored RGB against its known neutral background.
    Edge-connected VAE padding artifacts are excluded; the source mask is never read.
    """
    pixels = np.array(rgb.convert('RGB'), dtype=float)
    luminance = pixels.mean(axis=2)
    white = (luminance > background + 16) & ((pixels.max(axis=2) - pixels.min(axis=2)) < 48)
    white &= ~edge_connected(white)
    extra = np.where(white, (luminance-background) * 255 / (255-background), 0)
    alpha = np.maximum(np.array(inferred_alpha), np.rint(extra).clip(0,255).astype('uint8'))
    return inferred_cutout(rgb, Image.fromarray(alpha), background)
