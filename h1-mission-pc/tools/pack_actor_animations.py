"""Pack accepted actor PNGs into bounded sparse-ARGB animation files without models."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

import re
from PIL import Image

from mission_assets.atomic import atomic_json

HEADER = struct.Struct('<4s10I')
EDGE = struct.Struct('<2I')
FRAME = struct.Struct('<2I')


def sparse_argb(image):
    """Store transparent spans and verbatim straight-ARGB spans without quantization."""
    rgba = image.convert('RGBA')
    pixels = rgba.tobytes('raw', 'BGRA')
    alpha = rgba.getchannel('A').tobytes()
    chunks = []
    for match in re.finditer(rb'\x00+|[^\x00]+', alpha):
        start, end = match.span()
        visible = alpha[start] != 0
        count = end - start
        chunks.append(struct.pack('<I', count if visible else count | 0x80000000))
        if visible: chunks.append(pixels[start * 4:end * 4])
    return b''.join(chunks)


def write_pack(output, layout, size, multiplier, edges):
    """Serialize reviewed PNGs using the same format for working cohorts and repository masters."""
    frames = len(edges) * (multiplier - 1)
    offset = HEADER.size + EDGE.size * len(edges) + FRAME.size * frames
    path = output / f'{layout["image_id"]:05d}.h1an'
    temporary = path.with_suffix('.h1an.tmp'); directory = []
    with temporary.open('wb') as target:
        target.write(HEADER.pack(b'H1AN', 1, layout['frame_width'], layout['frame_height'],
                                *size, layout['columns'], layout['rows'], multiplier, len(edges), frames))
        for _, edge in edges: target.write(EDGE.pack(edge['before'], edge['after']))
        target.write(bytes(FRAME.size * frames))
        for folder, edge in edges:
            if len(edge['frames']) != multiplier - 1: raise ValueError('Incomplete edge')
            for frame in edge['frames']:
                source = folder / frame['file']
                if hashlib.file_digest(source.open('rb'), 'sha256').hexdigest() != frame['sha256']:
                    raise ValueError('Animation PNG changed: ' + str(source))
                with Image.open(source) as image:
                    if image.size != tuple(size): raise ValueError('Animation canvas changed')
                    payload = sparse_argb(image)
                directory.append((offset, len(payload))); target.write(payload); offset += len(payload)
        if offset >= 0x7fffffff: raise ValueError('Animation pack exceeds 32-bit file offsets')
        target.seek(HEADER.size + EDGE.size * len(edges))
        for entry in directory: target.write(FRAME.pack(*entry))
    temporary.replace(path)
    return dict(resource=layout['image_id'], file=path.name, bytes=path.stat().st_size,
                sha256=hashlib.file_digest(path.open('rb'), 'sha256').hexdigest(),
                directions=layout['rows'], edges=len(edges), intermediate_frames=frames, multiplier=multiplier,
                fallback_slots=sum(frame.get('fallback',False) for _,edge in edges for frame in edge['frames']),
                original_keyframe_slots=sum(frame.get('origin')=='original-keyframe-fallback' for _,edge in edges for frame in edge['frames']))


def pack_resource(root, output, layout, reviews):
    """Publish only a complete, reviewed actor and preserve its exact pose transitions."""
    folders = [root / f'{layout["image_id"]:05d}-d{direction}' for direction in range(layout['rows'])]
    if not all((folder / 'result.json').exists() for folder in folders): return None
    results = [json.loads((folder / 'result.json').read_text()) for folder in folders]
    for result in results:
        if result['edges'] and result['name'] not in reviews: return None
        reviewed = {(edge['before'], edge['after']): edge for edge in reviews.get(result['name'], [])}
        for edge in result['edges']:
            review = reviewed.get((edge['before'], edge['after']))
            if not review: raise ValueError('Missing reviewed transition')
            edge.update(accepted=review['accepted'], review_reasons=review['reasons'], frames=review.get('frames', edge['frames']))
    multipliers = {result['identity']['multiplier'] for result in results}
    if len(multipliers) != 1: raise ValueError('Mixed interpolation multipliers')
    multiplier = multipliers.pop()
    edges = [(folder, edge) for folder, result in zip(folders, results) for edge in result['edges'] if edge['accepted']]
    size = next((result['original_size'] for result in results if result['edges']), None)
    if not size: return dict(resource=layout['image_id'], blank=True, edges=0)
    packed = write_pack(output, layout, size, multiplier, edges)
    packed['rejected'] = [dict(direction=result['direction'], before=edge['before'], after=edge['after'], reasons=edge['review_reasons'])
                         for result in results for edge in result['edges'] if not edge['accepted']]
    return packed


def pack_profile(profile_path, output, selected=None, resource_sink=None, compressed=False):
    """Rebuild accepted PNGs; an optional sink consumes each checksum-verified pack before deletion."""
    profile = json.loads(profile_path.read_text(encoding='utf-8')); output.mkdir(parents=True, exist_ok=True)
    resources = []
    for resource in profile['resources']:
        if selected and resource['layout']['image_id'] not in selected: continue
        if resource.get('blank'):
            resources.append(dict(resource=resource['layout']['image_id'], blank=True, edges=0)); continue
        result = write_pack(output, resource['layout'], resource['size'], resource['multiplier'],
                            [(profile_path.parent, edge) for edge in resource['edges']])
        result['rejected'] = resource.get('rejected', []); resources.append(result)
        if compressed:
            from mission_assets.compression import compress_generated_asset
            packed_path = output / result['file']
            if compressed == 'compact':
                from mission_assets.image_pack import compress_generated_image
                result['storage'] = compress_generated_image(packed_path, result['resource'])
            else:
                result['storage'] = compress_generated_asset(packed_path)
            result['bytes'] = packed_path.stat().st_size
            result['sha256'] = hashlib.file_digest(packed_path.open('rb'), 'sha256').hexdigest()
        if resource_sink:
            packed_path = output / result['file']
            resource_sink(packed_path)
            packed_path.unlink()
    manifest = dict(format='h1-actor-animation-v1', profile=str(profile_path), resources=resources, pending=profile.get('pending', []),
                    original_grid_unchanged=True, gameplay_timing_unchanged=True)
    atomic_json(output / 'manifest.json', manifest)
    return manifest


def main():
    """Create native animation packs from completed cohorts or portable accepted masters."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    sources = parser.add_mutually_exclusive_group(required=True)
    sources.add_argument('--baked', type=Path)
    sources.add_argument('--profile', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--assets', type=Path, default=repo / 'assets/mission')
    parser.add_argument('--resources', nargs='+', type=int)
    parser.add_argument('--refresh-hashes', action='store_true', help='Accept edited PNG bytes and their common physical size in the selected profile')
    args = parser.parse_args(); args.out.mkdir(parents=True, exist_ok=True)
    if args.profile:
        if args.refresh_hashes:
            profile = json.loads(args.profile.read_text())
            for resource in profile['resources']:
                if args.resources and resource['layout']['image_id'] not in args.resources: continue
                sizes = set()
                for edge in resource['edges']:
                    for frame in edge['frames']:
                        path = args.profile.parent / frame['file']
                        with Image.open(path) as image: sizes.add(image.size)
                        frame['sha256'] = hashlib.file_digest(path.open('rb'), 'sha256').hexdigest()
                if len(sizes) > 1: raise ValueError('Edited frames must share one physical canvas per actor')
                if sizes: resource['size'] = list(sizes.pop())
            atomic_json(args.profile, profile)
        manifest = pack_profile(args.profile, args.out, args.resources)
    else:
        from mission_assets.actor_sequences import actor_layouts
        resources, pending = [], []
        review_file = args.baked / 'playback-selection.json'
        if not review_file.exists(): review_file = args.baked / 'quality-review.json'
        reviews = json.loads(review_file.read_text())['reviews'] if review_file.exists() else {}
        for layout in actor_layouts(args.assets):
            if args.resources and layout['image_id'] not in args.resources: continue
            result = pack_resource(args.baked, args.out, layout, reviews)
            if result is None: pending.append(layout['image_id'])
            else: resources.append(result)
        manifest = dict(format='h1-actor-animation-v1', baked_root=str(args.baked.resolve()),
            resources=resources, pending=pending, original_grid_unchanged=True, gameplay_timing_unchanged=True)
        atomic_json(args.out / 'manifest.json', manifest)
    print(f'Packed {len(manifest["resources"])} actors; {len(manifest["pending"])} incomplete; '
          f'{sum(v.get("bytes",0) for v in manifest["resources"])/1e6:.1f} MB')


if __name__ == '__main__': main()
