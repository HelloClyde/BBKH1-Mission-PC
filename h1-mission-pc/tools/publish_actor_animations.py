"""Publish reviewed actor animation PNG masters and portable rebuilding metadata."""
import argparse
import json
from pathlib import Path
import shutil

from mission_assets.actor_sequences import actor_layouts
from mission_assets.comfy_batch import atomic_json
from try_actor_interpolation import digest
from select_actor_animation_frames import build_selection


def main():
    """Copy accepted frames only; preserve provenance and explicit pending/rejected coverage."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baked', type=Path, required=True)
    parser.add_argument('--out', type=Path, default=repo / 'assets/mission-animations')
    parser.add_argument('--assets', type=Path, default=repo / 'assets/mission')
    args = parser.parse_args(); args.out.mkdir(parents=True, exist_ok=True)
    review_file = args.baked / 'playback-selection.json'
    cohort_file = args.baked / 'cohort.json'
    if cohort_file.exists() and json.loads(cohort_file.read_text()).get('completed') == 721:
        quality_hash = digest(args.baked / 'quality-review.json')
        selection = json.loads(review_file.read_text()) if review_file.exists() else {}
        if selection.get('quality_sha256') != quality_hash:
            build_selection(args.baked, repo / 'assets/mission-hd-scene')
    if not review_file.exists(): review_file = args.baked / 'quality-review.json'
    reviews = json.loads(review_file.read_text())['reviews']
    resources, pending = [], []
    for layout in actor_layouts(args.assets):
        folders = [args.baked / f'{layout["image_id"]:05d}-d{direction}' for direction in range(layout['rows'])]
        if not all((folder / 'result.json').exists() for folder in folders):
            pending.append(layout['image_id']); continue
        results = [json.loads((folder / 'result.json').read_text()) for folder in folders]
        if any(result['edges'] and result['name'] not in reviews for result in results):
            pending.append(layout['image_id']); continue
        accepted, rejected, provenance = [], [], []
        for folder, result in zip(folders, results):
            if not result['edges']: continue
            reviewed = {(edge['before'], edge['after']): edge for edge in reviews[result['name']]}
            provenance.append(dict(direction=result['direction'], prompt_id=result['prompt_id'],
                identity=result['identity'], workflow_sha256=digest(folder/'workflow.api.json'),
                crop=result['crop'], background=result['background']))
            for original in result['edges']:
                review = reviewed[(original['before'], original['after'])]
                if not review['accepted']:
                    rejected.append(dict(before=review['before'], after=review['after'], reasons=review['reasons'])); continue
                frames = []
                for subframe, frame in enumerate(review['frames'], 1):
                    source = folder / frame['file']
                    relative = Path('frames') / f'{layout["image_id"]:05d}' / f'{review["before"]:04d}-{review["after"]:04d}-{subframe}.png'
                    destination = args.out / relative; destination.parent.mkdir(parents=True, exist_ok=True)
                    if not destination.exists(): shutil.copyfile(source, destination)
                    if digest(destination) != frame['sha256']:
                        raise ValueError('Existing published animation changed: ' + str(destination))
                    frames.append(dict(file=relative.as_posix(), sha256=frame['sha256'],
                        origin=frame.get('origin','rife-sam-video'), source_step=frame.get('source_step',subframe),
                        requested_step=subframe, fallback=frame.get('fallback',False)))
                accepted.append(dict(before=review['before'], after=review['after'], action=original['action'], frames=frames,
                    rejected_subframes=review.get('rejected_subframes',[])))
        size = next((result['original_size'] for result in results if result['edges']), None)
        resources.append(dict(layout=layout, size=size, multiplier=results[0]['identity']['multiplier'],
            blank=not bool(size), edges=accepted, rejected=rejected, provenance=provenance))
    manifest = dict(format='h1-actor-animation-masters-v1', resources=resources, pending=pending,
        method='RIFE 4.26 x4 -> SAM 3.1 video memory tracking -> bounded soft-edge coverage refinement',
        original_keyframes='Original accepted HD PNGs unchanged; unsafe phases use the nearest safe pose; fully rejected edges retain original playback',
        anchor_and_grid_unchanged=True, gameplay_timing_unchanged=True)
    manifest['coverage'] = dict(actors=len(resources), directions=sum(resource['layout']['rows'] for resource in resources),
        playback_phase_slots=sum(len(edge['frames']) for resource in resources for edge in resource['edges']),
        fallback_slots=sum(frame.get('fallback',False) for resource in resources for edge in resource['edges'] for frame in edge['frames']),
        original_keyframe_slots=sum(frame.get('origin')=='original-keyframe-fallback' for resource in resources for edge in resource['edges'] for frame in edge['frames']),
        blocked_intervals=sum(len(resource['rejected']) for resource in resources))
    atomic_json(args.out / 'profile.json', manifest)
    cohort_file = args.baked / 'cohort.json'
    if pending and cohort_file.exists() and json.loads(cohort_file.read_text()).get('completed') == 721:
        raise SystemExit('Completed model cohort still has unreviewed directions; resume audit before final publication')
    print(f'Published {len(resources)} complete actors; {len(pending)} pending; '
          f'{sum(len(edge["frames"]) for resource in resources for edge in resource["edges"])} PNGs')


if __name__ == '__main__': main()
