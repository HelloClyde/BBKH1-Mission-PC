"""Merge complete, reviewed all-direction SeedVR actor candidates into an existing QHD profile."""

import argparse
import json
from pathlib import Path
import shutil

from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.faithful_surfaces import retain_white_trails
from mission_assets.temporal import place_cutout


def actors(output, temporal, resource_ids):
    """Only install a body atlas after every original direction/pose has a candidate."""
    profile = json.loads((output / 'profile.json').read_text(encoding='utf-8'))
    plan = json.loads((temporal / 'actors.json').read_text(encoding='utf-8'))
    layouts = {layout['image_id']: layout for layout in plan['layouts']}
    resources = {r['id']: r for r in profile['resources']}
    reports = []
    for resource_id in resource_ids:
        layout = layouts[resource_id]
        paths = []
        width = round(layout['frame_width'] * profile['render'][0] / 480)
        height = round(layout['frame_height'] * profile['render'][1] / 272)
        for direction in range(layout['rows']):
            folder = temporal / f'{resource_id:05d}' / f'direction-{direction}'
            result = json.loads((folder / 'result.json').read_text(encoding='utf-8'))
            identity = json.loads((folder / 'identity.json').read_text(encoding='utf-8'))
            if (identity['layout'] != layout or identity['render'] != profile['render']
                    or result['original_frames'] != layout['columns']
                    or result['source_mask_reapplied'] or len(result['rgba']) != layout['columns']):
                raise ValueError(f'Incomplete or incompatible actor {resource_id}/{direction}')
            for pose, source_path in enumerate(result['rgba']):
                path = f'actors/{resource_id:05d}/direction-{direction}/{pose:03d}.png'
                with Image.open(folder / source_path) as image:
                    if image.size != (width, height) or image.mode != 'RGBA':
                        raise ValueError(f'Wrong actor pose geometry: {folder / source_path}')
                    if resource_id == 3001 and pose == 15:
                        with Image.open(folder/'restored-rgb/015.png') as rgb:
                            with Image.open(folder/'inferred-alpha/015.png') as alpha:
                                corrected = retain_white_trails(rgb, alpha)
                        image = place_cutout(corrected, (width, height), identity['geometry']['physical'])
                    atomic_png(image, output / path)
                paths.append(path)
            evidence = output / f'actor-jobs/{resource_id:05d}/direction-{direction}'
            evidence.mkdir(parents=True, exist_ok=True)
            for name in ['result.json', 'identity.json', 'seed-video-job.json', 'birefnet-job.json']:
                shutil.copy2(folder / name, evidence / name)
            reports.append(dict(resource_id=resource_id, direction=direction,
                                poses=layout['columns'], seed_prompt_id=result['seed_prompt_id'],
                                mask_prompt_id=result['mask_prompt_id']))
        resources[resource_id] = dict(id=resource_id, width=width, height=height,
                                     columns=layout['columns'], rows=layout['rows'], tiles=paths)
    profile['resources'] = list(resources.values())
    profile['counts']['resources'] = len(resources)
    profile['counts']['temporal_actor_poses'] = sum(r['poses'] for r in reports)
    profile['counts']['temporal_actor_directions'] = len(reports)
    profile['provenance']['actor_completion'] = 'actor-completion.json'
    profile['provenance']['scope'] = 'Existing scene families plus all directions of actors 3001, 3100, 3181; other actors not yet remastered'
    atomic_json(output / 'actor-completion.json', dict(reports=reports, review_status='candidate',
                source_mask_reapplied=False, no_partial_direction_install=True,
                white_trail_alpha='3001 pose15: new RGB luminance supplements BiRefNet; boundary artifacts excluded'))
    atomic_json(output / 'profile.json', profile)
    return profile['counts']


def main():
    """Keep reusable base masters untouched while building a separate review candidate."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--temporal', type=Path)
    parser.add_argument('--resources', nargs='+', type=int, default=[3001, 3100, 3181])
    args = parser.parse_args()
    if args.out.resolve() == args.base.resolve() or args.out.resolve().is_relative_to(args.base.resolve()):
        parser.error('Use a separate output directory')
    if not (args.out / 'profile.json').exists():
        shutil.copytree(args.base, args.out, dirs_exist_ok=True)
    if not args.temporal:
        parser.error('Actor assembly needs --temporal')
    print(json.dumps(actors(args.out, args.temporal, args.resources)))


if __name__ == '__main__':
    main()
