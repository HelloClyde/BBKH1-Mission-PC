"""SeedVR real neighboring terrain, blend shared overlaps, then split by world position."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import struct
import sys
import numpy as np
from PIL import Image
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.ground_context import map_cells,compose_ground,context_image
from mission_assets.ground_world import prepare_continuous_rgb
from mission_assets.ground_world_pack import pack_world_ground


def fingerprint(path):
    """Hash recorded small inputs and accepted PNG masters."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def map_fingerprint(raw, columns, rows):
    """Match the native invalidation hash, including every original cell and excluding flags."""
    value = 2166136261
    for cell, in struct.iter_unpack('<I',raw[36:36+columns*rows*4]):
        value = ((value^(cell&0x7fff))*16777619)&0xffffffff
    return value


def land_mask(cells, columns, rows, x, y, width, height, density, excluded):
    """Use the native diamond ownership, preserving accepted water and empty cells as fallback."""
    xx = x+(np.arange(width*density,dtype=np.float32)+.5)/density
    yy = y+(np.arange(height*density,dtype=np.float32)+.5)/density
    u = xx[None,:]/64+yy[:,None]/32-.5
    v = -xx[None,:]/64+yy[:,None]/32+.5
    a,b = np.floor(u).astype(np.int32),np.floor(v).astype(np.int32)
    col,row = a-b,2*(a+b)
    inside = (col>=0)&(col<columns)&(row>=0)&(row<rows)
    slots = cells[np.clip(row,0,rows-1),np.clip(col,0,columns-1)]&0x7fff
    return inside&~np.isin(slots,list(excluded))


def blend_core(patches, x, y, width, height, density, margin):
    """Normalize overlapping predictions at fixed global pixel centers before any final split."""
    colour = np.zeros((height*density,width*density,3),np.float32)
    total = np.zeros((height*density,width*density),np.float32)
    for patch in patches:
        px,py = patch['x']-margin,patch['y']-margin
        right,bottom = px+patch['context_width'],py+patch['context_height']
        left,top = max(x,px),max(y,py)
        ir,ib = min(x+width,right),min(y+height,bottom)
        if left>=ir or top>=ib or not patch.get('rgb'):
            continue
        with Image.open(patch['rgb']) as image:
            rgb = np.asarray(image.crop(((left-px)*density,(top-py)*density,
                        (ir-px)*density,(ib-py)*density)),np.float32)
        wx = left+(np.arange((ir-left)*density)+.5)/density
        wy = top+(np.arange((ib-top)*density)+.5)/density
        fx = np.clip((wx-px)/margin,0,1)*np.clip((right-wx)/margin,0,1)
        fy = np.clip((wy-py)/margin,0,1)*np.clip((bottom-wy)/margin,0,1)
        weights = (fy[:,None]*fx[None,:]).astype(np.float32)
        section = np.s_[(top-y)*density:(ib-y)*density,(left-x)*density:(ir-x)*density]
        colour[section] += rgb*weights[:,:,None];total[section] += weights
    return colour/np.maximum(total[:,:,None],1e-8),total


def main():
    """Keep accepted original atlases intact; inference jobs resume by recorded input identity."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','base','out','cache','comfy-input']:
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--map',type=int,default=742)
    parser.add_argument('--pack',type=Path)
    args=parser.parse_args();assets=args.assets.resolve();base=args.base.resolve()
    out=args.out.resolve();cache=args.cache.resolve()
    if out==base or out.is_relative_to(assets) or cache.is_relative_to(assets) or cache.is_relative_to(out) or out.is_relative_to(cache):
        parser.error('Use a separate cache and a dedicated world-ground output')
    out.mkdir(parents=True,exist_ok=True);cache.mkdir(parents=True,exist_ok=True)
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    profile=json.loads((base/'profile.json').read_text())
    raw=(assets/entries[args.map]['editable']).read_bytes()
    resource_id=int.from_bytes(raw[2:4],'little')
    resource=next(r for r in profile['resources'] if r['id']==resource_id)
    _,columns,rows,placements=map_cells(raw,len(resource['tiles']))
    cells=np.frombuffer(raw,dtype='<u4',count=columns*rows,offset=36).reshape(rows,columns)
    sources=json.loads((base/'sources.json').read_text())
    excluded=set()
    for slot,tile in enumerate(resource['tiles']):
        if isinstance(tile,dict) and tile.get('solid',[0,0,0,255])[3]==0:
            excluded.add(slot)
        elif isinstance(tile,str) and 'water' in sources[Path(tile).stem]['method'].lower():
            excluded.add(slot)
    atlas=Image.open(assets/entries[resource_id]['editable']).convert('RGBA')
    canvas=compose_ground(atlas,columns,rows,placements)
    source=context_image(canvas,dict(x=0,y=0,width=canvas.width,height=canvas.height))
    prepared=prepare_continuous_rgb(source);prepared.save(cache/'prepared-world.png')
    density,cw,ch,margin=6,512,256,64
    padded=np.pad(np.asarray(prepared),((margin,ch+margin),(margin,cw+margin),(0,0)),mode='reflect')
    width,height=canvas.size;patches=[]
    for y in range(0,height,ch):
        for x in range(0,width,cw):
            mask=land_mask(cells,columns,rows,x,y,min(cw,width-x),min(ch,height-y),1,excluded)
            patches.append(dict(x=x,y=y,context_width=cw+margin*2,context_height=ch+margin*2,land=bool(mask.any())))
    meta=dict(format='h1-seedvr-world-ground',version=1,complete=False,map_id=args.map,
        resource_id=resource_id,map_hash=map_fingerprint(raw,columns,rows),columns=columns,rows=rows,
        density=density,logical_size=[width,height],core_size=[cw,ch],context_margin=margin,
        map_sha256=fingerprint(assets/entries[args.map]['editable']),
        original_atlas_sha256=fingerprint(assets/entries[resource_id]['editable']),
        prepared_source_sha256=fingerprint(cache/'prepared-world.png'),
        preparation='Real original-map RGB; narrow diamond-boundary colour interpolation; retained source grain',
        seedvr='Existing SeedVR2 7B INT8 / Euler1 / CFG1 / Lab / tiled VAE512 overlap128',
        excluded_original_slots=sorted(excluded),world_positions_preserved=True,chunks=[],jobs=[])
    atomic_json(out/'manifest.json',meta);client=IndependentBatchClient(args.comfy_input)
    for index,patch in enumerate(patches):
        if not patch['land']:
            print(f"Skip water/empty {index+1}/{len(patches)}",flush=True);continue
        name=f"x{patch['x']:04d}-y{patch['y']:04d}";folder=cache/name;folder.mkdir(exist_ok=True)
        source=Image.fromarray(padded[patch['y']:patch['y']+ch+margin*2,patch['x']:patch['x']+cw+margin*2])
        input_path=folder/'input.png';record=folder/'job.json';rgb=folder/'rgb.png'
        pixel_hash=hashlib.sha256(source.tobytes()).hexdigest()
        if input_path.exists():
            with Image.open(input_path) as previous:
                if previous.size!=source.size or previous.convert('RGB').tobytes()!=source.tobytes():
                    raise ValueError('Resume input pixels changed; use a separate cache')
        source.save(input_path,compress_level=2)
        if rgb.exists():
            job=json.loads(record.read_text())
            if fingerprint(rgb)!=job['output_sha256'][0] or job['identity']['size']!=[(cw+margin*2)*density,(ch+margin*2)*density]:
                raise ValueError('Cached SeedVR output changed')
            if job.get('source_pixel_sha256') not in (None,pixel_hash):
                raise ValueError('Cached source identity is missing or changed')
            if job.get('source_pixel_sha256') is None:
                # Recover a crash after RGB was written but before the extra
                # pixel fingerprint was committed; verify the consumed PNG.
                if job['identity']['input_sha256']!=fingerprint(input_path):
                    raise ValueError('Interrupted cache input differs from submitted PNG')
                job['source_pixel_sha256']=pixel_hash;atomic_json(record,job)
        else:
            data,job=client.run('seedvr',[source],((cw+margin*2)*density,(ch+margin*2)*density),record,steps=1)
            rgb.write_bytes(data[0])
            job['source_pixel_sha256']=pixel_hash;atomic_json(record,job)
        patch['rgb']=str(rgb)
        saved=out/'jobs'/name;saved.mkdir(parents=True,exist_ok=True)
        shutil.copy2(record,saved/'job.json');shutil.copy2(folder/'input.png',saved/'input.png')
        meta['jobs'].append(dict(x=patch['x'],y=patch['y'],record=f'jobs/{name}/job.json',
            prompt_id=job['prompt_id'],rgb_sha256=fingerprint(rgb),input_sha256=fingerprint(folder/'input.png')))
        atomic_json(out/'manifest.json',meta)
        print(f"SeedVR {index+1}/{len(patches)} {name} {job['prompt_id']}",flush=True)
    (out/'chunks').mkdir(exist_ok=True)
    for index,patch in enumerate(patches):
        x,y=patch['x'],patch['y'];w,h=min(cw,width-x),min(ch,height-y)
        mask=land_mask(cells,columns,rows,x,y,w,h,density,excluded)
        if mask.any():
            rgb,weights=blend_core(patches,x,y,w,h,density,margin)
            if (weights[mask]<=0).any():raise ValueError('Uncovered restored land')
            pixels=np.dstack((np.clip(np.rint(rgb),0,255).astype(np.uint8),mask.astype(np.uint8)*255))
            pixels[~mask]=0
        else:pixels=np.zeros((h*density,w*density,4),np.uint8)
        name=f'chunks/x{x:04d}-y{y:04d}.png';Image.fromarray(pixels).save(out/name)
        meta['chunks'].append(dict(x=x,y=y,width=w,height=h,png=name,sha256=fingerprint(out/name)))
        print(f"Split {index+1}/{len(patches)} {name}",flush=True)
    meta['complete']=True;atomic_json(out/'manifest.json',meta)
    if args.pack:print(json.dumps(pack_world_ground(out,args.pack)),flush=True)


if __name__=='__main__':main()
