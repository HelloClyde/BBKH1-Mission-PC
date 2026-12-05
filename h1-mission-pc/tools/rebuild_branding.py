"""Export Mission HD branding and assemble its menu suffix over the accepted background."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from PIL import Image, ImageChops


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def resize_rgba(image,size):
    """Use premultiplied resampling for the generated transparent artwork."""
    return image.convert('RGBa').resize(size,Image.Resampling.LANCZOS).convert('RGBA')


def windows_icon_resource(icon_path,destination):
    """Write ordinal Win32 RES entries so builds need no path-sensitive RC preprocessor."""
    icon=icon_path.read_bytes();reserved,kind,count=struct.unpack_from('<HHH',icon)
    assert reserved==0 and kind==1 and count>0
    def resource(resource_type,identifier,payload):
        header=struct.pack('<IIHHHHIHHII',len(payload),32,0xffff,resource_type,0xffff,identifier,
                           0,0x1030 if resource_type else 0,0x409 if resource_type else 0,0,0)
        return header+payload+b'\0'*(-len(payload)%4)
    parts=[resource(0,0,b'')];group=bytearray(struct.pack('<HHH',0,1,count))
    for index in range(count):
        entry=struct.unpack_from('<BBBBHHII',icon,6+index*16)
        width,height,colors,padding,planes,bits,length,offset=entry
        payload=icon[offset:offset+length];assert len(payload)==length
        parts.append(resource(3,index+1,payload))
        group.extend(struct.pack('<BBBBHHIH',width,height,colors,padding,planes,bits,length,index+1))
    parts.append(resource(14,101,group))
    destination.write_bytes(b''.join(parts))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--menu-source',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args();repo=args.repo.resolve();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    branding=repo/'assets/branding/mission-hd'
    generated=Image.open(branding/'hd-generated.png').convert('RGBA')
    bounds=generated.getchannel('A').getbbox();assert bounds
    mark=generated.crop(bounds);mark.save(branding/'hd-mark.png')
    icon=Image.open(branding/'icon-generated.png').convert('RGBA')
    assert icon.width==icon.height and icon.getchannel('A').getextrema()==(0,255)
    icon=resize_rgba(icon,(1024,1024));icon.save(branding/'mission-1024.png')
    icon.save(branding/'mission.ico',sizes=[(v,v) for v in [16,24,32,48,64,128,256]])
    windows_icon_resource(branding/'mission.ico',branding/'mission.res')
    icon.save(branding/'mission.icns',format='ICNS')

    # Android adaptive layers use an inset foreground so the meaningful mark survives launcher masks.
    resources=repo/'platforms/android/app/src/main/res'
    for density,scale in [('mdpi',1),('hdpi',1.5),('xhdpi',2),('xxhdpi',3),('xxxhdpi',4)]:
        folder=resources/f'mipmap-{density}';folder.mkdir(parents=True,exist_ok=True)
        side=round(48*scale);resize_rgba(icon,(side,side)).save(folder/'ic_launcher.png')
        side=round(108*scale);art=round(62*scale)
        foreground=Image.new('RGBA',(side,side))
        foreground.paste(resize_rgba(icon,(art,art)),((side-art)//2,(side-art)//2))
        foreground.save(folder/'ic_launcher_foreground.png')
    adaptive=resources/'mipmap-anydpi-v26';adaptive.mkdir(parents=True,exist_ok=True)
    (adaptive/'ic_launcher.xml').write_text('<?xml version="1.0" encoding="utf-8"?>\n'
        '<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">\n'
        '    <background android:drawable="@color/mission_icon_background" />\n'
        '    <foreground android:drawable="@mipmap/ic_launcher_foreground" />\n'
        '</adaptive-icon>\n',encoding='utf-8')
    colors=resources/'values';colors.mkdir(parents=True,exist_ok=True)
    (colors/'icon_colors.xml').write_text('<?xml version="1.0" encoding="utf-8"?>\n'
        '<resources><color name="mission_icon_background">#281E18</color></resources>\n',encoding='utf-8')

    original=Image.open(args.menu_source).convert('RGBA');assert original.size==(2560,1440)
    suffix=mark.copy();suffix.thumbnail((220,86),Image.Resampling.LANCZOS)
    # This empty area beside the English subtitle is clear of the original Chinese strokes and buttons.
    position=(2320,325);result=original.copy();result.alpha_composite(suffix,position)
    changed=ImageChops.difference(original.convert('RGB'),result.convert('RGB')).getbbox();assert changed
    allowed=(*position,position[0]+suffix.width,position[1]+suffix.height)
    assert all(changed[i]>=allowed[i] for i in [0,1]) and all(changed[i]<=allowed[i] for i in [2,3])
    result.save(out/'main-menu.png')
    profile=dict(format='h1-mission-texture-profile',version=1,complete=True,resources=[dict(id=1,columns=1,rows=1,width=2560,height=1440,tiles=['main-menu.png'])])
    (out/'profile.json').write_text(json.dumps(profile,indent=2)+'\n',encoding='utf-8')
    record=dict(complete=True,source=str(args.menu_source.resolve()),source_sha256=sha(args.menu_source),
                generated_hd_sha256=sha(branding/'hd-generated.png'),generated_icon_sha256=sha(branding/'icon-generated.png'),
                output_sha256=sha(out/'main-menu.png'),suffix_position=list(position),suffix_size=list(suffix.size),
                changed_bounds=list(changed),outside_suffix_unchanged=True,original_alpha_unchanged=original.getchannel('A').tobytes()==result.getchannel('A').tobytes(),
                icon_sizes=sorted([list(size) for size in Image.open(branding/'mission.ico').info['sizes']]),
                icns_sha256=sha(branding/'mission.icns'),generated_alpha_preserved=True)
    (out/'composition.json').write_text(json.dumps(record,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(record))


if __name__=='__main__':main()
