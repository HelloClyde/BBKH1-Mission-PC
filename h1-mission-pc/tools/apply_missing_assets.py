"""Merge fully reviewed omissions while preserving every unrelated accepted master."""

import argparse
import copy
import json
from pathlib import Path

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from mission_assets.textures import load_profile
from merge_surface_profile import copy_immutable


def merged_profile(original,manifest,candidate,index,review):
    """Require complete review and all original image IDs, with only native digits exempt."""
    if not index['all_planned_resources'] or not review.get('complete'):
        raise ValueError('All planned candidates must be assembled and visually accepted')
    selected={item['id']:item for item in index['resources']}
    if len(selected)!=len(index['resources']):raise ValueError('Duplicate candidate resource')
    expected={e['id'] for e in manifest['entries'] if e['type']==1}
    resources={r['id']:copy.deepcopy(r) for r in original['resources']}
    receipts={};masters={};jobs={};maximum_tile_bytes=0
    for rid,item in selected.items():
        path=candidate/item['receipt'];receipt=json.loads(path.read_text())
        decision=review['resources'].get(str(rid),{})
        if not decision.get('accepted') or decision.get('receipt_sha256')!=digest(path):
            raise ValueError(f'Candidate has no current visual acceptance: {rid}')
        if receipt['record']['id']!=rid or receipt['resource']['id']!=rid:
            raise ValueError('Candidate resource identity differs from its receipt')
        for name,sha256 in receipt['output_sha256'].items():
            if digest(candidate/name)!=sha256:raise ValueError('Accepted master changed: '+name)
            masters[name]=sha256
        for prompt_id,name in receipt['jobs'].items():
            job_path=candidate/'completion'/name;job=json.loads(job_path.read_text())
            if job.get('status')!='complete' or job['prompt_id']!=prompt_id:
                raise ValueError('Accepted candidate model record changed')
            jobs[prompt_id]='completion/'+name
        if receipt['record']['kind']!='primitive' and not any(
                json.loads((candidate/name).read_text())['identity']['engine'].startswith('seedvr')
                for prompt_id,name in jobs.items() if prompt_id in receipt['jobs']):
            raise ValueError(f'Accepted non-primitive has no SeedVR job: {rid}')
        resources[rid]=copy.deepcopy(receipt['resource']);receipts[rid]=receipt
        maximum_tile_bytes=max(maximum_tile_bytes,resources[rid]['width']*resources[rid]['height']*4)
    if resources.keys()!=expected-{17}:
        raise ValueError(f'Incomplete original image coverage: missing={sorted(expected-{17}-resources.keys())},unexpected={sorted(resources.keys()-expected)}')
    protected=[r['id'] for r in original['resources'] if r['id'] not in selected]
    for resource in original['resources']:
        if resource['id'] in protected and resources[resource['id']]!=resource:
            raise ValueError('Previously accepted unrelated resource changed')
    profile=copy.deepcopy(original)
    profile['resources']=list(resources.values());profile['complete']=True
    profile['counts'].update(omission_resources_completed=len(selected),all_original_images_accounted_for=len(expected),
        native_texture_resources=len(resources),native_digit_exemptions=[17])
    profile['provenance']['omission_completion']='completion/acceptance.json'
    report=dict(format='h1-complete-omission-acceptance',version=1,complete=True,
        original_images=len(expected),native_texture_resources=len(resources),native_exemptions={17:'Verified native C white/gold digits'},
        completed_ids=sorted(selected),preserved_ids=protected,new_master_sha256=masters,jobs=jobs,
        maximum_new_tile_bytes=maximum_tile_bytes,source_mask_reapplied=False,
        reviewer=review.get('reviewer','Codex visual inspection'),review='completion/review/final-review.json',
        note='All new non-primitive RGB uses actual SeedVR;previously accepted Tile trees/world ground/UI retained')
    return profile,report,receipts


def main():
    """Audit first; applying copies immutable new files and commits the profile last."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','base','candidate','review','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--apply',action='store_true')
    args=parser.parse_args()
    assets,base,candidate,review_path,out=[p.resolve() for p in (args.assets,args.base,args.candidate,args.review,args.out)]
    if base.is_relative_to(assets) or out.is_relative_to(assets):parser.error('Original source assets are immutable')
    index=json.loads((candidate/'candidate-index.json').read_text())
    if digest(base/'profile.json')!=index['base_profile_sha256']:raise ValueError('Accepted base profile changed')
    if digest(assets/'manifest.json')!=index['source_manifest_sha256']:raise ValueError('Original manifest changed')
    manifest=json.loads((assets/'manifest.json').read_text())
    _,_,original=load_profile(base/'profile.json',assets,manifest)
    review=json.loads(review_path.read_text())
    profile,report,receipts=merged_profile(original,manifest,candidate,index,review)
    state=json.loads((base/'sources.json').read_text())
    for rid,receipt in receipts.items():
        for slot,path in enumerate(receipt['resource']['tiles']):
            state[path]=dict(method='SeedVR restored omission;new model-derived optical/BiRefNet alpha',
                resource_id=rid,slot=slot,kind=receipt['record']['kind'],source_mask_reapplied=False,
                output_sha256=receipt['output_sha256'][path],acceptance='completion/acceptance.json',
                model_jobs=list(receipt['jobs']),receipt=f'completion/{rid:05d}/resource.json')
    out.mkdir(parents=True,exist_ok=True)
    copy_immutable(base/'profile.json',out/'baseline-profile.json')
    copy_immutable(base/'sources.json',out/'baseline-sources.json')
    atomic_json(out/'profile.json',profile);atomic_json(out/'sources.json',state);atomic_json(out/'acceptance.json',report)
    if args.apply:
        for source in (candidate/'completion').rglob('*'):
            if source.is_file():copy_immutable(source,base/source.relative_to(candidate))
        copy_immutable(review_path,base/'completion/review/final-review.json')
        atomic_json(base/'completion/acceptance.json',report)
        atomic_json(base/'sources.json',state)
        atomic_json(base/'profile.json',profile)
    print(json.dumps(dict(applied=args.apply,original_images=report['original_images'],
        resources=report['native_texture_resources'],completed=len(receipts),
        maximum_new_tile_bytes=report['maximum_new_tile_bytes'])),flush=True)


if __name__=='__main__':main()
