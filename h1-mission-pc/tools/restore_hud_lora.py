"""Restore the shared hero HUD from original RGBA with V17B's native transparency."""
import argparse
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter

from restore_map_lora import PROJECT, LORA, LORA_SHA, sha, write_json
from restore_foreground_lora_pilot import generate
from rebuild_hud_portraits import APERTURE, PORTRAIT_BOX

PRIORITY = (
    'Restore this exact flat 2D dark-fantasy game HUD overlay, not a scene or an object. '
    'Preserve the exact layout, dimensions, thin antique-gold filigree, scrollwork, '
    'frame corners, original red and blue vertical status bars and three empty dark '
    'rectangular quick-slot panels stacked underneath the portrait. Keep every fine '
    'gold strand and all small transparent gaps between the scrollwork. Restore precise '
    'gold engraving and clean crisp edges without thickening, merging, moving or '
    'inventing ornament. Preserve the original gold, dark brown, red and blue colors. '
    'The empty exterior and holes in the ornate frame must stay transparent, never '
    'white, gray, black or colored opaque backgrounds. The dark interiors of the '
    'portrait and three quick-slot panels are intentional dark surfaces; preserve them. '
    'Do not add icons, items, text, extra bars, extra frames or a backdrop. '
    'Keep the portrait in its exact opening without changing the surrounding frame.'
)


def prepare(repo, out):
    """Freeze one shared frame input; original female frame pixels must match the male."""
    sys.path.insert(0, str(PROJECT))
    from rgba_sr import resize_rgba
    assert sha(LORA) == LORA_SHA
    assets, base = repo/'assets/mission', repo/'assets/mission-hd-scene'
    profile = json.loads((base/'profile.json').read_text(encoding='utf-8'))
    resources = {r['id']: r for r in profile['resources'] if r['id'] in (6, 37)}
    originals = {}
    for rid in resources:
        image = np.array(Image.open(assets/f'images/{rid:05d}.png').convert('RGBA'))
        key = (image[..., 0] >= 248) & (image[..., 1] <= 8) & (image[..., 2] >= 248)
        image[key] = 0
        image[image[..., 3] == 0, :3] = 0
        originals[rid] = image
    shared = np.ones(originals[6].shape[:2], bool)
    shared[4:52, 4:44] = False
    assert np.array_equal(originals[6][shared], originals[37][shared])
    assert all((r['width'], r['height'], r['columns'], r['rows']) == (448, 1022, 1, 1)
               for r in resources.values())
    for name in ('original', 'inputs', 'native', 'tiles', 'records'):
        (out/name).mkdir(parents=True, exist_ok=True)
    for rid, pixels in originals.items():
        Image.fromarray(pixels).save(out/'original'/f'{rid:05d}.png')
    # One whole-image inference avoids seams along the continuous narrow gold frame.
    canvas = Image.new('RGBA', (512, 1088))
    canvas.paste(resize_rgba(Image.fromarray(originals[6]), (448, 1022)), (32, 32))
    condition = out/'inputs/00006.png'; canvas.save(condition)
    job = dict(id=6, source=str(out/'original/00006.png'),
               source_sha256=sha(out/'original/00006.png'), input=str(condition),
               input_sha256=sha(condition), native_size=[512, 1088],
               crop=[32, 32, 480, 1054], priority=PRIORITY)
    plan = dict(format='h1-hud-v17b', version=1, resources=list(resources),
                original_sources={str(i): dict(file=f'images/{i:05d}.png',
                    sha256=sha(assets/f'images/{i:05d}.png')) for i in resources},
                prior_resources=list(resources.values()),
                prior_png_sha256={str(i): sha(base/r['tiles'][0]) for i,r in resources.items()},
                lora=str(LORA), lora_sha256=LORA_SHA,
                implementation_sha256=sha(PROJECT/'qwen_rgba_sr.py'),
                driver_sha256=sha(Path(__file__)), seed=2026, strength=1.,
                sigma_policy='last official Turbo sigma, one guided Euler step',
                input_policy='original RGBA; magenta to transparent; premultiplied sizing only',
                shared_original_frame_byte_exact=True, distinct_inferences=1,
                external_matting=False, source_mask_reapplied=False, color_match=False,
                text_vision_max_pixels=None,
                vae_tiling=dict(threshold_pixels=1000000, tile_size=768, tile_stride=640),
                jobs=[job])
    previous = out/'plan.json'
    if previous.exists() and json.loads(previous.read_text(encoding='utf-8')) != plan:
        raise ValueError('Frozen inputs changed; use a new output directory')
    write_json(previous, plan)
    return plan


def assemble(repo, plan, out):
    """Keep generated frame RGBA; integrate only the already approved opaque portraits."""
    base = repo/'assets/mission-hd-scene'
    record = json.loads((out/'records/00006.json').read_text(encoding='utf-8'))
    generated = out/'tiles/00006.png'
    assert record['output_alpha_native'] and not record['source_mask_reapplied']
    assert sha(generated) == record['tile_sha256']
    frame = Image.open(generated).convert('RGBA')
    assert frame.size == (448, 1022) and frame.getchannel('A').getextrema() == (0, 255)
    mask = Image.new('L', frame.size)
    ImageDraw.Draw(mask).polygon(APERTURE, fill=255)
    mask = mask.filter(ImageFilter.GaussianBlur(1.25))
    guard = Image.new('L', frame.size)
    ImageDraw.Draw(guard).rectangle((PORTRAIT_BOX[0], PORTRAIT_BOX[1],
                                   PORTRAIT_BOX[2]-1, PORTRAIT_BOX[3]-1), fill=255)
    mask = ImageChops.multiply(mask, guard)
    results = []
    for resource in plan['prior_resources']:
        rid = resource['id']; tag = 'hero' if rid == 6 else 'heroine'
        portrait_path = base/'portraits-20261204'/f'{tag}-generated.png'
        portrait = Image.open(portrait_path).convert('RGBA')
        x0,y0,x1,y1 = PORTRAIT_BOX
        portrait = portrait.resize((x1-x0, y1-y0), Image.Resampling.LANCZOS)
        layer = frame.copy(); layer.paste(portrait, (x0,y0))
        result = Image.composite(layer, frame, mask)
        pixels, native = np.asarray(result), np.asarray(frame)
        outside = np.asarray(guard) == 0
        assert np.array_equal(pixels[outside], native[outside])
        # The previously accepted portrait's fully opaque core stays exactly the same.
        prior = Image.open(base/resource['tiles'][0]).convert('RGBA')
        core = np.asarray(mask) == 255
        assert np.array_equal(pixels[core,:3], np.asarray(prior)[core,:3])
        output = out/f'{rid:05d}-hud.png'; result.save(output)
        results.append(dict(id=rid, character=tag, png=output.name,
            output_sha256=sha(output), portrait_source_sha256=sha(portrait_path),
            approved_portrait_core_rgb_exact=True, outside_portrait_generated_rgba_exact=True,
            alpha_source='V17B native RGBA; approved opaque portrait composited inside aperture',
            logical=[84,193], physical=list(result.size)))
    write_json(out/'profile.json', dict(format='h1-mission-texture-profile', version=1, complete=True,
        resources=[dict(id=r['id'], columns=1, rows=1, width=448, height=1022,
                        tiles=[r['png']]) for r in results]))
    write_json(out/'completion.json', dict(complete=True, resources=results,
        method='Original RGBA -> V17B native transparency -> approved portrait integration',
        lora_sha256=plan['lora_sha256'], distinct_inferences=1,
        source_mask_reapplied=False, external_matting=False, color_match=False,
        geometry_changed=False, installed=False))


def main():
    """Produce a candidate without changing the accepted profile or installed game."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--plan-only', action='store_true')
    args = parser.parse_args(); repo, out = args.repo.resolve(), args.out.resolve()
    plan = prepare(repo, out)
    print('Prepared shared original HUD6/37; one whole RGBA inference', flush=True)
    if not args.plan_only:
        generate(plan, out)
        assemble(repo, plan, out)
        print('Completed V17B frame with generated transparency and approved portraits', flush=True)


if __name__ == '__main__': main()
