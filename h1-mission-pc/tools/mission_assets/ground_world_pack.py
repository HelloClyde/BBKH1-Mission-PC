"""Pack accepted world-position PNG masters without a model, NumPy or OpenCV."""
import hashlib
import json
from pathlib import Path
import struct
import uuid
from PIL import Image

HEADER = struct.Struct('<4s10I')


def pack_world_ground(source, destination):
    """Stream checked BGRA rectangles into one seekable surface; reject gaps and stale masters."""
    source, destination = Path(source).resolve(), Path(destination)
    path = source/'manifest.json'
    if not path.exists():
        return None
    meta = json.loads(path.read_text(encoding='utf-8'))
    if meta.get('format') != 'h1-seedvr-world-ground' or meta.get('version') != 1 or not meta.get('complete'):
        raise ValueError('World ground must be a completed accepted surface')
    width, height = meta['logical_size']; density = meta['density']
    cw, ch = meta['core_size']
    if not all(type(n) is int and n > 0 for n in [width,height,density,cw,ch]) or density > 8:
        raise ValueError('Invalid world surface geometry')
    if not all(type(meta.get(k)) is int and meta[k]>0 for k in ['columns','rows','resource_id']) or not 0<=meta['map_hash']<=0xffffffff:
        raise ValueError('Invalid original map identity')
    if width!=meta['columns']*32+32 or height!=meta['rows']*8+32:
        raise ValueError('World geometry differs from original map bounds')
    pw, ph = width*density, height*density
    if max(pw,ph) > 65536 or pw*ph > 1024*1024*1024:
        raise ValueError('World surface exceeds runtime bounds')
    expected = {(x,y,min(cw,width-x),min(ch,height-y))
                for y in range(0,height,ch) for x in range(0,width,cw)}
    actual = {(c['x'],c['y'],c['width'],c['height']) for c in meta['chunks']}
    if actual != expected or len(actual) != len(meta['chunks']):
        raise ValueError('World surface has missing, overlapping or duplicate masters')
    destination.mkdir(parents=True,exist_ok=True)
    target = destination/f"world-{meta['resource_id']:05d}.h1wg"
    temp = target.with_name(target.name+'.'+uuid.uuid4().hex+'.new')
    try:
        with temp.open('wb') as stream:
            stream.write(HEADER.pack(b'H1WG',1,meta['resource_id'],meta['map_hash'],
                meta['columns'],meta['rows'],density,pw,ph,1,0))
            stream.truncate(HEADER.size+pw*ph*4)
            for chunk in meta['chunks']:
                png = (source/chunk['png']).resolve()
                if not png.is_relative_to(source) or hashlib.sha256(png.read_bytes()).hexdigest() != chunk['sha256']:
                    raise ValueError('World master path or fingerprint changed')
                with Image.open(png) as image:
                    size = (chunk['width']*density,chunk['height']*density)
                    if image.size != size or image.mode != 'RGBA':
                        raise ValueError('World master has incorrect size or alpha')
                    pixels = image.tobytes('raw','BGRA')
                stride = size[0]*4
                for y in range(size[1]):
                    offset = ((chunk['y']*density+y)*pw+chunk['x']*density)*4
                    stream.seek(HEADER.size+offset)
                    stream.write(pixels[y*stride:(y+1)*stride])
        temp.replace(target)
    finally:
        temp.unlink(missing_ok=True)
    with target.open('rb') as stream:
        digest = hashlib.file_digest(stream,'sha256').hexdigest()
    return dict(file=target.name,bytes=target.stat().st_size,sha256=digest,
                map_hash=meta['map_hash'],resource_id=meta['resource_id'])
