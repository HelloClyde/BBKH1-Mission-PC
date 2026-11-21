"""Enlarge every live frog pose's lower limbs, so global silhouette scores cannot hide missing feet."""

import argparse
import json
import math
from pathlib import Path

from PIL import Image,ImageDraw

from compare_frog_backgrounds import foot_coverage
from mission_assets.actor_sequences import direction_frames
from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from review_missing_assets import aligned_views


def foot_views(source,candidate,cell=192):
    """Align lower-body coordinates and include all source/new toe extents on two backgrounds."""
    box=source.getchannel('A').getbbox()
    if box is None:raise ValueError('An empty source has no live feet to inspect')
    sx,sy=candidate.width/source.width,candidate.height/source.height
    top=max(0,int(box[1]+(box[3]-box[1])*.6)-3)
    old=source.getchannel('A').crop((0,top,source.width,source.height)).getbbox()
    new=candidate.getchannel('A').crop((0,round(top*sy),candidate.width,candidate.height)).getbbox()
    left,right,bottom=old[0],old[2],top+old[3]
    if new:
        left=min(left,math.floor(new[0]/sx));right=max(right,math.ceil(new[2]/sx))
        bottom=max(bottom,math.ceil((new[3]+round(top*sy))/sy))
    bounds=(max(0,left-3),top,min(source.width,right+3),min(source.height,bottom+3))
    physical=tuple(round(v*(sx if i%2==0 else sy)) for i,v in enumerate(bounds))
    return aligned_views(source.crop(bounds),candidate.crop(physical),cell=cell)


def main():
    """Write a separate foot-view index; these views never replace required whole-body review."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','revisions','out'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',type=int,nargs='+',help='Inspect an explicitly completed subset while other families continue')
    parser.add_argument('--directions',type=int,nargs='+',help='Inspect only changed viewing directions')
    args=parser.parse_args()
    assets,work,revisions,out=[p.resolve() for p in (args.assets,args.work,args.revisions,args.out)]
    records={r['id']:r for r in json.loads((work/'plan.json').read_text())['resources']}
    completed=json.loads((revisions/'completed.json').read_text())
    selected=args.resources or completed['resources']
    if not args.resources and not completed['complete']:parser.error('Finish every frog direction first')
    for rid in selected:
        report=revisions/f'actor-results/{rid:05d}/resource.json'
        if not report.exists() or not json.loads(report.read_text())['complete']:
            parser.error('Finish every direction of each selected family first')
    out.mkdir(parents=True,exist_ok=True);page=None;cases=[];pages=[];scores=[]
    for rid in selected:
        record=records[rid]
        for direction in range(record['virtual']['rows']):
            if args.directions is not None and direction not in args.directions:continue
            folder=revisions/f'actor-results/{rid:05d}/direction-{direction}'
            report=json.loads((folder/'result.json').read_text())
            sources=direction_frames(assets,record['virtual'],direction)
            for pose,source in enumerate(sources):
                if pose==len(sources)-1 or not source.getchannel('A').getbbox():continue
                path=folder/report['rgba'][pose]
                with Image.open(path) as image:
                    image=image.convert('RGBA');views=foot_views(source,image)
                    strict=foot_coverage(source,image);tolerant=foot_coverage(source,image,1)
                if page is None:page=Image.new('RGB',(1728,2100),'#333333');draw=ImageDraw.Draw(page)
                index=len(cases);left=index%3*576;top=index//3*210
                for column,view in enumerate(views):page.paste(view,(left+column*192,top))
                draw.text((left+3,top+194),f'{rid} d{direction} p{pose} source / new gray / new white',fill='white')
                case=dict(id=rid,direction=direction,pose=pose,view='feet',
                    candidate=str(path.relative_to(revisions)),sha256=digest(path),
                    foot_coverage=strict,coverage_tolerance_1logical=tolerant)
                cases.append(case);scores.append(case)
                if len(cases)==30:
                    name=f'feet-{len(pages):03d}.jpg';page.save(out/name,quality=95)
                    pages.append(dict(file=name,sha256=digest(out/name),cases=cases));page=None;cases=[]
    if page is not None:
        page=page.crop((0,0,page.width,math.ceil(len(cases)/3)*210))
        name=f'feet-{len(pages):03d}.jpg';page.save(out/name,quality=95)
        pages.append(dict(file=name,sha256=digest(out/name),cases=cases))
    atomic_json(out/'feet-index.json',dict(format='h1-frog-feet-review',pages=pages,reviewed=False,
        total_live_poses=len(scores),note='Every page needs inspection;whole-body review remains separate'))
    atomic_json(out/'quality.json',dict(poses=scores,
        tolerance_1logical_flags=[r for r in scores if r['coverage_tolerance_1logical']<.9],
        source_mask_used_only_for_qa=True,source_mask_reapplied=False))
    print(json.dumps(dict(pages=len(pages),poses=len(scores),tolerant_flags=sum(r['coverage_tolerance_1logical']<.9 for r in scores))))


if __name__=='__main__':main()
