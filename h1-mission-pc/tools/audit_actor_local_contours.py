"""Find localized limb/weapon omissions that a whole-body overlap score can hide."""

import argparse
import json
import math
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import label, maximum_filter

from mission_assets.actor_sequences import direction_frames
from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from review_missing_assets import aligned_views


def local_coverage(source, candidate, tolerance=1):
    """Compare logical regions for review only; never produce or return an output matte."""
    original = np.asarray(source.getchannel('A')) > 32
    restored = np.asarray(candidate.getchannel('A').resize(source.size, Image.Resampling.BOX)) > 32
    expanded = maximum_filter(restored, size=2*tolerance+1, mode='constant')
    box = source.getchannel('A').getbbox()
    if box is None:
        return []
    regions = []
    left, top, right, bottom = box
    for row in range(4):
        for column in range(4):
            x0=round(left+(right-left)*column/4);x1=round(left+(right-left)*(column+1)/4)
            y0=round(top+(bottom-top)*row/4);y1=round(top+(bottom-top)*(row+1)/4)
            mask=original[y0:y1,x0:x1];pixels=int(mask.sum())
            if pixels<24:continue
            recall=float((mask & expanded[y0:y1,x0:x1]).sum()/pixels)
            if recall<.70:
                regions.append(dict(kind='region',box=[x0,y0,x1,y1],source_pixels=pixels,recall=recall))
    components,count=label(original)
    for index in range(1,count+1):
        mask=components==index;pixels=int(mask.sum())
        if pixels<24:continue
        recall=float((mask & expanded).sum()/pixels)
        if recall<.75:
            ys,xs=np.nonzero(mask)
            regions.append(dict(kind='detached-component',box=[int(xs.min()),int(ys.min()),int(xs.max())+1,int(ys.max())+1],source_pixels=pixels,recall=recall))
    return regions


def main():
    """Scan frozen ready resources and retain exact frame hashes for localized visual QA."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','out'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resources',nargs='+',type=int)
    args=parser.parse_args();assets,work,out=[p.resolve() for p in (args.assets,args.work,args.out)]
    out.mkdir(parents=True,exist_ok=True)
    plan=json.loads((work/'plan.json').read_text());records=[r for r in plan['resources'] if r['kind'] in ('actor','actor-alt') and (not args.resources or r['id'] in args.resources)]
    flags=[];checked=[];page=None;cases=[];pages=[]
    for record in records:
        rid=record['id'];root=work/f'actor-results/{rid:05d}'
        if not (root/'resource.json').exists():continue
        count=0;pose_hashes={}
        for direction in range(record['virtual']['rows']):
            folder=root/f'direction-{direction}';report=json.loads((folder/'result.json').read_text())
            for pose,source in enumerate(direction_frames(assets,record['virtual'],direction)):
                path=folder/report['rgba'][pose]
                pose_hashes[str(path.relative_to(work))]=digest(path)
                with Image.open(path) as image:
                    candidate=image.convert('RGBA');regions=local_coverage(source,candidate)
                    if regions:views=aligned_views(source,candidate,cell=192)
                count+=1
                if not regions:continue
                case=dict(id=rid,direction=direction,pose=pose,candidate=str(path.relative_to(work)),sha256=pose_hashes[str(path.relative_to(work))],regions=regions)
                flags.append(case)
                if page is None:page=Image.new('RGB',(1728,2100),'#333333');draw=ImageDraw.Draw(page)
                index=len(cases);left=index%3*576;top=index//3*210
                for column,view in enumerate(views):page.paste(view,(left+column*192,top))
                draw.text((left+3,top+194),f'{rid} d{direction} p{pose} source / new / white',fill='white')
                cases.append(case)
                if len(cases)==30:
                    name=f'contours-{len(pages):03d}.jpg';page.save(out/name,quality=95)
                    pages.append(dict(file=name,sha256=digest(out/name),cases=cases));page=None;cases=[]
        checked.append(dict(id=rid,poses=count,input_sha256=pose_hashes,source_sha256=record['source_sha256']))
        print(f'LOCAL_CONTOURS id={rid} poses={count} flags={sum(c["id"]==rid for c in flags)}',flush=True)
    if page is not None:
        page=page.crop((0,0,page.width,math.ceil(len(cases)/3)*210))
        name=f'contours-{len(pages):03d}.jpg';page.save(out/name,quality=95)
        pages.append(dict(file=name,sha256=digest(out/name),cases=cases))
    atomic_json(out/'contours-index.json',dict(format='h1-local-contour-review',pages=pages,checked=checked,reviewed=False,source_mask_used_only_for_qa=True,source_mask_reapplied=False))
    print(json.dumps(dict(resources=len(checked),poses=sum(r['poses'] for r in checked),flags=len(flags),pages=len(pages))))


if __name__=='__main__':main()
