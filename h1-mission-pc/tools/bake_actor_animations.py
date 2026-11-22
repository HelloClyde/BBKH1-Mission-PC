"""Bake official RIFE 4.26 -> native SAM 3.1 actor sequences for the 60 FPS renderer."""
import argparse
import asyncio
import io
import json
from pathlib import Path
import time

import numpy as np
from PIL import Image, ImageDraw
import requests
from scipy import ndimage

from mission_assets.actor_sequences import actor_layouts
from mission_assets.comfy_batch import atomic_json
from try_actor_interpolation import execute_graph, digest


def action_groups(columns):
    """Keep confirmed action families separate; singleton death/hit poses stay original."""
    if columns == 21:
        return [('idle', list(range(3)), True), ('walk', list(range(3, 11)), True),
                ('attack', list(range(11, 17)), False), ('cast', [17, 18], False)]
    if columns == 11:
        return [('idle', list(range(3)), True), ('walk', list(range(3, 11)), True)]
    if columns == 3:
        return [('idle', list(range(3)), True)]
    if columns == 8:
        return [('walk', list(range(4)), True), ('attack', [4, 5, 6], False)]
    if columns == 17:
        # Both short and long boss cycles can be selected only by an observed game transition.
        return [('walk', list(range(8)), True), ('short-walk', list(range(4)), True),
                ('attack', list(range(8, 16)), False), ('short-attack', [4, 5, 6], False)]
    raise ValueError(f'Unsupported actor layout {columns}')


def upload(server, name, payload):
    """Use a dedicated namespace without overwriting another task's inputs."""
    response = requests.post(server + '/upload/image',
        files={'image': (name, payload, 'image/png')},
        data={'subfolder': 'mission_actor60', 'type': 'input', 'overwrite': 'true'}, timeout=90)
    response.raise_for_status()
    result = response.json()
    return result['subfolder'] + '/' + result['name']


def component_fraction(alpha):
    """Detect newly detached large pieces while ignoring tiny antialiased islands."""
    mask = alpha > 127
    labels, count = ndimage.label(mask)
    if not count:
        return 0.0
    sizes = np.bincount(labels.ravel())[1:]
    return float(sizes.max() / max(1, mask.sum()))


def prepare_direction(profile_root, resource, layout, direction, background, reverse):
    """Composite accepted HD art on a contrast background and keep one shared crop."""
    columns = layout['columns']
    originals = [Image.open(profile_root / resource['tiles'][direction * columns + pose]).convert('RGBA')
                 for pose in range(columns)]
    boxes = [image.getchannel('A').getbbox() for image in originals]
    boxes = [box for box in boxes if box]
    if not boxes:
        return None
    crop = (max(0, min(b[0] for b in boxes) - 16), max(0, min(b[1] for b in boxes) - 16),
            min(originals[0].width, max(b[2] for b in boxes) + 16),
            min(originals[0].height, max(b[3] for b in boxes) + 16))
    # Warm up on a complete visible pose, including actors whose first sheet cell is blank.
    seed_pose = max(range(columns), key=lambda pose: np.asarray(originals[pose].getchannel('A')).sum())
    sequence, edges = [seed_pose], {}
    for action, poses, loop in action_groups(columns):
        if reverse: poses = list(reversed(poses))
        indices = poses + ([poses[0]] if loop else [])
        base = len(sequence)
        sequence.extend(indices)
        for index, (before, after) in enumerate(zip(indices, indices[1:])):
            canonical = (after, before) if reverse else (before, after)
            edges.setdefault(canonical, dict(pair=base + index, action=action))
    images = []
    for pose in sequence:
        image = originals[pose].crop(crop)
        board = Image.new('RGBA', image.size, (*background, 255))
        board.alpha_composite(image)
        images.append(board.convert('RGB'))
    return originals, crop, sequence, edges, images, background


def run_direction(args, resource, layout, direction):
    """Execute one recorded graph and export only valid within-action intermediate frames."""
    name = f'{layout["image_id"]:05d}-d{direction}'
    folder = args.out / name
    folder.mkdir(parents=True, exist_ok=True)
    sources = [args.profile.parent / resource['tiles'][direction * layout['columns'] + pose]
               for pose in range(layout['columns'])]
    identity = dict(source_sha256=[digest(path) for path in sources], multiplier=args.multiplier,
                    rife='rife_v4.26.safetensors', sam='sam3.1_multiplex_fp16.safetensors', version=1)
    if args.background != 'navy' or args.reverse:
        identity.update(background=args.background, reverse=args.reverse)
    if (folder / 'result.json').exists():
        result = json.loads((folder / 'result.json').read_text())
        if result['identity'] != identity:
            raise ValueError('Existing actor input changed: ' + name)
        if not all(digest(folder / frame['file']) == frame['sha256']
                   for edge in result['edges'] for frame in edge['frames']):
            raise ValueError('Existing actor output changed: ' + name)
        print('REUSE ' + name, flush=True)
        return result
    backgrounds = {'navy': (16, 24, 64), 'white': (240, 240, 240), 'grey': (127, 127, 127)}
    prepared = prepare_direction(args.profile.parent, resource, layout, direction, backgrounds[args.background], args.reverse)
    if prepared is None:
        result = dict(name=name, identity=identity, edges=[], blank=True)
        atomic_json(folder / 'result.json', result)
        return result
    originals, crop, sequence, edges, images, background = prepared
    payload = io.BytesIO()
    images[0].save(payload, format='PNG', save_all=True, append_images=images[1:],
                   duration=30, loop=0, compress_level=1, disposal=0, blend=0)
    with Image.open(io.BytesIO(payload.getvalue())) as image:
        if image.n_frames != len(images):
            # Pillow merges equal consecutive frames. A background-only corner marker
            # preserves the batch indices without changing any accepted foreground pixel.
            for index, frame in enumerate(images):
                if originals[sequence[index]].crop(crop).getchannel('A').getpixel((0, 0)):
                    raise ValueError('No transparent marker corner: ' + name)
                frame.putpixel((0, 0), (index % 240, background[1], background[2]))
            payload = io.BytesIO()
            images[0].save(payload, format='PNG', save_all=True, append_images=images[1:],
                          duration=30, loop=0, compress_level=1, disposal=0, blend=0)
            with Image.open(io.BytesIO(payload.getvalue())) as marked:
                if marked.n_frames != len(images):
                    raise ValueError('APNG coalesced marked source: ' + name)
    rgb_name = upload(args.server, name + '-rgb.png', payload.getvalue())
    seed = io.BytesIO()
    originals[sequence[0]].crop(crop).getchannel('A').save(seed, format='PNG')
    mask_name = upload(args.server, name + '-seed.png', seed.getvalue())
    graph = {
        '1': {'class_type': 'FrameInterpolationModelLoader', 'inputs': {'model_name': identity['rife']}},
        '2': {'class_type': 'LoadImage', 'inputs': {'image': rgb_name}, '_meta': {'title': str(identity)}},
        '3': {'class_type': 'FrameInterpolate', 'inputs': {'interp_model': ['1', 0], 'images': ['2', 0], 'multiplier': args.multiplier}},
        '4': {'class_type': 'CheckpointLoaderSimple', 'inputs': {'ckpt_name': identity['sam']}},
        '5': {'class_type': 'LoadImage', 'inputs': {'image': mask_name}},
        '6': {'class_type': 'ImageToMask', 'inputs': {'image': ['5', 0], 'channel': 'red'}},
        '7': {'class_type': 'SAM3_VideoTrack', 'inputs': {'images': ['3', 0], 'model': ['4', 0], 'initial_mask': ['6', 0], 'detection_threshold': 0.5, 'max_objects': 1, 'detect_interval': 1}},
        '8': {'class_type': 'SAM3_TrackToMask', 'inputs': {'track_data': ['7', 0], 'object_indices': '0'}},
        '9': {'class_type': 'InvertMask', 'inputs': {'mask': ['8', 0]}},
        '10': {'class_type': 'JoinImageWithAlpha', 'inputs': {'image': ['3', 0], 'alpha': ['9', 0]}},
        '11': {'class_type': 'SaveImage', 'inputs': {'images': ['10', 0], 'filename_prefix': 'mission_actor60/' + name}},
    }
    atomic_json(folder / 'workflow.api.json', graph)
    started = time.monotonic()
    prompt, history = asyncio.run(execute_graph(args.server, graph, folder / 'job.json'))
    outputs = history['outputs']['11']['images']
    expected = (len(sequence) - 1) * args.multiplier + 1
    if len(outputs) != expected:
        raise ValueError(f'{name}: expected {expected} tracked frames, got {len(outputs)}')
    (folder / 'rgba').mkdir(exist_ok=True)
    exported = []
    for (before, after), edge in edges.items():
        endpoint_areas = [np.asarray(originals[pose].getchannel('A')).sum() / 255 for pose in (before, after)]
        endpoint_components = [component_fraction(np.asarray(originals[pose].getchannel('A'))) for pose in (before, after)]
        frames, reasons = [], []
        for subframe in range(1, args.multiplier):
            model_subframe = args.multiplier - subframe if args.reverse else subframe
            output_index = edge['pair'] * args.multiplier + model_subframe
            info = outputs[output_index]
            response = requests.get(args.server + '/view', params=info, timeout=60)
            response.raise_for_status()
            candidate = Image.open(io.BytesIO(response.content)).convert('RGBA')
            if candidate.size != images[0].size:
                raise ValueError('Unexpected SAM canvas: ' + name)
            pixels = np.asarray(candidate).copy()
            alpha = pixels[..., 3].astype(np.float32) / 255
            area = float(alpha.sum())
            average = endpoint_areas[0] * (1 - subframe / args.multiplier) + endpoint_areas[1] * subframe / args.multiplier
            ratio = area / max(1, average)
            component = component_fraction(pixels[..., 3])
            if not 0.72 <= ratio <= 1.45:
                reasons.append(f'sub{subframe}:alpha-area-ratio={ratio:.3f}')
            if component < min(endpoint_components) - 0.025:
                reasons.append(f'sub{subframe}:new-detached-foreground={1-component:.3f}')
            # Remove contrast-background contamination using the newly inferred alpha only.
            rgb = (pixels[..., :3].astype(np.float32) - (1 - alpha[..., None]) * np.array(background)) / np.maximum(alpha[..., None], 1 / 255)
            pixels[..., :3] = np.clip(np.rint(rgb), 0, 255).astype(np.uint8)
            pixels[alpha == 0] = 0
            canvas = Image.new('RGBA', originals[0].size)
            canvas.paste(Image.fromarray(pixels), crop[:2])
            path = folder / 'rgba' / f'{before:02d}-{after:02d}-{subframe}.png'
            canvas.save(path)
            frames.append(dict(file=path.relative_to(folder).as_posix(), sha256=digest(path), alpha_area_ratio=ratio, main_component=component))
        exported.append(dict(before=direction * layout['columns'] + before, after=direction * layout['columns'] + after,
                             action=edge['action'], frames=frames, accepted=not reasons, review_reasons=reasons))
    result = dict(name=name, resource=layout['image_id'], direction=direction, layout=layout,
        identity=identity, original_size=list(originals[0].size), crop=crop, background=list(background),
        source_files=[path.relative_to(args.profile.parent).as_posix() for path in sources],
        prompt_id=prompt, seconds=time.monotonic() - started, model_frames=expected,
        edges=exported, keyframes_unchanged=True, alpha_method='Native SAM 3.1 temporal tracking after RIFE 4.26',
        action_boundary_frames_discarded=True)
    atomic_json(folder / 'result.json', result)
    print(f'BAKED {name}: {len(exported)} edges, {sum(not e["accepted"] for e in exported)} need review, {result["seconds"]:.1f}s', flush=True)
    return result


def main():
    """Resume a bounded cohort; keep model outputs outside accepted profiles."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--profile', type=Path, default=repo / 'assets/mission-hd-scene/profile.json')
    parser.add_argument('--assets', type=Path, default=repo / 'assets/mission')
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--server', default='http://127.0.0.1:8188')
    parser.add_argument('--resources', type=int, nargs='+')
    parser.add_argument('--directions', type=int, nargs='+')
    parser.add_argument('--multiplier', type=int, default=4, choices=[2, 4, 8, 16])
    parser.add_argument('--background', choices=['navy', 'white', 'grey'], default='navy')
    parser.add_argument('--reverse', action='store_true', help='Evaluate RIFE in reverse order, then restore canonical game time')
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    layouts = actor_layouts(args.assets)
    resources = {v['id']: v for v in json.loads(args.profile.read_text())['resources']}
    results = []
    for layout in layouts:
        if args.resources and layout['image_id'] not in args.resources:
            continue
        for direction in (args.directions if args.directions is not None else range(layout['rows'])):
            if not 0 <= direction < layout['rows']:
                continue
            result = run_direction(args, resources[layout['image_id']], layout, direction)
            results.append(dict(name=result['name'], resource=layout['image_id'], direction=direction,
                                edges=len(result['edges']), flagged=sum(not v['accepted'] for v in result['edges'])))
            atomic_json(args.out / 'cohort.json', dict(completed=len(results), results=results))


if __name__ == '__main__':
    main()
