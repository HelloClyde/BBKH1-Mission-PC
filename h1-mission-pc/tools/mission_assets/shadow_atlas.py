"""Restore flat optical mattes as padded SeedVR still atlases with exact duplicate reuse."""

import hashlib
import json
import math
from pathlib import Path

import numpy as np
from PIL import Image

from .comfy_batch import atomic_json
from .omission_mattes import pixels_sha,optical_alpha,rectangular_guard,matte_quality
from .temporal import shared_placement,place_cutout


def restore_shadow_atlas(frames,target,cache,client):
    """Keep black matte poses separate with white gutters; infer every new contour from RGB.

    Flat transmission images carry no character appearance to reconstruct. Exact
    source duplicates share one result, rather than receiving different temporal
    predictions. This route requires a separate fidelity comparison before use.
    """
    if not any(frame.getchannel('A').getbbox() for frame in frames):
        return [Image.new('RGBA',target) for frame in frames],dict(method='original-empty-primitive',model=False)
    logical,physical=shared_placement(frames,target)
    pigment=None;constant=True
    for frame in frames:
        values=np.asarray(frame);visible=values[:,:,:3][values[:,:,3]>0]
        if not len(visible):continue
        low,high=visible.min(axis=0),visible.max(axis=0)
        if not np.array_equal(low,high) or (pigment is not None and not np.array_equal(pigment,low)):
            constant=False;break
        pigment=low
    unique=[];mapping=[];seen={}
    for frame in frames:
        crop=frame.crop(logical)
        if constant:
            black=Image.new('RGBA',crop.size,(0,0,0,255));black.putalpha(crop.getchannel('A'));crop=black
        white=Image.new('RGBA',crop.size,'white');white.alpha_composite(crop);rgb=white.convert('RGB')
        key=pixels_sha(rgb)
        if key not in seen:seen[key]=len(unique);unique.append(rgb)
        mapping.append(seen[key])
    width,height=physical[2]-physical[0],physical[3]-physical[1]
    pad=8;pad_x=round(pad*target[0]/frames[0].width);pad_y=round(pad*target[1]/frames[0].height)
    cell=(width+2*pad_x,height+2*pad_y)
    count=max(1,min(16,6_000_000//(cell[0]*cell[1])))
    raw_cutouts=[];jobs=[]
    for start in range(0,len(unique),count):
        group=unique[start:start+count]
        columns=max(1,min(len(group),math.ceil(math.sqrt(len(group)*cell[1]/cell[0]))))
        rows=math.ceil(len(group)/columns)
        atlas=Image.new('RGB',((logical[2]-logical[0]+2*pad)*columns,
                               (logical[3]-logical[1]+2*pad)*rows),'white')
        for index,image in enumerate(group):
            atlas.paste(image,((index%columns)*(image.width+2*pad)+pad,
                              (index//columns)*(image.height+2*pad)+pad))
        size=(cell[0]*columns,cell[1]*rows)
        identity=dict(input=pixels_sha(atlas),size=list(size),version=1)
        key=hashlib.sha256(json.dumps(identity,sort_keys=True).encode()).hexdigest()
        folder=Path(cache)/'atlas'/key;folder.mkdir(parents=True,exist_ok=True)
        raw,record=folder/'rgb.png',folder/'seed-job.json'
        if not raw.exists():
            outputs,job=client.run('seedvr',[atlas],size,record,steps=1)
            raw.write_bytes(outputs[0]);atomic_json(folder/'identity.json',identity)
        else:
            if json.loads((folder/'identity.json').read_text())!=identity:raise ValueError('Shadow atlas identity changed')
            job=json.loads(record.read_text())
            if hashlib.sha256(raw.read_bytes()).hexdigest()!=job['output_sha256'][0]:raise ValueError('Shadow atlas RGB changed')
        with Image.open(raw) as image:
            for index in range(len(group)):
                left=index%columns*cell[0]+pad_x;top=index//columns*cell[1]+pad_y
                alpha=optical_alpha(image.crop((left,top,left+width,top+height)))
                colour=tuple(map(int,pigment)) if constant and pigment is not None else (0,0,0)
                cutout=Image.new('RGBA',alpha.size,(*colour,255));cutout.putalpha(alpha);raw_cutouts.append(cutout)
        jobs.append(dict(job=str(record),prompt_id=job['prompt_id'],unique_indices=list(range(start,start+len(group))),
                         columns=columns,rows=rows,input_size=list(atlas.size),output_size=list(size)))
    result=[]
    for frame,index in zip(frames,mapping):
        candidate=rectangular_guard(place_cutout(raw_cutouts[index],target,physical),frame)
        if not frame.getchannel('A').getbbox():candidate=Image.new('RGBA',target)
        result.append(candidate)
    return result,dict(method='SeedVR padded optical matte atlas',model=True,jobs=jobs,
        prompt_id=jobs[0]['prompt_id'],
        unique_frames=len(unique),mapping=mapping,geometry=dict(logical=logical,physical=physical,target=target),
        quality=[matte_quality(a,b) for a,b in zip(frames,result)],source_mask_reapplied=False,
        opacity='New RGB inverse luminance;opaque core calibrated;runtime opacity unchanged',
        rectangular_padding_guard=3,constant_pigment=bool(constant))
