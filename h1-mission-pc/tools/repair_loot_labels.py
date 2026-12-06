"""Fit the loot footer and its pressed sprites to the game's original button rectangles."""
from pathlib import Path
import argparse,hashlib,json
import numpy as np
from PIL import Image,ImageDraw
from mission_assets.ui_restore import draw_labels,fitted_text

SOURCES={12:'6fc56cf51f1960ad87e784bf6986fdec24cc32c65ad18aafba0b36d5ee7f5cd9',
         13:'dcc54b60f68a46f5c20b136908d41b8490e7f6d05a309a093932ba95274b85ee'}


def sha(path):
    """Fingerprint inputs and outputs for deterministic asset review."""
    return hashlib.sha256(path.read_bytes()).hexdigest()


def plate(size,pressed):
    """Rebuild the original rectangular brass bevel without displaced generated glyphs."""
    width,height=size
    # Match the accepted gold/brown palette; both states share identical geometry.
    top,bottom=((126,92,39),(75,52,20)) if pressed else ((194,151,61),(157,112,29))
    image=Image.new('RGBA',size)
    draw=ImageDraw.Draw(image)
    for y in range(height):
        t=y/max(1,height-1)
        color=tuple(round(a*(1-t)+b*t) for a,b in zip(top,bottom))
        draw.line((0,y,width-1,y),fill=color+(255,))
    edge=max(1,round(width/48))
    draw.rectangle((0,0,width-1,height-1),outline=(91,57,12,255),width=edge)
    draw.line((edge,edge,width-edge-1,edge),fill=(234,193,100,255),width=edge)
    draw.line((edge,edge,edge,height-edge-1),fill=(220,176,80,255),width=edge)
    draw.line((edge,height-edge-1,width-edge-1,height-edge-1),fill=(114,73,13,255),width=edge)
    return image


def main():
    """Keep accepted list, frame and opacity, repairing only the three footer controls."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base',type=Path,required=True);parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args();base=args.base.resolve();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    repo=Path(__file__).resolve().parents[2];font=repo/'assets/fonts/NotoSansCJKsc-Regular.otf'
    labels=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))['12']
    originals={i:Image.open(repo/f'assets/mission/images/{i:05d}.png').convert('RGBA') for i in SOURCES}
    previous={i:Image.open(base/'tiles'/(key+'.png')).convert('RGBA') for i,key in SOURCES.items()}
    results={i:im.copy() for i,im in previous.items()};regions={12:[],13:[]}
    def rect(i,values):
        sx,sy=previous[i].width/originals[i].width,previous[i].height/originals[i].height
        return tuple(round(v*(sx if n%2==0 else sy)) for n,v in enumerate(values))
    # The accepted decorative gap between buttons is untouched by old text.
    # Repeat it under the footer, then place all three plates at native coordinates.
    patch=rect(12,[5,80,96,96]);regions[12].append(patch)
    strip=previous[12].crop(rect(12,[31,80,37,96]))
    for x in range(patch[0],patch[2],strip.width):
        width=min(strip.width,patch[2]-x)
        results[12].paste(strip.crop((0,0,width,strip.height)),(x,patch[1]))
    plates=[[6,80,30,93],[38,80,62,93],[70,80,94,93]]
    for index,(label,bounds) in enumerate(zip(labels,plates)):
        text,box,*_=label;x0,y0,x1,y1=box;a,b,c,d=bounds
        assert a<x0<x1<c and b<y0<y1<d
        target=rect(12,bounds);results[12].paste(plate((target[2]-target[0],target[3]-target[1]),False),target[:2])
        src=rect(13,[0,14*(index+1),24,14*(index+1)+13]);regions[13].append(src)
        results[13].paste(plate((src[2]-src[0],src[3]-src[1]),True),src[:2])
        glyph=rect(13,[2,14*(index+1)+2,22,14*(index+1)+11])
        results[13].alpha_composite(fitted_text(text,(glyph[2]-glyph[0],glyph[3]-glyph[1]),font,'white'),glyph[:2])
    results[12]=draw_labels(results[12],originals[12],labels,font)
    resources=[];checks={}
    for i,image in results.items():
        image.putalpha(previous[i].getchannel('A'))
        mask=np.zeros((image.height,image.width),bool)
        for x0,y0,x1,y1 in regions[i]:mask[y0:y1,x0:x1]=True
        assert np.array_equal(np.asarray(image)[~mask],np.asarray(previous[i])[~mask])
        assert np.array_equal(np.asarray(image)[:,:,3],np.asarray(previous[i])[:,:,3])
        image.save(out/f'{i:05d}.png')
        checks[str(i)]=dict(logical=list(originals[i].size),physical=list(image.size),
            changed_regions=regions[i],alpha_unchanged=True,outside_regions_unchanged=True,
            input_sha256=sha(base/'tiles'/(SOURCES[i]+'.png')),output_sha256=sha(out/f'{i:05d}.png'))
        resources.append(dict(id=i,columns=1,rows=1,width=image.width,height=image.height,tiles=[f'{i:05d}.png']))
    report=dict(complete=True,method='Accepted SeedVR artwork; deterministic native button plates and caption alignment',
        model_run=False,labels=labels,button_plates=plates,resources=checks)
    (out/'completion.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (out/'profile.json').write_text(json.dumps(dict(format='h1-mission-texture-profile',version=1,complete=True,resources=resources),indent=2)+'\n',encoding='utf-8')
    print(json.dumps(report,ensure_ascii=False))


if __name__=='__main__':main()
