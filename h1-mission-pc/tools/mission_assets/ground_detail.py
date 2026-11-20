"""Package source-derived SeedVR grass detail for the bounded native terrain surface cache."""
import json
from pathlib import Path
import struct
from array import array
import sys
from PIL import Image

HEADER=struct.Struct('<4s6I')


def pack_ground_detail(source,destination):
    """Convert the editable signed-detail PNG to a small checked runtime material; no inference."""
    source=Path(source);destination=Path(destination)
    metadata_path=source/'material.json'
    if not metadata_path.exists():return None
    metadata=json.loads(metadata_path.read_text(encoding='utf-8'))
    if metadata.get('format')!='h1-seedvr-ground-detail' or metadata.get('version')!=1:raise ValueError('Unknown ground material')
    w,h=metadata['width'],metadata['height']
    if len(metadata['logical_size'])!=2 or not all(type(value) is int and 0<value<=4096 for value in [w,h,*metadata['logical_size']]) or w*h>8388608:
        raise ValueError('Ground material dimensions exceed runtime bounds')
    path=(source/metadata['detail_png']).resolve()
    if not path.is_relative_to(source.resolve()):raise ValueError('Ground material path escape')
    with Image.open(path) as image:
        if image.size!=(metadata['width'],metadata['height']) or image.mode not in ('I;16','I;16L','I'):
            raise ValueError('Ground detail must be a correctly sized unsigned16 PNG')
        low,high=image.getextrema()
        if low<0 or high>65535:raise ValueError('Ground detail exceeds unsigned16 range')
        values=image.get_flattened_data() if hasattr(image,'get_flattened_data') else image.getdata()
        pixels=array('h',(int(value)-32768 for value in values))
    if sys.byteorder!='little':pixels.byteswap()
    destination.mkdir(parents=True,exist_ok=True)
    target=destination/'grass-detail.h1td';temp=target.with_suffix('.h1td.new')
    with temp.open('wb') as stream:
        stream.write(HEADER.pack(b'H1TD',1,metadata['width'],metadata['height'],*metadata['logical_size'],256))
        stream.write(pixels.tobytes())
    temp.replace(target)
    return dict(file=target.name,width=metadata['width'],height=metadata['height'],logical_size=metadata['logical_size'])
