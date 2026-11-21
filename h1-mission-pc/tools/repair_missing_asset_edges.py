"""Repair diagnosed still borders and keep portrait foregrounds from a single SeedVR RGB."""

import argparse
import json
from pathlib import Path
import shutil
import time

from PIL import Image

from complete_missing_assets import original_direction,frame_target
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_edges import border_streaks
from mission_assets.omission_pack import assemble_resource,digest
from mission_assets.omission_portraits import restore_portrait
from mission_assets.omission_stills import restore_still
from merge_surface_profile import copy_immutable
from pack_missing_assets import pack_one


def retire_directory(source,destination,source_root,destination_root):
    """Move only this task's explicitly scoped old candidate, retaining it for comparison."""
    source,destination=source.resolve(),destination.resolve()
    assert source.is_relative_to(source_root.resolve()) and source!=source_root.resolve()
    assert destination.is_relative_to(destination_root.resolve()) and destination!=destination_root.resolve()
    assert not source.is_symlink() and not destination.exists()
    destination.parent.mkdir(parents=True,exist_ok=True)
    source.rename(destination)


def main():
    """Rebuild only diagnosed artifacts/portraits; never install or modify original assets."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','candidate','pack','comfy-input'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+')
    args=parser.parse_args()
    assets,work,candidate,pack=[p.resolve() for p in (args.assets,args.work,args.candidate,args.pack)]
    if work.parent!=candidate.parent or any(p.is_relative_to(assets) for p in (work,candidate,pack)):
        parser.error('Use sibling task work/candidate directories and independent native candidates')
    if json.loads((pack/'pack-index.json').read_text())['format']!='h1-omission-native-candidates':
        parser.error('This is not a native candidate directory')
    plan=json.loads((work/'plan.json').read_text())
    images={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries'] if e['type']==1}
    targets=[];repair_plan_path=work/'edge-repair-plan.json'
    saved=json.loads(repair_plan_path.read_text()) if repair_plan_path.exists() else None
    saved_ids=set(saved['ids']) if saved else None
    if saved and args.resources and set(args.resources)!=saved_ids:
        parser.error('The durable correction scope already exists;resume it unchanged')
    for record in plan['resources']:
        if record['kind']!='misc':continue
        if saved_ids is not None and record['id'] not in saved_ids:continue
        if saved_ids is None and args.resources and record['id'] not in args.resources:continue
        folder=work/'still-results'/f"{record['id']:05d}"
        previous=json.loads((folder/'resource.json').read_text())
        source=original_direction(assets,record,0)[0]
        with Image.open(folder/previous['rgba'][0]) as image:flags=border_streaks(source,image.convert('RGBA'))
        if saved_ids is not None:
            targets.append((record,saved['reasons'].get(str(record['id']),[])))
        elif 3000<=record['id']<4000 or flags:targets.append((record,flags))
    state_dir=work/'edge-repair-state';state_dir.mkdir(exist_ok=True)
    client=IndependentBatchClient(args.comfy_input);client.allow_own_queue=True
    done=[];rejected=work.parent/'rejected/still-edges-v1'
    if not saved:atomic_json(repair_plan_path,dict(ids=[r['id'] for r,_ in targets],
        reasons={str(r['id']):flags for r,flags in targets},complete=False))
    for record,flags in targets:
        rid=record['id'];state_path=state_dir/f'{rid:05d}.json'
        if state_path.exists():
            previous=json.loads(state_path.read_text())
            if previous.get('complete'):
                if digest(candidate/f'completion/{rid:05d}/resource.json')!=previous['receipt_sha256']:
                    raise ValueError('Corrected candidate changed')
                done.append(previous);continue
        source=original_direction(assets,record,0)[0]
        portrait=3000<=rid<4000
        revision=work/('portrait-revisions' if portrait else 'still-revisions')/f'{rid:05d}'
        result_path=revision/'resource.json'
        if result_path.exists():
            result=json.loads(result_path.read_text())
            if result['record']!=record:raise ValueError('Revision plan changed')
            if any(digest(revision/p)!=h for p,h in result['sha256'].items()):raise ValueError('Revision pixels changed')
        else:
            image,report=(restore_portrait(source,frame_target(record),work/'still-cache',client) if portrait else
                restore_still(source,frame_target(record),work/'still-cache',client,external_padding=16))
            report['border_streaks_after']=border_streaks(source,image)
            name='rgba/000-000.png';atomic_png(image,revision/name)
            result=dict(record=record,rgba=[name],restorations=[report],sha256={name:digest(revision/name)},
                        complete=True,review_required=True)
            atomic_json(result_path,result)
        with Image.open(revision/result['rgba'][0]) as image:remaining=border_streaks(source,image.convert('RGBA'))
        if remaining:
            atomic_json(state_path,dict(id=rid,complete=False,residual_border_flags=remaining,review_required=True))
            print(f'RESIDUAL border id={rid}: {remaining}',flush=True)
            continue
        # Wait for the preparation process to finish owning the previous candidate.
        while rid not in {r['id'] for r in json.loads((pack/'pack-index.json').read_text())['resources']}:
            time.sleep(30)
        backup=rejected/f'{rid:05d}';canonical=work/'still-results'/f'{rid:05d}'
        desired=result['sha256'][result['rgba'][0]]
        current=digest(canonical/result['rgba'][0]) if canonical.exists() else None
        if current!=desired:
            if canonical.exists():retire_directory(canonical,backup/'work',work/'still-results',rejected)
            shutil.copytree(revision,canonical,copy_function=copy_immutable)
        old_folder=candidate/'completion'/f'{rid:05d}'
        if old_folder.exists():
            old=json.loads((old_folder/'resource.json').read_text())
            if old['input_sha256'].get(f'still-results/{rid:05d}/{result["rgba"][0]}')!=desired:
                retire_directory(old_folder,backup/'candidate',candidate/'completion',rejected)
        receipt=assemble_resource(work,assets,candidate,record)
        receipt_sha=digest(candidate/f'completion/{rid:05d}/resource.json')
        native_report=pack/f'{rid:05d}.h1tx.json'
        if native_report.exists() and json.loads(native_report.read_text())['receipt_sha256']!=receipt_sha:
            native_retired=pack/'rejected/still-edges-v1';native_retired.mkdir(parents=True,exist_ok=True)
            for suffix in ('.h1tx','.h1tx.json'):
                src=(pack/(f'{rid:05d}'+suffix)).resolve();dst=(native_retired/(f'{rid:05d}'+suffix)).resolve()
                assert src.is_relative_to(pack) and dst.is_relative_to(native_retired) and not dst.exists()
                src.rename(dst)
        native=pack_one(candidate,record,images[rid]['image'],pack)
        item=dict(id=rid,complete=True,receipt_sha256=receipt_sha,native=native,previous_border_flags=flags,
            method=result['restorations'][0]['method'],review_required=True,installed=False)
        atomic_json(state_path,item);done.append(item)
        print(f'CORRECTED {len(done)}/{len(targets)} id={rid}',flush=True)
        atomic_json(work/'edge-repair-progress.json',dict(completed=len(done),total=len(targets),complete=False,review_required=True))
    atomic_json(work/'edge-repairs-completed.json',dict(complete=len(done)==len(targets),resources=done,
        expected=len(targets),review_required=True,final_native_index_replay_required=True))


if __name__=='__main__':main()
