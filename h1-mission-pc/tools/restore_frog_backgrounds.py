"""Restore selected actor families with their verified contrasting SeedVR input backgrounds."""

import argparse
import json
from pathlib import Path
import shutil

from PIL import Image

from compare_frog_backgrounds import foot_coverage
from mission_assets.actor_sequences import direction_frames,restore_direction,make_comparison
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_pack import digest,matte_quality
from mission_assets.restoration_policy import load_policy


def copy_completed_pilot(source,target):
    """Reuse only complete pilot jobs and byte-identical frames, avoiding duplicate GPU work."""
    if target.exists() or not (source/'result.json').exists():return
    report=json.loads((source/'result.json').read_text())
    if not all((source/name).exists() for name in report['rgba']):raise ValueError('Pilot frames missing')
    shutil.copytree(source,target)
    for path in source.rglob('*'):
        if path.is_file() and digest(path)!=digest(target/path.relative_to(source)):
            raise ValueError('Copied pilot changed')


def main():
    """Keep replacements separate until every new pose is reviewed and producer caches freeze."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','out','pilot-root','comfy-input'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--extra-pilot-root',type=Path,nargs='*',default=[])
    parser.add_argument('--resources',type=int,nargs='+',help='Limit a revision cohort to explicit policy overrides')
    parser.add_argument('--inherit-canonical',action='store_true',help='Reuse frozen complete canonical directions with the selected recorded background')
    parser.add_argument('--clear-empty-poses',action='store_true',help='Clear generated pixels only where the original logical pose is entirely absent')
    args=parser.parse_args()
    assets,work,out,pilots=[p.resolve() for p in (args.assets,args.work,args.out,args.pilot_root)]
    if out.is_relative_to(assets) or out.is_relative_to(work/'actor-results'):
        parser.error('Use an independent revision directory')
    plan=json.loads((work/'plan.json').read_text());records={r['id']:r for r in plan['resources']}
    policy=load_policy();backgrounds=policy['actor_background_rgb'];ids=sorted(args.resources or map(int,backgrounds))
    if any(str(rid) not in backgrounds or rid not in records for rid in ids):
        parser.error('Select existing actor background overrides only')
    atomic_json(out/'completed.json',dict(resources=[],complete=False,
        planned_resources=ids,review_required=True,canonical_candidates_unchanged=True))
    client=IndependentBatchClient(args.comfy_input);client.allow_own_queue=True
    completed=[]
    for rid in ids:
        record=records[rid];directions=[]
        for direction in range(record['virtual']['rows']):
            target=out/f'actor-results/{rid:05d}/direction-{direction}'
            color=policy.get('actor_direction_background_rgb',{}).get(str(rid),{}).get(str(direction),backgrounds[str(rid)])
            color_name='neutral' if color is None else 'white' if color==[255,255,255] else 'navy'
            if args.inherit_canonical:
                original=work/f'actor-results/{rid:05d}/direction-{direction}'
                identity=original/'identity.json'
                if identity.exists() and (work/f'actor-chroma-state-v3/{rid:05d}.json').exists():
                    saved=json.loads(identity.read_text())
                    if saved['layout']==record['virtual'] and saved.get('background_rgb')==color:
                        copy_completed_pilot(original,target)
            for pilot_root in [pilots,*args.extra_pilot_root]:
                pilot=pilot_root/f'{color_name}/actor-results/{rid:05d}/direction-{direction}'
                copy_completed_pilot(pilot,target)
            result=restore_direction(assets,out/'actor-results',record['virtual'],direction,(2560,1440),client,4,
                background_rgb=color)
            sources=direction_frames(assets,record['virtual'],direction);quality=[];feet=[];cleared=[]
            for pose,name in enumerate(result['rgba']):
                with Image.open(target/name) as image:
                    image=image.convert('RGBA')
                if args.clear_empty_poses and not sources[pose].getchannel('A').getbbox() and image.getchannel('A').getbbox():
                    backup=out/f'rejected/empty-source-slots/{rid:05d}/direction-{direction}'/name
                    assert (target/name).resolve().is_relative_to(out.resolve()) and backup.resolve().is_relative_to((out/'rejected').resolve())
                    if backup.exists():raise ValueError('Previous empty-slot revision exists')
                    backup.parent.mkdir(parents=True,exist_ok=True);(target/name).rename(backup)
                    image=Image.new('RGBA',image.size);atomic_png(image,target/name);cleared.append(pose)
                quality.append(matte_quality(sources[pose],image))
                feet.append(dict(pose=pose,foot_coverage=foot_coverage(sources[pose],image)))
            if cleared:
                result['empty_source_slot_guard']=dict(poses=cleared,source_mask_reapplied=False,
                    method='Entire source logical pose absent;remove generated ghost only')
                make_comparison(sources,[Image.open(target/name).convert('RGBA') for name in result['rgba']],target/'comparison.png')
            result.update(quality=quality,foot_quality=feet,review_required=True)
            atomic_json(target/'result.json',result);directions.append(result)
            print(f'FROG_BACKGROUND id={rid} background={color_name} direction={direction+1}/8 seed={result["seed_prompt_id"]}',flush=True)
            atomic_json(out/'progress.json',dict(completed_ids=completed,current=rid,direction=direction+1,
                total_resources=len(ids),complete=False,review_required=True))
        atomic_json(out/f'actor-results/{rid:05d}/resource.json',dict(record=record,directions=directions,
            complete=True,review_required=True,background_rgb=backgrounds[str(rid)],
            direction_background_rgb=policy.get('actor_direction_background_rgb',{}).get(str(rid),{})))
        completed.append(rid)
    atomic_json(out/'completed.json',dict(resources=completed,complete=completed==ids,
        method='Ordered SeedVR held4 context + per-family contrasting background + fresh BiRefNet alpha',
        backgrounds=backgrounds,
        source_mask_reapplied=False,review_required=True,canonical_candidates_unchanged=True))


if __name__=='__main__':main()
