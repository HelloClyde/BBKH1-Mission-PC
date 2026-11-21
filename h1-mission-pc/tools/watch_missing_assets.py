"""Assemble newly finished model families and prepare native candidates during the current task."""

import argparse
import json
from pathlib import Path
import time

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import assemble_resource,digest
from pack_missing_assets import pack_one


def readiness(work,record):
    """Wait only for the durable whole-resource checkpoint, never partially written frames."""
    family='actor-results' if record['kind'] in ('actor','actor-alt') else (
        'shadow-results' if record['kind'] in ('shadow','matte') else 'still-results')
    return (work/family/f"{record['id']:05d}"/'resource.json').exists()


def main():
    """Process each immutable completed resource once; acceptance/installation stay separate."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','base','work','candidate','pack-out'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--once',action='store_true')
    args=parser.parse_args()
    assets,base,work,candidate,pack=[p.resolve() for p in
        (args.assets,args.base,args.work,args.candidate,args.pack_out)]
    if any(p.is_relative_to(assets) or p.is_relative_to(base) for p in (work,candidate,pack)):
        parser.error('Use independent work/candidate/native-candidate directories')
    plan=json.loads((work/'plan.json').read_text())
    if digest(base/'profile.json')!=plan['base_profile_sha256']:raise ValueError('Base profile changed')
    if digest(assets/'manifest.json')!=plan['source_manifest_sha256']:raise ValueError('Source manifest changed')
    images={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries'] if e['type']==1}
    reports={};packed={}
    # Reuse frozen assembly/pack receipts. Final acceptance rechecks all master hashes.
    for record in plan['resources']:
        receipt=candidate/'completion'/f"{record['id']:05d}"/'resource.json'
        native=pack/f"{record['id']:05d}.h1tx.json"
        if receipt.exists() and native.exists():
            v=json.loads(native.read_text());target=pack/v['file']
            if target.exists() and target.stat().st_size==v['bytes'] and target.stat().st_mtime_ns==v['mtime_ns']:
                reports[record['id']]=dict(id=record['id'],receipt=receipt.relative_to(candidate).as_posix())
                packed[record['id']]=v
    def checkpoint():
        """Keep partial/full preparation status explicit; this never certifies artwork."""
        all_ready=len(reports)==len(plan['resources'])
        atomic_json(candidate/'candidate-index.json',dict(format='h1-omission-candidates',version=1,
            complete=False,all_planned_resources=all_ready,resources=list(reports.values()),
            original_images=plan['original_images'],base_profile_sha256=plan['base_profile_sha256'],
            source_manifest_sha256=plan['source_manifest_sha256'],job_root='completion',status='visual-review-required'))
        atomic_json(pack/'pack-index.json',dict(format='h1-omission-native-candidates',models_used=False,
            all_planned_resources=all_ready,complete=False,review_required=True,resources=list(packed.values())))
        atomic_json(work/'preparation-progress.json',dict(prepared=len(reports),total=len(plan['resources']),
            model_candidates_all_prepared=all_ready,complete=False,status='visual-review-required'))
        return all_ready
    while True:
        changed=False
        for record in plan['resources']:
            rid=record['id']
            if rid in reports or not readiness(work,record):continue
            if digest(assets/record['source'])!=record['source_sha256']:raise ValueError('Original source PNG changed')
            assemble_resource(work,assets,candidate,record)
            packed[rid]=pack_one(candidate,record,images[rid]['image'],pack)
            reports[rid]=dict(id=rid,receipt=f'completion/{rid:05d}/resource.json')
            changed=True
            print(f"PREPARED {len(reports)}/{len(plan['resources'])} id={rid}",flush=True)
            checkpoint()
        if checkpoint() or args.once:return
        time.sleep(30)


if __name__=='__main__':main()
