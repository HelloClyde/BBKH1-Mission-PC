"""Make aligned original/restored contact sheets without treating model completion as acceptance."""

import argparse
import json
import math
from pathlib import Path

from PIL import Image,ImageDraw

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest


def aligned_views(source,candidate,shadow=False,cell=128):
    """Include both contours, preserve common coordinates and expose fringes on gray/white."""
    sx,sy=candidate.width/source.width,candidate.height/source.height
    bounds=source.getchannel('A').getbbox()
    new=candidate.getchannel('A').getbbox()
    if new:
        b=(math.floor(new[0]/sx),math.floor(new[1]/sy),math.ceil(new[2]/sx),math.ceil(new[3]/sy))
        bounds=b if not bounds else (min(b[0],bounds[0]),min(b[1],bounds[1]),max(b[2],bounds[2]),max(b[3],bounds[3]))
    if not bounds:bounds=(0,0,source.width,source.height)
    bounds=(max(0,bounds[0]-3),max(0,bounds[1]-3),min(source.width,bounds[2]+3),min(source.height,bounds[3]+3))
    physical=tuple(round(v*(sx if i%2==0 else sy)) for i,v in enumerate(bounds))
    crops=[source.crop(bounds),candidate.crop(physical),candidate.crop(physical)]
    result=[]
    for index,image in enumerate(crops):
        if shadow:image.putalpha(image.getchannel('A').point(lambda value:round(value*.5)))
        ratio=min(cell/image.width,cell/image.height)
        image=image.resize((max(1,round(image.width*ratio)),max(1,round(image.height*ratio))),
                           Image.Resampling.NEAREST if index==0 else Image.Resampling.LANCZOS)
        bg=100 if index<2 else 240
        board=Image.new('RGBA',(cell,cell),(bg,bg,bg,255))
        board.alpha_composite(image,((cell-image.width)//2,(cell-image.height)//2))
        result.append(board.convert('RGB'))
    return result


def available_cases(work,assets,plan,kind,ids,sampling='directions',reviewed=None,candidate_root=None):
    """Select every completed direction, plus representative action poses and its worst matte."""
    kinds={'shadows':('shadow','matte'),'actors':('actor','actor-alt'),'stills':('misc','primitive')}[kind]
    for record in plan['resources']:
        if record['kind'] not in kinds or (ids and record['id'] not in ids):continue
        if kind=='stills':
            folder=work/'still-results'/f"{record['id']:05d}"
            if not (folder/'resource.json').exists():continue
            report=json.loads((folder/'resource.json').read_text())
            directions=[(0,folder,dict(rgba=report['rgba']))]
        else:
            family='shadow-results' if kind=='shadows' else 'actor-results'
            root=work/family/f"{record['id']:05d}"
            directions=[]
            for direction in range(record['virtual']['rows']):
                folder=root/f'direction-{direction}';path=folder/'result.json'
                if path.exists():directions.append((direction,folder,json.loads(path.read_text())))
            if candidate_root:
                receipt_path=candidate_root/f"completion/{record['id']:05d}/resource.json"
                if receipt_path.exists():
                    receipt=json.loads(receipt_path.read_text())
                    if receipt['record']!=record:raise ValueError('Review assembly plan differs')
                    count=record['virtual']['columns']
                    directions=[(direction,folder,dict(report,quality=receipt['quality'][direction*count:(direction+1)*count]))
                                for direction,folder,report in directions]
        with Image.open(assets/record['source']) as atlas:
            atlas=atlas.convert('RGBA');width,height=record['virtual']['frame_width'],record['virtual']['frame_height']
            chosen=None
            if sampling=='resource':
                chosen={(directions[0][0],0)} if directions else set()
                quality=[(q['iou'],direction,pose) for direction,_,report in directions
                         for pose,q in enumerate(report.get('quality',[])) if q['source_nonempty'] or q['candidate_nonempty']]
                if quality:
                    _,direction,pose=min(quality);chosen.add((direction,pose))
            for direction,folder,report in directions:
                poses=(sorted(pose for d,pose in chosen if d==direction) if chosen is not None else
                       sorted({0,min(3,len(report['rgba'])-1),len(report['rgba'])//2,len(report['rgba'])-1}))
                if chosen is None and report.get('quality'):
                    worst=min(range(len(report['quality'])),key=lambda i:report['quality'][i]['iou'] if report['quality'][i]['source_nonempty'] else 2)
                    poses=sorted(set(poses+[worst]))
                for pose in poses:
                    x,y=pose*width,direction*height
                    source=atlas.crop((x,y,x+width,y+height))
                    path=folder/report['rgba'][pose]
                    checksum=digest(path)
                    if reviewed and (str(path.relative_to(work)),checksum) in reviewed:continue
                    with Image.open(path) as candidate:views=aligned_views(source,candidate.convert('RGBA'),kind=='shadows')
                    yield dict(id=record['id'],direction=direction,pose=pose,
                               candidate=str(path.relative_to(work)),sha256=checksum),views


def main():
    """Keep a hashed page index so the reviewer can record exactly which candidates were seen."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','out'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--kind',choices=['shadows','actors','stills'],required=True)
    parser.add_argument('--sampling',choices=['directions','resource'],default='directions',
                        help='Resource samples first and worst matte;direction samples also inspect pose changes')
    parser.add_argument('--resources',type=int,nargs='+')
    parser.add_argument('--candidate',type=Path,help='Include each direction worst matte from completed assembly receipts')
    parser.add_argument('--exclude-reviewed',type=Path,nargs='+',default=[],
                        help='Reuse hashed cases from indexes already marked visually reviewed')
    args=parser.parse_args();work=args.work.resolve();assets=args.assets.resolve();out=args.out.resolve()
    out.mkdir(parents=True,exist_ok=True);plan=json.loads((work/'plan.json').read_text())
    reviewed=set()
    for path in args.exclude_reviewed:
        previous=json.loads(path.read_text())
        for old_page in previous['pages']:
            if previous.get('reviewed') or old_page.get('reviewed'):
                if digest(path.parent/old_page['file'])!=old_page['sha256']:
                    raise ValueError('Previously reviewed page changed')
                reviewed.update((c['candidate'],c['sha256']) for c in old_page['cases'])
    page=None;cases=[];pages=[]
    for record,views in available_cases(work,assets,plan,args.kind,args.resources,args.sampling,reviewed,args.candidate):
        if page is None:page=Image.new('RGB',(1536,1752),'#333333');draw=ImageDraw.Draw(page)
        index=len(cases);left=index%4*384;top=index//4*146
        for column,image in enumerate(views):page.paste(image,(left+column*128,top))
        draw.text((left+2,top+130),f"{record['id']} d{record['direction']} p{record['pose']} source / SeedVR / light",fill='white')
        cases.append(record)
        if len(cases)==48:
            name=f'{args.kind}-{len(pages):03d}.jpg';page.save(out/name,quality=94)
            pages.append(dict(file=name,sha256=digest(out/name),cases=cases));page=None;cases=[]
    if page is not None:
        page=page.crop((0,0,page.width,math.ceil(len(cases)/4)*146))
        name=f'{args.kind}-{len(pages):03d}.jpg';page.save(out/name,quality=94)
        pages.append(dict(file=name,sha256=digest(out/name),cases=cases))
    atomic_json(out/(args.kind+'-index.json'),dict(format='h1-omission-review-pages',kind=args.kind,sampling=args.sampling,
        pages=pages,reviewed=False,note='Aligned source/SeedVR gray/SeedVR white;each page requires visual review'))
    print(json.dumps(dict(pages=len(pages),cases=sum(len(p['cases']) for p in pages))),flush=True)


if __name__=='__main__':main()
