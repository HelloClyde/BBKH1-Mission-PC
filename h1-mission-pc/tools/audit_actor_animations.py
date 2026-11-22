"""Refine SAM boundaries and audit recorded RIFE intermediates without rerunning models."""
import argparse
import json
from pathlib import Path

import numpy as np
from PIL import Image
from scipy import ndimage
from mission_assets.animation_matte import refine_boundary
from mission_assets.comfy_batch import atomic_json
from try_actor_interpolation import digest

POLICY = 3


def foreground_metrics(image, background):
    """Audit interior color populations, excluding the normal antialiased boundary band."""
    pixels = np.asarray(image.convert('RGBA'))
    solid = ndimage.binary_erosion(pixels[..., 3] >= 240, iterations=3)
    rgb = pixels[..., :3].astype(np.float32)
    near = ((rgb - background) ** 2).sum(axis=2) < 18 ** 2
    blue = (rgb[..., 2] > rgb[..., 0] * 1.8 + 5) & (rgb[..., 2] > rgb[..., 1] * 1.5 + 5)
    denominator = max(1, int(solid.sum()))
    return dict(background=float((near & solid).sum() / denominator),
                navy=float((blue & solid).sum() / denominator))


def review_direction(path, profile_root):
    """Keep inference PNGs intact and produce separately fingerprinted edge refinements."""
    result = json.loads(path.read_text()); background = np.asarray(result['background'], dtype=np.float32)
    columns = result['layout']['columns']
    metrics = [foreground_metrics(Image.open(profile_root / source), background) for source in result['source_files']]
    (path.parent / 'refined').mkdir(exist_ok=True)
    edges = []
    for edge in result['edges']:
        reasons = list(edge['review_reasons']); frames = []
        endpoint = [metrics[edge[name] % columns] for name in ('before', 'after')]
        for index, frame in enumerate(edge['frames']):
            image = refine_boundary(Image.open(path.parent / frame['file']), background)
            destination = path.parent / 'refined' / Path(frame['file']).name
            image.save(destination)
            frames.append(dict(file=destination.relative_to(path.parent).as_posix(), sha256=digest(destination)))
            candidate = foreground_metrics(image, background)
            for key, tolerance in [('background', .01), ('navy', .02)]:
                limit = max(value[key] for value in endpoint) + tolerance
                if candidate[key] > limit:
                    reasons.append(f'sub{index+1}:new-interior-{key}={candidate[key]:.4f}>limit{limit:.4f}')
        if result['name'] == '03001-d6' and edge['before'] % 21 == 17 and edge['after'] % 21 == 18:
            reasons.append('visual-review:detached-wrist-and-sword-in-midpoint')
        edges.append(dict(before=edge['before'], after=edge['after'], accepted=not reasons, reasons=reasons, frames=frames))
    return edges


def main():
    """Reuse only the same completed direction and policy; report new results explicitly."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baked', type=Path, required=True)
    parser.add_argument('--profile-root', type=Path, default=repo / 'assets/mission-hd-scene')
    parser.add_argument('--resources', type=int, nargs='+')
    args = parser.parse_args()
    output = args.baked / 'quality-review.json'; previous = json.loads(output.read_text()) if output.exists() else {}
    reviews = previous.get('reviews', {}) if previous.get('policy_version') == POLICY else {}
    fingerprints = previous.get('fingerprints', {}) if previous.get('policy_version') == POLICY else {}
    changed = 0
    for path in sorted(args.baked.glob('*/result.json')):
        result = json.loads(path.read_text())
        if not result['edges'] or (args.resources and result['resource'] not in args.resources): continue
        fingerprint = digest(path)
        if fingerprints.get(result['name']) == fingerprint: continue
        reviews[result['name']] = review_direction(path, args.profile_root)
        fingerprints[result['name']] = fingerprint; changed += 1
        atomic_json(output, dict(policy_version=POLICY, reviews=reviews, fingerprints=fingerprints))
        if changed % 16 == 0:
            print(f'Refined {changed} new directions; {len(reviews)} total', flush=True)
    # A source worker may finish new directions while this snapshot is being refined.
    # Drain the final completed snapshot before downstream publication can succeed.
    cohort_file = args.baked / 'cohort.json'
    if not args.resources and cohort_file.exists():
        cohort = json.loads(cohort_file.read_text())
        if cohort.get('completed') == 721:
            missing = [item['name'] for item in cohort['results'] if item['edges'] and item['name'] not in reviews]
            if missing:
                main()
                return
    accepted = sum(edge['accepted'] for edges in reviews.values() for edge in edges)
    rejected = sum(not edge['accepted'] for edges in reviews.values() for edge in edges)
    atomic_json(output, dict(policy_version=POLICY,
        policy='SAM boundary color-line coverage refinement; area/components and new interior background colors; not anatomy ground truth.',
        accepted_edges=accepted, rejected_edges=rejected, directions=len(reviews), reviews=reviews, fingerprints=fingerprints))
    print(f'Quality audit: {len(reviews)} directions ({changed} new); {accepted} accepted edges; {rejected} rejected edges')


if __name__ == '__main__': main()
