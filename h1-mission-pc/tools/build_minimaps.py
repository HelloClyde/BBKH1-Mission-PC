"""Generate or repack editable navigation maps without a GPU or restoration models."""
import argparse,json,hashlib
from pathlib import Path
from PIL import Image
from mission_assets.minimaps import compose_overview,pack_minimap,make_frame
from mission_assets.textures import TEXTURE_HEADER


def main():
    """Prepare independent UI assets, preserving the accepted HD game texture profile."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--frame-source',type=Path)
    parser.add_argument('--repack',action='store_true')
    args=parser.parse_args();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    if out==args.assets.resolve() or out.is_relative_to(args.assets.resolve()):parser.error('Use a separate output')
    if args.repack:manifest=json.loads((out/'manifest.json').read_text(encoding='utf-8'))
    else:
        entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
        manifest=dict(format='h1-navigation-overviews',version=1,maps=[])
        (out/'maps').mkdir(exist_ok=True)
        for entry in entries.values():
            if entry['type']!=3:continue
            image,record=compose_overview(args.assets,entries,entry)
            path=out/'maps'/f"{entry['id']:05d}.png";image.save(path)
            record['png']='maps/'+path.name;manifest['maps'].append(record)
            print('Overview',entry['id'],image.size,flush=True)
    for record in manifest['maps']:
        png=(out/record['png']).resolve()
        if not png.is_relative_to(out):raise ValueError('PNG path escapes minimap source')
        record['png_sha256']=hashlib.sha256(png.read_bytes()).hexdigest()
        record['native']=pack_minimap(png,record,out/'runtime'/f"{record['map_id']:05d}.h1mm")
    if args.frame_source:
        frame=make_frame(args.frame_source,out/'frame.png')
        manifest['frame']=dict(source_sha256=hashlib.sha256(args.frame_source.read_bytes()).hexdigest(),
            method='Nine-slice from accepted HUD11 top gold rail/corners; lower edge reflected; no new lettering',
            png='frame.png',native='minimap-frame.h1tx')
    elif (out/'frame.png').exists():
        with Image.open(out/'frame.png') as source:frame=source.convert('RGBA')
    else:frame=None
    if frame is not None:
        if not 1<=frame.width<=1024 or not 1<=frame.height<=1024:raise ValueError('Frame exceeds native bounds')
        (out/'minimap-frame.h1tx').write_bytes(TEXTURE_HEADER.pack(b'H1TX',1,116,92,frame.width,frame.height,1,1)+frame.tobytes('raw','BGRA'))
        manifest['frame']['png_sha256']=hashlib.sha256((out/'frame.png').read_bytes()).hexdigest()
    (out/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print('Prepared',len(manifest['maps']),'minimaps',flush=True)


if __name__=='__main__':main()
