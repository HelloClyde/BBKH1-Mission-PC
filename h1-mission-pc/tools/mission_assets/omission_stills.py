"""Recorded SeedVR restoration for missing stills, including translucent effects."""

import hashlib
import json
from pathlib import Path

import numpy as np
from PIL import Image

from .comfy_batch import atomic_json
from .omission_mattes import matte_quality, pixels_sha, restore_dual_frame


def opaque_frame(source, target, cache, client):
    """Keep opaque artwork opaque and reuse exact recorded model output bytes."""
    rgb = source.convert('RGB')
    identity = dict(size=list(target), pixels=pixels_sha(rgb), version=1)
    key = hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()
    folder = Path(cache) / key
    folder.mkdir(parents=True, exist_ok=True)
    raw, job_path = folder / 'rgb.png', folder / 'seed-job.json'
    if not raw.exists():
        outputs, job = client.run('seedvr', [rgb], target, job_path, steps=1)
        raw.write_bytes(outputs[0])
        atomic_json(folder / 'identity.json', identity)
    else:
        if json.loads((folder / 'identity.json').read_text()) != identity:
            raise ValueError('Opaque model cache identity changed')
        job = json.loads(job_path.read_text())
        if hashlib.sha256(raw.read_bytes()).hexdigest() != job['output_sha256'][0]:
            raise ValueError('Opaque model cache output changed')
    with Image.open(raw) as image:
        result = image.convert('RGBA')
    return result, dict(method='SeedVR opaque RGB', model=True,
                        prompt_id=job['prompt_id'], job=str(job_path), cache_key=key,
                        source_mask_reapplied=False, quality=matte_quality(source, result))


def axis_windows(length, maximum=384, overlap=64):
    """Cover a long source dimension with shared context and no uncovered final strip."""
    if length <= maximum:
        return [(0, length)]
    if not 0 < overlap < maximum:
        raise ValueError('Invalid restoration overlap')
    starts = list(range(0, length - maximum + 1, maximum - overlap))
    if starts[-1] != length - maximum:
        starts.append(length - maximum)
    return [(start, start + maximum) for start in starts]


def feather_axis(length, before, after):
    """Leave exterior edges intact while fading only shared interior context."""
    weights = np.ones(length, dtype=np.float32)
    if before:
        width = min(before, length)
        weights[:width] *= (np.arange(width, dtype=np.float32) + .5) / width
    if after:
        width = min(after, length)
        weights[-width:] *= (np.arange(width, 0, -1, dtype=np.float32) - .5) / width
    return weights


def restore_still(source, target, cache, client, external_padding=0):
    """Restore all colored stills; large images blend overlapping new premultiplied RGBA.

    White/black compositing recovers fine disconnected effects that semantic
    background removal can erase. The old alpha defines input composites only.
    """
    source = source.convert('RGBA')
    alpha = source.getchannel('A')
    if alpha.getbbox() is None:
        return Image.new('RGBA', target), dict(method='original-empty-primitive', model=False)
    if target[0] * target[1] <= 9_000_000:
        if alpha.getextrema() == (255, 255):
            return opaque_frame(source, target, cache / 'opaque', client)
        return restore_dual_frame(source, target, cache / 'dual', client,external_padding)
    xs, ys = axis_windows(source.width), axis_windows(source.height)
    total = np.zeros((target[1], target[0], 4), dtype=np.float32)
    weight_sum = np.zeros((target[1], target[0]), dtype=np.float32)
    reports = []
    for row, (top, bottom) in enumerate(ys):
        for column, (left, right) in enumerate(xs):
            x0, x1 = round(left * target[0] / source.width), round(right * target[0] / source.width)
            y0, y1 = round(top * target[1] / source.height), round(bottom * target[1] / source.height)
            image, report = restore_still(source.crop((left, top, right, bottom)),
                                          (x1-x0, y1-y0), cache, client,external_padding)
            overlap_x = round(64 * target[0] / source.width)
            overlap_y = round(64 * target[1] / source.height)
            weights = (feather_axis(y1-y0, overlap_y if row else 0,
                                    overlap_y if row+1 < len(ys) else 0)[:, None] *
                       feather_axis(x1-x0, overlap_x if column else 0,
                                    overlap_x if column+1 < len(xs) else 0)[None, :])
            pixels = np.asarray(image, dtype=np.float32) / 255
            pixels[:, :, :3] *= pixels[:, :, 3, None]
            total[y0:y1, x0:x1] += pixels * weights[:, :, None]
            weight_sum[y0:y1, x0:x1] += weights
            reports.append(dict(logical=[left, top, right, bottom],
                                physical=[x0, y0, x1, y1], report=report))
    if np.any(weight_sum <= 0):
        raise ValueError('Uncovered SeedVR still context')
    total /= weight_sum[:, :, None]
    total[:, :, :3] /= np.maximum(total[:, :, 3, None], 1/255)
    total[total[:, :, 3] == 0, :3] = 0
    result = Image.fromarray(np.clip(np.rint(total*255), 0, 255).astype(np.uint8))
    return result, dict(method='SeedVR overlapping spatial contexts with new optical alpha',
                        model=True, contexts=reports, source_mask_reapplied=False,
                        quality=matte_quality(source, result))
