"""Supplement locally missing foreground from frozen SeedVR RGB and its recorded background."""

import argparse
import json
from pathlib import Path

from PIL import Image

from mission_assets.actor_mattes import retain_white_background_foreground,retain_contrast_background_foreground,retain_chromatic_foreground
from mission_assets.actor_sequences import direction_frames
from mission_assets.omission_mattes import rectangular_guard
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_pack import digest
from mission_assets.temporal import inferred_cutout,place_cutout


def main():
    """Retain the original BiRef alpha and previous cutout; never use the old sprite mask."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--revisions',type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+',required=True)
    parser.add_argument('--directions',type=int,nargs='+',help='Only revise explicitly selected directions')
    parser.add_argument('--background-rgb',type=int,nargs=3,default=[255,255,255],help='Require this exact recorded model-input background')
    parser.add_argument('--minimum-contrast',type=int,default=80,help='Foreground core threshold;lower values require separate visual review')
    parser.add_argument('--assets',type=Path,help='Immutable originals, required only for the optional loose rectangle guard')
    parser.add_argument('--padding',type=int,help='Original bounding rectangle plus this many logical pixels; never the old silhouette')
    args=parser.parse_args();root=args.revisions.resolve()
    if args.padding is not None and (args.padding<0 or args.assets is None):parser.error('Padding requires immutable --assets and a nonnegative value')
    if not (root/'completed.json').exists():parser.error('Use a completed independent revision cohort')
    cohort=json.loads((root/'completed.json').read_text())
    if not cohort['complete']:parser.error('Freeze the revision producer first')
    if not set(args.resources)<=set(cohort['resources']):parser.error('Unknown resource in cohort')
    saved=root/('white-matte-recovery.json' if args.background_rgb==[255,255,255] else 'contrast-matte-recovery.json')
    if saved.exists():
        previous=json.loads(saved.read_text())
        if previous['resources']!=args.resources:parser.error('Existing recovery has a different resource selection')
        if previous.get('directions')!=args.directions or previous.get('minimum_contrast',80)!=args.minimum_contrast or previous.get('background_rgb',[255,255,255])!=args.background_rgb:
            parser.error('Existing recovery has different matting settings')
        if previous.get('logical_padding')!=args.padding:parser.error('Existing recovery has a different padding guard')
        for item in previous['changes']:
            path=root/f'actor-results/{item["id"]:05d}/direction-{item["direction"]}/rgba/{item["pose"]:03d}.png'
            if digest(path)!=item['sha256']:raise ValueError('Recovered frame changed')
        print(json.dumps(dict(reused=True,changed_poses=len(previous['changes']))));return
    changes=[]
    for rid in args.resources:
        resource=root/f'actor-results/{rid:05d}';metadata=json.loads((resource/'resource.json').read_text())
        if args.padding is not None:
            if digest(args.assets/metadata['record']['source'])!=metadata['record']['source_sha256']:
                raise ValueError('Immutable original changed before rectangle guard')
        directions=[]
        for direction in range(metadata['record']['virtual']['rows']):
            folder=resource/f'direction-{direction}';report=json.loads((folder/'result.json').read_text())
            if args.directions is not None and direction not in args.directions:
                directions.append(report);continue
            identity=json.loads((folder/'identity.json').read_text());details=[]
            recorded=report.get('background_rgb');identity_background=identity.get('background_rgb')
            if recorded!=identity_background:parser.error('Report and model-input identity backgrounds differ')
            if (recorded if recorded is not None else [127,127,127])!=args.background_rgb:
                parser.error('Recovery requires the explicitly selected recorded background')
            sources=direction_frames(args.assets,metadata['record']['virtual'],direction) if args.padding is not None else None
            empty_poses=set(report.get('empty_source_slot_guard',{}).get('poses',[]))
            empty_poses.update(i for i,q in enumerate(report.get('quality',[])) if not q['source_nonempty'])
            for pose,name in enumerate(report['rgba']):
                current=folder/name
                if pose in empty_poses:
                    with Image.open(current) as image:
                        if image.getchannel('A').getbbox():parser.error('Clear absent logical source slots before matte recovery')
                    details.append(dict(pose=pose,empty_logical_slot_preserved=True,original_mask_used=False))
                    continue
                with Image.open(folder/f'restored-rgb/{pose:03d}.png') as image:rgb=image.convert('RGB')
                with Image.open(folder/f'inferred-alpha/{pose:03d}.png') as image:raw=image.convert('L')
                if recorded is None and report.get('rgb_chroma_matte_revision',{}).get('version')==3:
                    # Keep every previously recovered colored component. Reconstruct
                    # from immutable model RGB/raw alpha and prove the frozen baseline.
                    raw,_=retain_chromatic_foreground(rgb,raw)
                    baseline=place_cutout(inferred_cutout(rgb,raw,127),report['output_size'],identity['geometry']['physical'])
                    with Image.open(current) as image:
                        if image.convert('RGBA').tobytes()!=baseline.tobytes():raise ValueError('Frozen V3 matte cannot be reconstructed exactly')
                if args.background_rgb==[255,255,255]:alpha,info=retain_white_background_foreground(rgb,raw,args.minimum_contrast)
                else:alpha,info=retain_contrast_background_foreground(rgb,raw,args.background_rgb,args.minimum_contrast)
                tile=place_cutout(inferred_cutout(rgb,alpha,tuple(args.background_rgb)),report['output_size'],identity['geometry']['physical'])
                if sources is not None:tile=rectangular_guard(tile,sources[pose],args.padding)
                with Image.open(current) as image:changed=image.convert('RGBA').tobytes()!=tile.tobytes()
                if changed:
                    backup=root/f'rejected/contrast-semantic-alpha-v1/{rid:05d}/direction-{direction}'/name
                    if backup.exists():raise ValueError('Previous recovery changed; inspect before replacing')
                    assert current.resolve().is_relative_to(resource) and backup.resolve().is_relative_to(root/'rejected')
                    backup.parent.mkdir(parents=True,exist_ok=True);before=digest(current);current.rename(backup)
                    atomic_png(tile,current);changes.append(dict(id=rid,direction=direction,pose=pose,before_sha256=before,sha256=digest(current),**info))
                details.append(dict(pose=pose,**info))
            key='white_background_matte_recovery' if args.background_rgb==[255,255,255] else 'contrast_background_matte_recovery'
            for metric in ('quality','foot_quality'):
                if metric in report:report[metric+'_before_matte_recovery']=report.pop(metric)
            report[key]=dict(poses=details,original_mask_used=False,minimum_contrast=args.minimum_contrast,background_rgb=args.background_rgb,logical_padding=args.padding)
            atomic_json(folder/'result.json',report);directions.append(report)
        metadata['directions']=directions;atomic_json(resource/'resource.json',metadata)
    atomic_json(saved,dict(changes=changes,resources=args.resources,directions=args.directions,
        minimum_contrast=args.minimum_contrast,background_rgb=args.background_rgb,logical_padding=args.padding,source_mask_reapplied=False,review_required=True))
    print(json.dumps(dict(changed_poses=len(changes),review_required=True)))


if __name__=='__main__':main()
