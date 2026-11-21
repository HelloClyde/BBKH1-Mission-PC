"""Supplement locally missing white-background foreground from frozen SeedVR RGB."""

import argparse
import json
from pathlib import Path

from PIL import Image

from mission_assets.actor_mattes import retain_white_background_foreground
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_pack import digest
from mission_assets.temporal import inferred_cutout,place_cutout


def main():
    """Retain the original BiRef alpha and previous cutout; never use the old sprite mask."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--revisions',type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+',required=True)
    args=parser.parse_args();root=args.revisions.resolve()
    if not (root/'completed.json').exists():parser.error('Use a completed independent revision cohort')
    cohort=json.loads((root/'completed.json').read_text())
    if not cohort['complete']:parser.error('Freeze the revision producer first')
    if not set(args.resources)<=set(cohort['resources']):parser.error('Unknown resource in cohort')
    saved=root/'white-matte-recovery.json'
    if saved.exists():
        previous=json.loads(saved.read_text())
        if previous['resources']!=args.resources:parser.error('Existing recovery has a different resource selection')
        for item in previous['changes']:
            path=root/f'actor-results/{item["id"]:05d}/direction-{item["direction"]}/rgba/{item["pose"]:03d}.png'
            if digest(path)!=item['sha256']:raise ValueError('Recovered frame changed')
        print(json.dumps(dict(reused=True,changed_poses=len(previous['changes']))));return
    changes=[]
    for rid in args.resources:
        resource=root/f'actor-results/{rid:05d}';metadata=json.loads((resource/'resource.json').read_text())
        directions=[]
        for direction in range(metadata['record']['virtual']['rows']):
            folder=resource/f'direction-{direction}';report=json.loads((folder/'result.json').read_text())
            if report.get('background_rgb')!=[255,255,255]:parser.error('This recovery requires a recorded white background')
            identity=json.loads((folder/'identity.json').read_text());details=[]
            for pose,name in enumerate(report['rgba']):
                current=folder/name
                with Image.open(folder/f'restored-rgb/{pose:03d}.png') as image:rgb=image.convert('RGB')
                with Image.open(folder/f'inferred-alpha/{pose:03d}.png') as image:raw=image.convert('L')
                alpha,info=retain_white_background_foreground(rgb,raw)
                tile=place_cutout(inferred_cutout(rgb,alpha,(255,255,255)),report['output_size'],identity['geometry']['physical'])
                with Image.open(current) as image:changed=image.convert('RGBA').tobytes()!=tile.tobytes()
                if changed:
                    backup=root/f'rejected/white-semantic-alpha-v1/{rid:05d}/direction-{direction}'/name
                    if backup.exists():raise ValueError('Previous recovery changed; inspect before replacing')
                    assert current.resolve().is_relative_to(resource) and backup.resolve().is_relative_to(root/'rejected')
                    backup.parent.mkdir(parents=True,exist_ok=True);before=digest(current);current.rename(backup)
                    atomic_png(tile,current);changes.append(dict(id=rid,direction=direction,pose=pose,before_sha256=before,sha256=digest(current),**info))
                details.append(dict(pose=pose,**info))
            report['white_background_matte_recovery']=dict(poses=details,original_mask_used=False)
            atomic_json(folder/'result.json',report);directions.append(report)
        metadata['directions']=directions;atomic_json(resource/'resource.json',metadata)
    atomic_json(root/'white-matte-recovery.json',dict(changes=changes,resources=args.resources,source_mask_reapplied=False,review_required=True))
    print(json.dumps(dict(changed_poses=len(changes),review_required=True)))


if __name__=='__main__':main()
