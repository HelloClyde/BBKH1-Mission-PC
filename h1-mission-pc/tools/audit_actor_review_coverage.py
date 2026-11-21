"""Find current actor samples that have not appeared in an observed review page."""

import argparse
import json
from pathlib import Path

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest


def pose_key(path):
    """Compare portable receipt paths with Windows review-index paths."""
    return str(path).replace('\\', '/')


def observed_samples(index_paths):
    """Reuse observations only from unchanged pages explicitly marked as viewed."""
    observed = set()
    sources = []
    for path in index_paths:
        index = json.loads(path.read_text(encoding='utf-8'))
        pages = 0
        for page in index['pages']:
            if not (index.get('reviewed') or page.get('reviewed')):
                continue
            if digest(path.parent / page['file']) != page['sha256']:
                raise ValueError('Observed contact page changed: ' + str(path))
            observed.update((pose_key(case['candidate']), case['sha256']) for case in page['cases'])
            pages += 1
        sources.append(dict(index=str(path), sha256=digest(path), observed_pages=pages))
    return observed, sources


def required_samples(record, receipt):
    """Match the body-review sampler: representative poses plus each direction's worst matte."""
    columns = record['virtual']['columns']
    for direction in range(record['virtual']['rows']):
        quality = receipt['quality'][direction * columns:(direction + 1) * columns]
        if len(quality) != columns:
            raise ValueError('Incomplete per-pose quality receipt')
        worst = min(range(columns), key=lambda pose: quality[pose]['iou'] if quality[pose]['source_nonempty'] else 2)
        for pose in sorted({0, min(3, columns - 1), columns // 2, columns - 1, worst}):
            path = f"actor-results/{record['id']:05d}/direction-{direction}/rgba/{pose:03d}.png"
            yield dict(id=record['id'], direction=direction, pose=pose, candidate=path)


def main():
    """Report observation gaps without marking model output or artwork accepted."""
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('work', 'candidate', 'out'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--review-index', type=Path, nargs='+', required=True)
    parser.add_argument('--resources', type=int, nargs='+')
    args = parser.parse_args()
    plan = json.loads((args.work / 'plan.json').read_text(encoding='utf-8'))
    actors = {record['id']: record for record in plan['resources'] if record['kind'] in ('actor', 'actor-alt')}
    ready = json.loads((args.work / 'actor-matte-progress.json').read_text(encoding='utf-8'))
    states = {state['id']: state for state in ready['resources']}
    selected = sorted(args.resources or states)
    if set(selected) - states.keys() or set(selected) - actors.keys():
        parser.error('Select only complete RGB/matte resources')
    observed, sources = observed_samples(args.review_index)
    checked, missing, totals = [], [], 0
    for rid in selected:
        path = args.candidate / f'completion/{rid:05d}/resource.json'
        if digest(path) != states[rid]['receipt_sha256']:
            raise ValueError('Candidate differs from frozen matte state')
        receipt = json.loads(path.read_text(encoding='utf-8'))
        hashes = {pose_key(key): value for key, value in receipt['input_sha256'].items()}
        samples = list(required_samples(actors[rid], receipt))
        for sample in samples:
            key = sample['candidate']
            if key not in hashes:
                raise ValueError('Required pose missing from current receipt')
            if (key, hashes[key]) not in observed:
                missing.append(dict(sample, sha256=hashes[key]))
        checked.append(dict(id=rid, receipt_sha256=digest(path), required_samples=len(samples)))
        totals += len(samples)
    report = dict(resources=checked, observed_indexes=sources, required_samples=totals,
        missing_samples=missing, all_planned_actors=len(selected) == len(actors),
        observation_coverage_complete=not missing, artwork_accepted=False,
        scope='Exact current frame hashes in observed body pages;local contour decisions and native tests remain separate')
    atomic_json(args.out, report)
    print(json.dumps(dict(resources=len(selected), required_samples=totals, missing_samples=len(missing),
        all_planned_actors=report['all_planned_actors'], artwork_accepted=False)))


if __name__ == '__main__':
    main()
