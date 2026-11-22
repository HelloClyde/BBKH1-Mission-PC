"""Keep safe RIFE phases and replace only rejected phases with their nearest safe pose."""
import argparse
import copy
import hashlib
import json
from pathlib import Path

from mission_assets.comfy_batch import atomic_json


def select_edge(edge, original, folder, result, profile_root):
    """Choose monotonically ordered safe samples; never synthesize an unverified new image."""
    output = copy.deepcopy(edge)
    multiplier = result['identity']['multiplier']
    rejected = set()
    for reason in edge['reasons']:
        prefix = reason.split(':', 1)[0]
        if prefix.startswith('sub') and prefix[3:].isdigit(): rejected.add(int(prefix[3:]))
        else:
            # Human whole-interval vetoes and unknown checks must remain conservative.
            output['accepted'] = False
            return output
    valid = [step for step in range(1, multiplier) if step not in rejected]
    if not valid:
        output['accepted'] = False
        return output
    columns = result['layout']['columns']
    candidates = {}
    for step, name in [(0, 'before'), (multiplier, 'after')]:
        pose = original[name] % columns
        candidates[step] = dict(file=str((profile_root / result['source_files'][pose]).resolve()),
            sha256=result['identity']['source_sha256'][pose], origin='original-keyframe-fallback', source_step=step)
    for step in valid:
        frame = edge['frames'][step-1]
        candidates[step] = dict(file=str((folder / frame['file']).resolve()), sha256=frame['sha256'],
                                origin='rife-sam-video', source_step=step)
    frames = []
    for step in range(1, multiplier):
        chosen = min(candidates, key=lambda value: (abs(value-step), value>step, value))
        frame = dict(candidates[chosen]); frame['requested_step'] = step
        frame['fallback'] = chosen != step
        frames.append(frame)
    output.update(accepted=True, frames=frames, rejected_subframes=sorted(rejected), safe_subframes=valid,
                  selection='Nearest safe temporal sample; ties prefer the earlier pose')
    return output


def build_selection(baked, profile_root, output=None):
    """Build a fingerprinted playback layer without changing inference or primary QA."""
    quality_bytes = (baked / 'quality-review.json').read_bytes()
    quality = json.loads(quality_bytes)
    reviews = {}; fallback_slots = original_slots = accepted = rejected = 0
    for name, edges in quality['reviews'].items():
        folder = baked / name; result = json.loads((folder / 'result.json').read_text())
        originals = {(edge['before'], edge['after']): edge for edge in result['edges']}
        selected = []
        for edge in edges:
            entry = select_edge(edge, originals[(edge['before'], edge['after'])], folder, result, profile_root)
            if entry['accepted']:
                steps = [frame['source_step'] for frame in entry['frames']]
                assert steps == sorted(steps), 'Safe fallback reversed animation time'
                fallback_slots += sum(frame['fallback'] for frame in entry['frames'])
                original_slots += sum(frame['origin']=='original-keyframe-fallback' for frame in entry['frames'])
            accepted += entry['accepted']; rejected += not entry['accepted']; selected.append(entry)
        reviews[name] = selected
    report = dict(quality_sha256=hashlib.sha256(quality_bytes).hexdigest(), policy='Per-phase safe selection after video matting; no bad phase is accepted.',
        accepted_edges=accepted, rejected_edges=rejected, fallback_slots=fallback_slots,
        original_keyframe_slots=original_slots, reviews=reviews)
    atomic_json(output or baked / 'playback-selection.json', report)
    return report


def main():
    """Create a safe phase selection, preserving the primary quality receipts."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baked', type=Path, required=True)
    parser.add_argument('--profile-root', type=Path, default=repo / 'assets/mission-hd-scene')
    parser.add_argument('--out', type=Path, help='Optional independent trial report')
    args = parser.parse_args()
    report = build_selection(args.baked, args.profile_root, args.out)
    print(f'Playback selection: {report["accepted_edges"]} edges, {report["rejected_edges"]} blocked intervals, '
          f'{report["fallback_slots"]} nearest-safe phase slots')


if __name__ == '__main__': main()
