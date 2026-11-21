"""Promote reviewed contrast-background revisions after every canonical producer freezes."""

import argparse
import json
from pathlib import Path
import shutil

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import assemble_resource,digest
from pack_missing_assets import pack_one
from repair_missing_asset_edges import retire_directory


def main():
    """Keep old model candidates and native files, and advance all SHA-bound producer states."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','candidate','pack','revisions','review','out'):
        parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();assets,work,candidate,pack,revisions,out=[p.resolve() for p in (args.assets,args.work,args.candidate,args.pack,args.revisions,args.out)]
    if any(p.is_relative_to(assets) for p in (work,candidate,pack,revisions,out)):
        parser.error('Keep working directories outside original assets')
    progress_path=work/'actor-matte-progress.json';progress=json.loads(progress_path.read_text())
    if not progress['complete'] or not json.loads((work/'actors-completed.json').read_text())['complete']:
        parser.error('Freeze all75 canonical actor producers before promotion')
    cohort=json.loads((revisions/'completed.json').read_text());review=json.loads(args.review.read_text())
    selected=sorted(map(int,review['resources']))
    if not cohort['complete'] or selected!=sorted(cohort['resources']):parser.error('Review and completed revision cohort differ')
    records={r['id']:r for r in json.loads((work/'plan.json').read_text())['resources']}
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    if out.exists():
        saved=json.loads(out.read_text())
        for item in saved['resources']:
            if digest(candidate/f'completion/{item["id"]:05d}/resource.json')!=item['receipt_sha256']:
                raise ValueError('Promoted candidate changed')
        print(json.dumps(dict(reused=True,resources=len(saved['resources']))));return
    # Verify every frozen input before the first mutation.
    for rid in selected:
        decision=review['resources'][str(rid)]
        if not decision['accepted']:raise ValueError('Unaccepted revision')
        receipt_path=args.review.parent/f'completion/{rid:05d}/resource.json'
        if digest(receipt_path)!=decision['receipt_sha256']:raise ValueError('Reviewed receipt changed')
        receipt=json.loads(receipt_path.read_text())
        for name,expected in receipt['input_sha256'].items():
            if digest(revisions/name)!=expected:raise ValueError('Reviewed pose changed')
    updated=[]
    for rid in selected:
        old_root=work/f'actor-results/{rid:05d}';source=revisions/f'actor-results/{rid:05d}'
        backup=work.parent/f'rejected/contrast-neutral-v1/{rid:05d}'
        retire_directory(old_root,backup/'actor-results',work/'actor-results',backup)
        shutil.copytree(source,old_root)
        for path in source.rglob('*'):
            if path.is_file() and digest(path)!=digest(old_root/path.relative_to(source)):
                raise ValueError('Copied revision changed')
        receipt_path=candidate/f'completion/{rid:05d}/resource.json'
        retire_directory(receipt_path.parent,backup/'candidate',candidate/'completion',backup)
        assemble_resource(work,assets,candidate,records[rid]);receipt_sha=digest(receipt_path)
        native_backup=pack/'rejected/contrast-neutral-v1';native_backup.mkdir(parents=True,exist_ok=True)
        for suffix in ('.h1tx','.h1tx.json'):
            current=pack/(f'{rid:05d}'+suffix);target=native_backup/current.name
            assert current.resolve().is_relative_to(pack) and target.resolve().is_relative_to(native_backup)
            if target.exists():raise ValueError('Previous native revision exists')
            current.rename(target)
        native=pack_one(candidate,records[rid],entries[rid]['image'],pack)
        state_path=work/f'actor-chroma-state-v3/{rid:05d}.json';previous=json.loads(state_path.read_text())
        atomic_json(backup/'producer-state.json',previous)
        poses=[];changed=[]
        for direction in range(records[rid]['virtual']['rows']):
            folder=old_root/f'direction-{direction}';report=json.loads((folder/'result.json').read_text())
            for pose,name in enumerate(report['rgba']):
                detail=dict(direction=direction,pose=pose,background_rgb=report.get('background_rgb'),
                    method='Recorded SeedVR RGB and revised matte',original_mask_used=False)
                poses.append(detail)
                if digest(folder/name)!=digest(backup/'actor-results'/f'direction-{direction}'/name):changed.append(detail)
        state=dict(id=rid,complete=True,receipt_sha256=receipt_sha,native=native,
            source_mask_reapplied=False,review_required=False,installed=False,
            original_model_rgb_retained=True,changed_poses=changed,poses=poses,
            contrast_background_revision=dict(source=str(revisions),review_sha256=digest(args.review),
                reviewed_receipt_sha256=review['resources'][str(rid)]['receipt_sha256'],
                previous_receipt_sha256=previous['receipt_sha256'],
                background_rgb=json.loads((source/'resource.json').read_text())['background_rgb'],
                direction_background_rgb=json.loads((source/'resource.json').read_text()).get('direction_background_rgb',{})))
        atomic_json(state_path,state)
        progress['resources']=[state if item['id']==rid else item for item in progress['resources']]
        updated.append(state);print(f'PROMOTED_CONTRAST id={rid}',flush=True)
    atomic_json(progress_path,progress)
    atomic_json(out,dict(resources=updated,complete=True,source_mask_reapplied=False,
        final_indexes_refresh_required=True,review_sha256=digest(args.review)))


if __name__=='__main__':main()
