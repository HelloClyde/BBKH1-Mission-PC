"""Test contrasting backgrounds on real ordered SeedVR frog sequences, retaining each stage."""

import argparse
import json
from pathlib import Path

import numpy as np
from PIL import Image

from mission_assets.actor_sequences import direction_frames,restore_direction
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json


def foot_coverage(source,candidate,tolerance_logical=0):
    """Measure the lower source region for QA only; original alpha is never returned as artwork."""
    box=source.getchannel('A').getbbox()
    if not box:return None
    reference=np.asarray(source.getchannel('A').resize(candidate.size,Image.Resampling.NEAREST))>32
    restored=np.asarray(candidate.getchannel('A'))>32
    if tolerance_logical:
        from scipy.ndimage import maximum_filter
        import math
        rx=math.ceil(tolerance_logical*candidate.width/source.width)
        ry=math.ceil(tolerance_logical*candidate.height/source.height)
        restored=maximum_filter(restored,size=(2*ry+1,2*rx+1),mode='constant')
    y0=round((box[1]+(box[3]-box[1])*.7)*candidate.height/source.height)
    y1=round(box[3]*candidate.height/source.height)
    total=reference[y0:y1].sum();intersection=(reference[y0:y1]&restored[y0:y1]).sum()
    return float(intersection/max(1,total))


def main():
    """Keep pilots outside canonical candidates, allowing unrelated omission jobs to continue."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','out','comfy-input'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--cases',nargs='+',default=['3311:5','3316:3'],help='Original actor-ID:direction pairs')
    parser.add_argument('--colors',nargs='+',choices=['magenta','navy','white'],default=['magenta','navy'])
    args=parser.parse_args()
    assets,work,out=[p.resolve() for p in (args.assets,args.work,args.out)]
    if out.is_relative_to(assets) or out.is_relative_to(work/'actor-results'):
        parser.error('Use an independent pilot directory')
    plan=json.loads((work/'plan.json').read_text());records={r['id']:r for r in plan['resources']}
    client=IndependentBatchClient(args.comfy_input);client.allow_own_queue=True
    colors={'magenta':(192,24,160),'navy':(16,24,64),'white':(255,255,255)}
    cases=[tuple(map(int,value.split(':'))) for value in args.cases]
    if any(rid not in records or not 0<=direction<records[rid]['virtual']['rows'] for rid,direction in cases):
        parser.error('Unknown actor/direction pilot')
    results=[]
    for color_name in args.colors:
        color=colors[color_name]
        for rid,direction in cases:
            record=records[rid];folder=out/color_name/'actor-results'
            report=restore_direction(assets,folder,record['virtual'],direction,(2560,1440),client,4,background_rgb=color)
            root=folder/f'{rid:05d}/direction-{direction}'
            source=direction_frames(assets,record['virtual'],direction)
            quality=[]
            for pose,name in enumerate(report['rgba']):
                with Image.open(root/name) as image:score=foot_coverage(source[pose],image.convert('RGBA'))
                quality.append(dict(pose=pose,foot_coverage=score))
            item=dict(id=rid,direction=direction,background=color_name,background_rgb=list(color),
                folder=str(root),quality=quality,source_mask_reapplied=False,review_required=True)
            results.append(item)
            atomic_json(out/'results.json',dict(complete=len(results)==len(args.colors)*len(cases),pilots=results,review_required=True))
            print(f'FROG_BACKGROUND {color_name} id={rid} direction={direction} '+json.dumps(quality),flush=True)


if __name__=='__main__':main()
