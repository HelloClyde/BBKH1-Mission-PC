"""Package completed omission candidates for review; accepted profile changes are separate."""

import argparse
import json
from pathlib import Path

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import assemble_resource, digest


def main():
    """Refuse missing directions, altered source art or an unverified model record."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','base','work','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+')
    args=parser.parse_args()
    assets,base,work,out=[p.resolve() for p in (args.assets,args.base,args.work,args.out)]
    if out.is_relative_to(base) or out.is_relative_to(assets) or out==work:
        parser.error('Candidate assembly must be independent of original/accepted artwork and model caches')
    plan=json.loads((work/'plan.json').read_text())
    if digest(assets/'manifest.json')!=plan['source_manifest_sha256']:
        raise ValueError('Original manifest changed')
    if digest(base/'profile.json')!=plan['base_profile_sha256']:
        raise ValueError('Accepted profile changed during restoration')
    selected=[r for r in plan['resources'] if not args.resources or r['id'] in args.resources]
    if args.resources and set(args.resources)-{r['id'] for r in selected}:
        parser.error('Unknown omitted resource')
    reports=[]
    for record in selected:
        if digest(assets/record['source'])!=record['source_sha256']:
            raise ValueError(f"Original image changed: {record['id']}")
        report=assemble_resource(work,assets,out,record)
        reports.append(dict(id=record['id'],receipt=f"completion/{record['id']:05d}/resource.json"))
        print(f"ASSEMBLED {len(reports)}/{len(selected)} id={record['id']}",flush=True)
    index=dict(format='h1-omission-candidates',version=1,complete=False,
        all_planned_resources=len(selected)==len(plan['resources']),resources=reports,
        original_images=plan['original_images'],base_profile_sha256=plan['base_profile_sha256'],
        source_manifest_sha256=plan['source_manifest_sha256'],job_root='completion',
        status='visual-review-required')
    atomic_json(out/'candidate-index.json',index)


if __name__=='__main__':main()
