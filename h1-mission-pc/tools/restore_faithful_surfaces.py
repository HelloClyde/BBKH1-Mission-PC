"""Install the original SeedVR menu and refine traced land tiles using source-only context."""

import argparse
from collections import Counter
import hashlib
import io
import json
from pathlib import Path
import shutil

import numpy as np
from PIL import Image

from mission_assets.comfy_batch import IndependentBatchClient, atomic_json
from mission_assets.faithful_surfaces import menu_cutout
from mission_assets.hybrid import placement
from mission_assets.hybrid_plan import atomic_png
from mission_assets.materials import isometric_water
from mission_assets.seedvr import neutral_rgb
from mission_assets.temporal import place_cutout


def main():
    """Keep all inputs explicit, never submit Qwen/imagegen or change the source atlas."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--cache', type=Path, required=True)
    parser.add_argument('--frames', type=Path, help='Runtime-traced resource-741 frame indices')
    parser.add_argument('--comfy-input', type=Path)
    parser.add_argument('--phase', choices=['menu', 'ground'], required=True)
    args = parser.parse_args()
    if args.out.resolve() == args.base.resolve() or args.out.resolve().is_relative_to(args.base.resolve()):
        parser.error('Use a separate review output directory')
    if not (args.out / 'profile.json').exists():
        shutil.copytree(args.base, args.out, dirs_exist_ok=True)
    profile = json.loads((args.out / 'profile.json').read_text(encoding='utf-8'))
    plan = json.loads((args.cache / 'plan.json').read_text(encoding='utf-8'))
    if profile['source_sha256'] != plan['identity']['source_sha256']:
        raise ValueError('Source cache differs from this profile')
    resources = {r['id']: r for r in profile['resources']}
    state_path = args.out / 'sources.json'
    state = json.loads(state_path.read_text(encoding='utf-8'))
    if args.phase == 'menu':
        for resource_id in [28, 29]:
            key = Path(resources[resource_id]['tiles'][0]).stem
            frame = plan['frames'][key]
            with Image.open(args.cache / 'seedvr' / (key + '.png')) as rgb:
                cutout = menu_cutout(rgb) if resource_id == 28 else rgb.convert('RGBA')
                tile = place_cutout(cutout, frame['size'], placement(frame)[1])
            atomic_png(tile, args.out / 'tiles' / (key + '.png'))
            state[key] = dict(method='SeedVR-original-menu-artwork',
                              alpha_source='new-RGB-edge-connected-neutral-padding' if resource_id == 28 else 'opaque',
                              source_mask_reapplied=False, original_labels_unchanged=True)
        print('Original SeedVR menu installed: 28/29', flush=True)
    else:
        if not args.frames or not args.comfy_input:
            parser.error('Ground restoration requires --frames and --comfy-input')
        client = IndependentBatchClient(args.comfy_input)
        client.allow_own_queue = True
        indices = json.loads(args.frames.read_text(encoding='utf-8'))
        keys = sorted({Path(resources[741]['tiles'][i]).stem for i in indices
                       if isinstance(resources[741]['tiles'][i], str)})
        report_path = args.out / 'ground-held-review.json'
        reports = json.loads(report_path.read_text(encoding='utf-8')) if report_path.exists() else {}
        for key in keys:
            if key in reports:
                continue
            frame = plan['frames'][key]
            with Image.open(args.cache / 'source' / (key + '.png')) as source:
                source = source.convert('RGBA')
                # Only fully occupied, fixed ground diamonds use this geometry path.
                reference = np.array(source.getchannel('A')) > 16
                diamond = np.array(isometric_water(Image.new('RGB', (2, 2)), source.size))[:, :, 3] > 0
                iou = np.logical_and(reference, diamond).sum() / max(1, np.logical_or(reference, diamond).sum())
                if iou < .9 or state[key]['method'] == 'gpt-image-water-projection':
                    continue
                inputs = neutral_rgb(source)
            size = tuple(frame['size'])
            pngs, job = client.run('seedvr_video', [inputs]*5, size,
                                   args.out / 'ground-held-jobs' / (key+'.json'))
            tile = Image.open(io.BytesIO(pngs[2])).convert('RGBA')
            tile.putalpha(isometric_water(Image.new('RGB', (2, 2)), frame['size']).getchannel('A'))
            atomic_png(tile, args.out / 'tiles' / (key+'.png'))
            method = 'SeedVR-original-ground-held'
            reports[key] = dict(prompt_id=job['prompt_id'], method=method,
                                input_sha256=hashlib.sha256(inputs.tobytes()).hexdigest(),
                                uses=frame['uses'], output_alpha='fixed diamond geometry')
            state[key] = dict(method=method, source_mask_reapplied=False,
                              prompt_id=job['prompt_id'])
            atomic_json(report_path, reports)
            atomic_json(state_path, state)
            print(f'Ground held {len(reports)}/{len(keys)}', flush=True)
        profile['provenance']['ground_restoration'] = report_path.name
    atomic_json(state_path, state)
    profile['counts']['methods'] = dict(Counter(s['method'] for s in state.values()))
    profile['provenance']['original_style_preserved'] = True
    atomic_json(args.out / 'profile.json', profile)


if __name__ == '__main__':
    main()
