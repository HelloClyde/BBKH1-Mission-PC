"""Pack the accepted GPT-generated UI sprites into a small source-coordinate H1TX atlas."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
from PIL import Image

LOGICAL_SIZE=(60,120)
DENSITY=6
# Fixed cell roles in the accepted 3-column/6-row generated sheet.
SPRITES=[('label',0,(0,0,54,12)),('plate',1,(0,16,51,23)),
         ('minus',2,(0,40,23,21)),('plus',3,(24,40,23,21)),
         ('minus_pressed',4,(0,64,23,21)),('plus_pressed',5,(24,64,23,21))]
SPRITES += [(str(digit),6+digit,((digit%6)*10,88+(digit//6)*16,10,14)) for digit in range(10)]
SPRITES += [('percent',16,(40,104,12,14))]


def pack(source, output, label=None):
    """Keep the new model alpha, resize in premultiplied RGBA, and add transparent gutters."""
    sheet=Image.open(source).convert('RGBA')
    atlas=Image.new('RGBA',tuple(v*DENSITY for v in LOGICAL_SIZE))
    layout=[]
    for name,index,(x,y,width,height) in SPRITES:
        col,row=index%3,index//3
        cell=(col*sheet.width//3,row*sheet.height//6,(col+1)*sheet.width//3,(row+1)*sheet.height//6)
        sprite=Image.open(label).convert('RGBA') if name=='label' and label else sheet.crop(cell)
        input_name=Path(label).name if name=='label' and label else Path(source).name
        if name=='label' and label:cell=(0,0,sprite.width,sprite.height)
        # Bounds ignore only near-invisible alpha for alignment, with a margin;
        # retained pixels keep the generated alpha instead of a source-image mask.
        bounds=sprite.getchannel('A').point(lambda a:255 if a>=12 else 0).getbbox()
        if bounds is None:raise ValueError('Missing generated sprite: '+name)
        margin=4
        box=(max(0,bounds[0]-margin),max(0,bounds[1]-margin),
             min(sprite.width,bounds[2]+margin),min(sprite.height,bounds[3]+margin))
        cropped=sprite.crop(box)
        target=(width*DENSITY,height*DENSITY)
        if name.isdigit() or name=='percent':
            # Uniform cap height with centered serif glyphs, no font substitution.
            available=(target[0]-DENSITY,target[1]-2*DENSITY)
            scale=min(available[0]/cropped.width,available[1]/cropped.height)
            size=(max(1,round(cropped.width*scale)),max(1,round(cropped.height*scale)))
            glyph=cropped.convert('RGBa').resize(size,Image.Resampling.LANCZOS).convert('RGBA')
            packed=Image.new('RGBA',target)
            packed.paste(glyph,((target[0]-size[0])//2,(target[1]-size[1])//2))
        else:packed=cropped.convert('RGBa').resize(target,Image.Resampling.LANCZOS).convert('RGBA')
        atlas.paste(packed,(x*DENSITY,y*DENSITY))
        layout.append(dict(name=name,source_image=input_name,source_cell=list(cell),source_crop=list(box),rectangle=[x,y,width,height]))
    # Transparent pixels carry no visible color. Canonicalize tiny Lanczos
    # ringing in hidden RGB, without changing any alpha or visible pixel.
    rgba=bytearray(atlas.tobytes())
    for offset in range(0,len(rgba),4):
        if not rgba[offset+3]:rgba[offset:offset+3]=b'\0\0\0'
    atlas=Image.frombytes('RGBA',atlas.size,bytes(rgba))
    output=Path(output);output.mkdir(parents=True,exist_ok=True)
    atlas.save(output/'atlas.png')
    binary=struct.pack('<4s7I',b'H1TX',1,*LOGICAL_SIZE,*atlas.size,1,1)+atlas.tobytes('raw','BGRA')
    (output/'15000.h1tx').write_bytes(binary)
    record={'format':'h1-map-view-ui-skin','resource_id':15000,'logical_size':list(LOGICAL_SIZE),
            'physical_size':list(atlas.size),'source_sha256':hashlib.sha256(Path(source).read_bytes()).hexdigest(),
            'label_sha256':hashlib.sha256(Path(label).read_bytes()).hexdigest() if label else None,
            'packed_sha256':hashlib.sha256(binary).hexdigest(),'sprites':layout,
            'alpha':'Generated RGBA, premultiplied resampling; no original mask or background-color key',
            'hidden_rgb_canonicalized_without_alpha_change':True,
            'maximum_cache_bytes':len(binary)-32,'minimum_supported_cache_mb':1}
    (output/'layout.json').write_text(json.dumps(record,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    return record


def main():
    """Support deterministic repacking without calling a model or needing a network."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,required=True);parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--label',type=Path,help='Accepted flat-gold original-style label refinement')
    args=parser.parse_args();result=pack(args.source,args.out,args.label)
    print(json.dumps({key:result[key] for key in ['resource_id','physical_size','packed_sha256']}))


if __name__=='__main__':main()
