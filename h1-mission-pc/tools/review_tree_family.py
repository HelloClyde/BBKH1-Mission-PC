"""Render labelled source/before/Tile contact sheets and actual-pixel detail comparisons."""
import argparse,json
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
from restore_tree_family import original_rgba


def composite(image,size):
    """Preview transparency on dark gray so missing holes or backdrop remnants remain visible."""
    image=image.convert('RGBA');image.thumbnail(size,Image.Resampling.LANCZOS)
    result=Image.new('RGB',size,(35,35,35));result.paste(image,((size[0]-image.width)//2,(size[1]-image.height)//2),image)
    return result


def detail_box(image,kind,size=300):
    """Choose one real foreground patch; preserve identical physical coordinates before and after."""
    alpha=np.asarray(image.getchannel('A'));rows,cols=np.nonzero(alpha>200)
    if not len(rows):raise ValueError('Empty review image')
    target_y=int(rows.min()+(rows.max()-rows.min())*(.62 if kind in ('bare','snow_bare') else .32))
    candidates=np.flatnonzero((alpha[max(0,target_y-10):min(image.height,target_y+11)]>200).sum(axis=0)>0)
    center_x=int(np.median(candidates)) if len(candidates) else int(np.median(cols))
    left=max(0,min(image.width-size,center_x-size//2));top=max(0,min(image.height-size,target_y-size//2))
    return left,top,left+size,top+size


def main():
    """Inspect recorded candidates; do not change source, masters, alpha, or gameplay state."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','base','candidate','out']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resource',type=int,action='append');args=parser.parse_args();args.out.mkdir(parents=True,exist_ok=True)
    records=json.loads((args.candidate/'tree-family-completion.json').read_text(encoding='utf-8'))
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    selected=sorted((v for v in records.values() if not args.resource or v['resource_id'] in args.resource),key=lambda r:r['resource_id'])
    reviews=[]
    for page in range((len(selected)+7)//8):
        group=selected[page*8:page*8+8];sheet=Image.new('RGB',(1200,len(group)*330),(25,25,25));draw=ImageDraw.Draw(sheet)
        details=Image.new('RGB',(620,len(group)*330),(25,25,25));dd=ImageDraw.Draw(details)
        light=Image.new('RGB',(800,((len(group)+1)//2)*330),(245,245,245));ld=ImageDraw.Draw(light)
        for row,record in enumerate(group):
            rid=record['resource_id'];original=original_rgba(args.assets/entries[rid]['editable'])
            with Image.open(args.base/record['tile']) as im:before=im.convert('RGBA')
            with Image.open(args.candidate/record['tile']) as im:after=im.convert('RGBA')
            preview=after.copy();preview.thumbnail((390,300),Image.Resampling.LANCZOS)
            lx=(row%2)*400;ly=(row//2)*330
            light.paste(preview,(lx,ly+25),preview);ld.text((lx+5,ly+5),f'{rid} TILE light',fill='black')
            for col,(image,title) in enumerate([(original,'SOURCE'),(before,'BEFORE'),(after,'TILE')]):
                sheet.paste(composite(image,(390,300)),(col*400,row*330+25));draw.text((col*400+5,row*330+5),f'{rid} {title} {record["kind"]}',fill='white')
            box=detail_box(after,record['kind']);reviews.append(dict(resource_id=rid,physical_box=list(box)))
            for col,(image,title) in enumerate([(before,'BEFORE'),(after,'TILE')]):
                details.paste(composite(image.crop(box),(300,300)),(col*310,row*330+25));dd.text((col*310+5,row*330+5),f'{rid} {title} 1:1',fill='white')
        sheet.save(args.out/f'trees-overview-{page+1}.jpg',quality=95);details.save(args.out/f'trees-detail-{page+1}.jpg',quality=96)
        light.save(args.out/f'trees-light-{page+1}.jpg',quality=95)
    (args.out/'review-boxes.json').write_text(json.dumps(reviews,indent=2)+'\n',encoding='utf-8')
    print('Rendered',len(selected),'tree reviews')


if __name__=='__main__':main()
