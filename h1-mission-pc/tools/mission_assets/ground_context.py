"""Compose real staggered-map neighbors and export fixed-geometry terrain frames."""
from collections import defaultdict
from pathlib import Path
import struct

import cv2
import numpy as np
from PIL import Image

from .materials import isometric_water


def map_cells(raw, tile_count):
    """Read the original map header and exactly the even-row/parity cells drawn by C."""
    if len(raw) < 36:
        raise ValueError('Map header is truncated')
    image_id, columns, rows = struct.unpack_from('<H2xHH', raw, 2)
    if not columns or not rows or len(raw) < 36 + columns * rows * 4:
        raise ValueError('Map cell records are truncated')
    cells = []
    for row in range(0, rows, 2):
        for column in range((row // 2) % 2, columns, 2):
            slot = struct.unpack_from('<H', raw, 36 + (row * columns + column) * 4)[0] & 0x7fff
            if slot >= tile_count:
                raise ValueError('Map tile index outside the original image grid')
            cells.append(dict(slot=slot, x=column * 32, y=row * 8))
    return image_id, columns, rows, cells


def clean_source_tile(atlas, slot):
    """Apply the original magenta color key before composing a true map neighborhood."""
    x, y = slot % 10 * 64, slot // 10 * 32
    pixels = np.array(atlas.crop((x, y, x + 64, y + 32)).convert('RGBA'))
    pixels[np.all(pixels[:, :, :3] == [255, 0, 255], axis=2)] = 0
    return Image.fromarray(pixels)


def compose_ground(atlas, columns, rows, cells):
    """Build continuous original RGB from real map positions, not atlas contact-sheet order."""
    tiles = {}
    result = Image.new('RGBA', (columns * 32 + 32, rows * 8 + 32))
    for cell in cells:
        slot = cell['slot']
        if slot not in tiles:
            tiles[slot] = clean_source_tile(atlas, slot)
        result.alpha_composite(tiles[slot], (cell['x'], cell['y']))
    return result


def context_plan(cells, resource, targets, canvas_size, patch_size=(360, 192)):
    """Greedily cover unique frames while keeping each selected diamond inside a context margin."""
    positions = defaultdict(list)
    for cell in cells:
        tile = resource['tiles'][cell['slot']]
        if isinstance(tile, str) and Path(tile).stem in targets:
            positions[Path(tile).stem].append(cell)
    missing = targets - positions.keys()
    if missing:
        raise ValueError(f'{len(missing)} requested terrain frames have no actual map occurrence')
    width, height = patch_size
    candidates = [(1120, 512)]
    for y in range(0, max(1, canvas_size[1] - height + 1), 64):
        for x in range(0, max(1, canvas_size[0] - width + 1), 128):
            candidates.append((x, y))
    # Add edge-centered contexts so rare boundary transitions are not silently skipped.
    for occurrences in positions.values():
        cell = occurrences[0]
        candidates.append((max(-64, min(canvas_size[0] - width + 64, cell['x'] - 144)),
                           max(-64, min(canvas_size[1] - height + 64, cell['y'] - 80))))
    choices = []
    for x, y in dict.fromkeys(candidates):
        covered = {}
        for key, occurrences in positions.items():
            legal = [c for c in occurrences if x + 8 <= c['x'] and c['x'] + 64 <= x + width - 8
                     and y + 8 <= c['y'] and c['y'] + 32 <= y + height - 8]
            if legal:
                covered[key] = max(legal, key=lambda c: min(c['x']-x, x+width-c['x']-64,
                                                          c['y']-y, y+height-c['y']-32))
        if covered:
            choices.append((x, y, covered))
    remaining, result = set(targets), []
    while remaining:
        x, y, covered = max(choices, key=lambda item: len(remaining & item[2].keys()))
        keys = sorted(remaining & covered.keys())
        if not keys:
            raise ValueError(f'No safe continuous context for {len(remaining)} remaining terrain frames')
        result.append(dict(x=x, y=y, width=width, height=height,
                           frames={key: covered[key] for key in keys}))
        remaining.difference_update(keys)
    return result


def context_image(canvas, context):
    """Extend only off-map padding from existing edge colors; retain all actual map pixels."""
    rgba = np.asarray(canvas.convert('RGBA'))
    visible = rgba[:, :, 3] > 0
    _, labels = cv2.distanceTransformWithLabels((~visible).astype(np.uint8), cv2.DIST_L2, 5,
                                               labelType=cv2.DIST_LABEL_PIXEL)
    rgb = rgba[:, :, :3][visible][labels-1]
    rgb = np.pad(rgb, ((64,64),(64,64),(0,0)), mode='reflect')
    x,y=context['x']+64,context['y']+64
    return Image.fromarray(rgb[y:y+context['height'],x:x+context['width']])


def match_ground_color(candidate, reference, full_luminance=False):
    """Transfer original low-frequency Lab color while retaining restored high-frequency detail."""
    source = cv2.cvtColor(np.asarray(candidate.convert('RGB'), dtype=np.float32) / 255, cv2.COLOR_RGB2LAB)
    target = cv2.cvtColor(np.asarray(reference.convert('RGB').resize(candidate.size, Image.Resampling.LANCZOS), dtype=np.float32) / 255, cv2.COLOR_RGB2LAB)
    source_low = cv2.GaussianBlur(source, (0, 0), 12)
    target_low = cv2.GaussianBlur(target, (0, 0), 12)
    output = source.copy()
    if full_luminance:
        output[:, :, 0] += target_low[:, :, 0] - source_low[:, :, 0]
    else:
        output[:, :, 0] += np.clip(target_low[:, :, 0] - source_low[:, :, 0], -8, 8) * .65
    output[:, :, 1:] += target_low[:, :, 1:] - source_low[:, :, 1:]
    output[:, :, 0] = np.clip(output[:, :, 0], 0, 100)
    rgb = cv2.cvtColor(output, cv2.COLOR_LAB2RGB)
    return Image.fromarray(np.clip(np.rint(rgb * 255), 0, 255).astype(np.uint8))


def extract_ground(candidate, source_tile, cell, context, size, seam_pixels=10, border_reference=None):
    """Cut back the original tile and retain a narrow source-color border for shared seams."""
    sx, sy = candidate.width / context['width'], candidate.height / context['height']
    x, y = (cell['x'] - context['x']) * sx, (cell['y'] - context['y']) * sy
    detail = candidate.crop((round(x), round(y), round(x+64*sx), round(y+32*sy))).resize(size, Image.Resampling.LANCZOS)
    original = source_tile.convert('RGBA')
    # The material border uses original RGB, while alpha is independently fixed map geometry.
    # Replace invisible source padding before resampling to avoid magenta/black fringes.
    rgba = np.array(original)
    visible = rgba[:, :, 3] > 0
    _, indices = cv2.distanceTransformWithLabels((~visible).astype(np.uint8), cv2.DIST_L2, 5, labelType=cv2.DIST_LABEL_PIXEL)
    colors = rgba[:, :, :3][visible]
    if not len(colors):
        raise ValueError('Empty terrain frame cannot be restored as an occupied diamond')
    filled = colors[np.clip(indices-1, 0, len(colors)-1)]
    base = np.asarray(Image.fromarray(filled).resize(size, Image.Resampling.LANCZOS), dtype=np.float32)
    if border_reference is not None:
        base = np.asarray(border_reference.crop((round(x),round(y),round(x+64*sx),round(y+32*sy))).resize(size,Image.Resampling.LANCZOS),dtype=np.float32)
    yy, xx = np.mgrid[:size[1], :size[0]]
    distance = (1 - np.abs(2*(xx+.5)/size[0]-1) - np.abs(2*(yy+.5)/size[1]-1)) / np.hypot(2/size[0], 2/size[1])
    weight = np.clip((distance - (1.5 if seam_pixels < 10 else 0)) / seam_pixels, 0, 1)
    weight = (weight * weight * (3 - 2*weight))[:, :, None]
    rgb = np.rint(base * (1-weight) + np.asarray(detail, dtype=np.float32) * weight).clip(0, 255).astype(np.uint8)
    alpha = np.asarray(isometric_water(Image.new('RGB', (2, 2)), size).getchannel('A'))
    pixels = np.dstack((rgb, alpha))
    pixels[alpha == 0] = 0
    return Image.fromarray(pixels)


def fuse_ground_detail(restored, initializer, original):
    """Keep CNN structure and transfer only bounded FLUX microdetail in luminance."""
    base=match_ground_color(initializer,original)
    lab=cv2.cvtColor(np.asarray(base,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    detail_lab=cv2.cvtColor(np.asarray(restored.convert('RGB'),dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    init_lab=cv2.cvtColor(np.asarray(initializer.convert('RGB'),dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    def band(lightness):
        return cv2.GaussianBlur(lightness,(0,0),.6)-cv2.GaussianBlur(lightness,(0,0),3)
    restored_band=band(detail_lab[:,:,0]);initial_band=band(init_lab[:,:,0])
    detail=np.clip(restored_band-initial_band,-4,4)*.85
    # Do not import new grass silhouettes or new slab edges absent from the faithful initializer.
    new_edge=((np.abs(restored_band)>4)&(np.abs(initial_band)<2)).astype(np.uint8)
    reject=cv2.GaussianBlur(cv2.dilate(new_edge,np.ones((3,3),np.uint8)).astype(np.float32),(0,0),1)
    detail*=1-reject
    lab[:,:,0]=np.clip(lab[:,:,0]+detail,0,100)
    pixels=cv2.cvtColor(lab,cv2.COLOR_LAB2RGB)
    return Image.fromarray(np.clip(np.rint(pixels*255),0,255).astype(np.uint8)),base
