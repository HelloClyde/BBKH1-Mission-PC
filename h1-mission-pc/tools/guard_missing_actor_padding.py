"""Reject generated actor pixels in distant empty padding while retaining new silhouettes."""

import argparse
import json
from pathlib import Path
import re

from PIL import Image

from mission_assets.actor_sequences import direction_frames
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_mattes import rectangular_guard
from mission_assets.omission_pack import assemble_resource,digest
from pack_missing_assets import pack_one
from repair_missing_asset_edges import retire_directory


def outside_padding(quality,padding=8):
    """Use the original bounding rectangle as a loose positioning guard, never a pasted matte."""
    source=quality['source_bbox'];candidate=quality['candidate_bbox_logical']
    if candidate is None:return False
    if source is None:return True
    return any(candidate[i]<source[i]-padding for i in (0,1)) or any(candidate[i]>source[i]+padding for i in (2,3))


def main():
    """Preview only while workers run; apply after all RGB/matte producer states are frozen."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','candidate','pack','out'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--apply',action='store_true')
    parser.add_argument('--round-inward',action='store_true',help='Keep pixel rounding strictly within the logical rectangle')
    parser.add_argument('--pose-padding',nargs='+',help='Only these reviewed resource:direction:pose:padding overrides')
    parser.add_argument('--revision-name',default='actor-padding-v1',help='Distinct retained revision folder for subsequent cleanup')
    args=parser.parse_args()
    if not re.fullmatch(r'[a-z0-9-]{1,48}',args.revision_name):parser.error('Use a simple revision folder name')
    overrides={}
    for value in args.pose_padding or []:
        rid,direction,pose,padding=value.split(':');key=(int(rid),int(direction),int(pose))
        if key in overrides or float(padding)<0:parser.error('Use unique poses and nonnegative padding')
        overrides[key]=float(padding)
    settings=dict(round_inward=args.round_inward,pose_padding=args.pose_padding,revision_name=args.revision_name)
    assets,work,candidate,pack,out=[p.resolve() for p in (args.assets,args.work,args.candidate,args.pack,args.out)]
    if work.parent!=candidate.parent or any(p.is_relative_to(assets) for p in (work,candidate,pack,out)):
        parser.error('All scratch paths must be outside immutable original assets')
    if args.apply and not json.loads((work/'actor-matte-progress.json').read_text())['complete']:
        parser.error('Freeze all75 actor matte producers before applying padding revisions')
    if args.apply and (out/'applied.json').exists():
        previous=json.loads((out/'applied.json').read_text())
        if previous.get('settings',dict(round_inward=False,pose_padding=None,revision_name='actor-padding-v1'))!=settings:
            parser.error('Saved padding revision has different settings')
        for item in previous['resources']:
            assert digest(candidate/f"completion/{item['id']:05d}/resource.json")==item['receipt_sha256']
        print(json.dumps(dict(applied=True,reused=True,resources=len(previous['resources']))));return
    plan=json.loads((work/'plan.json').read_text())
    known={(r['id'],d,p) for r in plan['resources'] if r['kind'] in ('actor','actor-alt')
           for d in range(r['virtual']['rows']) for p in range(r['virtual']['columns'])}
    if overrides.keys()-known:parser.error('Unknown pose in explicit padding refinement')
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    changed=[]
    for record in plan['resources']:
        if record['kind'] not in ('actor','actor-alt'):continue
        rid=record['id'];receipt_path=candidate/f'completion/{rid:05d}/resource.json'
        if not receipt_path.exists():continue
        receipt=json.loads(receipt_path.read_text());count=record['virtual']['columns']
        flagged=[i for i,q in enumerate(receipt['quality']) if outside_padding(q)]
        if overrides:flagged=[i for i in range(len(receipt['quality'])) if (rid,i//count,i%count) in overrides]
        if not flagged:continue
        root=work/f'actor-results/{rid:05d}';updates={}
        for index in flagged:
            direction,pose=divmod(index,count);folder=root/f'direction-{direction}'
            identity=json.loads((folder/'identity.json').read_text())
            report=json.loads((folder/'result.json').read_text());name=report['rgba'][pose]
            source=direction_frames(assets,identity['layout'],direction)[pose]
            with Image.open(folder/name) as image:before=image.convert('RGBA')
            after=rectangular_guard(before,source,padding=overrides.get((rid,direction,pose),8),round_inward=args.round_inward)
            if after.tobytes()==before.tobytes():continue
            revised=out/f'{rid:05d}/direction-{direction}'/name;atomic_png(after,revised)
            updates.setdefault(direction,[]).append(dict(pose=pose,rgba=name,preview=str(revised),
                before_sha256=digest(folder/name),after_sha256=digest(revised),quality_before=receipt['quality'][index]))
        if not updates:continue
        backup=work.parent/f'rejected/{args.revision_name}/{rid:05d}'
        if args.apply:
            for direction,changes in updates.items():
                folder=root/f'direction-{direction}'
                original_report=folder/'result.json';retired=backup/f'direction-{direction}/result.json'
                assert not retired.exists();retired.parent.mkdir(parents=True,exist_ok=True)
                retired.write_bytes(original_report.read_bytes())
                report=json.loads(original_report.read_text())
                for change in changes:
                    current=folder/change['rgba'];old=backup/f'direction-{direction}'/change['rgba']
                    assert current.resolve().is_relative_to(root.resolve()) and old.resolve().is_relative_to(backup.resolve())
                    assert not old.exists();old.parent.mkdir(parents=True,exist_ok=True);current.rename(old)
                    Path(change['preview']).replace(current)
                report['empty_padding_guard']=dict(logical_padding=8,poses=[c['pose'] for c in changes],
                    logical_padding_by_pose={str(c['pose']):overrides.get((rid,direction,c['pose']),8) for c in changes},
                    round_inward=args.round_inward,method='Loose original rectangle only;new RGB alpha retained inside it',source_mask_reapplied=False)
                atomic_json(original_report,report)
            retire_directory(receipt_path.parent,backup/'candidate',candidate/'completion',backup)
            assemble_resource(work,assets,candidate,record)
            native_backup=pack/'rejected'/args.revision_name;native_backup.mkdir(parents=True,exist_ok=True)
            for suffix in ('.h1tx','.h1tx.json'):
                current=pack/(f'{rid:05d}'+suffix);old=native_backup/current.name
                assert current.resolve().is_relative_to(pack.resolve()) and old.resolve().is_relative_to(native_backup.resolve())
                assert not old.exists();current.rename(old)
            native=pack_one(candidate,record,entries[rid]['image'],pack)
            # Advance the completed producer state along the recorded revision chain.
            state_path=work/f'actor-chroma-state-v3/{rid:05d}.json'
            state=json.loads(state_path.read_text());previous_sha=state['receipt_sha256']
            atomic_json(backup/'producer-state.json',state)
            state.update(receipt_sha256=digest(receipt_path),native=native,
                subsequent_padding_guard=dict(previous_receipt_sha256=previous_sha,logical_padding=8,
                    settings=settings,retained_previous_receipt=str(backup/'candidate/resource.json')))
            atomic_json(state_path,state)
            progress_path=work/'actor-matte-progress.json';progress=json.loads(progress_path.read_text())
            progress['resources']=[state if item['id']==rid else item for item in progress['resources']]
            atomic_json(progress_path,progress)
        changed.append(dict(id=rid,directions=updates,applied=args.apply,
            receipt_sha256=digest(receipt_path),review_required=True))
    result=dict(applied=args.apply,resources=changed,logical_padding=8,
        settings=settings,source_mask_reapplied=False,final_indexes_refresh_required=args.apply)
    atomic_json(out/('applied.json' if args.apply else 'preview.json'),result)
    print(json.dumps(dict(applied=args.apply,resources=len(changed),poses=sum(len(c) for r in changed for c in r['directions'].values()))))


if __name__=='__main__':main()
