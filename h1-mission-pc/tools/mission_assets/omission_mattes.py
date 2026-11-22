"""Recover optical mattes from newly restored RGB rather than enlarging source alpha."""
import hashlib
import io
import json
from pathlib import Path
import numpy as np
from PIL import Image
from .comfy_batch import atomic_json
from .hybrid_plan import atomic_png
from .temporal import shared_placement,held_context,place_cutout


def pixels_sha(image):
    """Identify decoded source pixels independently of PNG compression."""
    return hashlib.sha256(image.mode.encode()+image.tobytes()).hexdigest()


def rectangular_guard(image, source, padding=3, round_inward=False):
    """Keep a loose source rectangle, not its silhouette; optionally stay strictly inside its pixel bounds."""
    box=source.getchannel('A').getbbox()
    if box is None:return Image.new('RGBA',image.size)
    sx,sy=image.width/source.width,image.height/source.height
    lower=np.ceil if round_inward else np.floor
    upper=np.floor if round_inward else np.ceil
    left=max(0,int(lower((box[0]-padding)*sx)));top=max(0,int(lower((box[1]-padding)*sy)))
    right=min(image.width,int(upper((box[2]+padding)*sx)))
    bottom=min(image.height,int(upper((box[3]+padding)*sy)))
    result=Image.new('RGBA',image.size);result.paste(image.crop((left,top,right,bottom)),(left,top))
    return result


def optical_alpha(rgb, hard=True):
    """Interpret a restored black-on-white transmission map, maintaining opaque core density."""
    values=np.asarray(rgb.convert('RGB'),np.float32)
    light=values[:,:,0]*.2126+values[:,:,1]*.7152+values[:,:,2]*.0722
    white=max(240.,float(np.percentile(light,98)))
    black=min(15.,float(np.percentile(light,1)))
    opacity=np.clip((white-light)/max(white-black,1),0,1)
    if hard:opacity=np.clip((opacity-.15)/.70,0,1)
    alpha=np.rint(opacity*255).astype(np.uint8);alpha[alpha<=4]=0
    return Image.fromarray(alpha)


def dual_cutout(black, white):
    """Solve foreground and transmittance from two generated backgrounds; preserve fine disconnected light."""
    dark=np.asarray(black.convert('RGB'),np.float32)
    light=np.asarray(white.convert('RGB'),np.float32)
    alpha=np.clip(1-np.median(light-dark,axis=2)/255,0,1)
    alpha[alpha<.025]=0;alpha[alpha>.975]=1
    premultiplied=(dark+light-255*(1-alpha[:,:,None]))*.5
    colour=np.clip(premultiplied/np.maximum(alpha[:,:,None],1/255),0,255)
    pixels=np.dstack((np.rint(colour).astype(np.uint8),np.rint(alpha*255).astype(np.uint8)))
    pixels[pixels[:,:,3]==0,:3]=0
    return Image.fromarray(pixels)


def matte_quality(source, candidate):
    """Use original alpha only for QA; it never becomes the output matte."""
    reference=np.asarray(source.getchannel('A').resize(candidate.size,Image.Resampling.NEAREST))>32
    restored=np.asarray(candidate.getchannel('A'))>32
    union=np.logical_or(reference,restored).sum();intersection=np.logical_and(reference,restored).sum()
    source_box=source.getchannel('A').getbbox();candidate_box=candidate.getchannel('A').getbbox()
    logical_box=[candidate_box[i]*(source.width/candidate.width if i%2==0 else source.height/candidate.height)
                 for i in range(4)] if candidate_box else None
    error=max(abs(a-b) for a,b in zip(source_box,logical_box)) if source_box and logical_box else None
    return dict(iou=float(intersection/max(1,union)),area_ratio=float(restored.sum()/max(1,reference.sum())),
                source_nonempty=bool(reference.any()),candidate_nonempty=bool(restored.any()),
                source_bbox=source_box,candidate_bbox_logical=logical_box,bbox_max_error_logical=error)


def placement_with_external_context(frames,target,padding=0):
    """Extend a clamped model crop into transparent canvas space, without moving the sprite."""
    logical,physical=shared_placement(frames,target)
    if not padding:return logical,physical
    left,top,right,bottom=logical
    if left==0:left-=padding
    if top==0:top-=padding
    if right>=frames[0].width:right+=padding
    if bottom>=frames[0].height:bottom+=padding
    logical=(left,top,right,bottom)
    physical=tuple(round(value*target[i%2]/frames[0].size[i%2]) for i,value in enumerate(logical))
    return logical,physical


def restore_shadow_clip(frames,target,cache,client,pilot=None,external_padding=0):
    """Restore one original direction with held video context, deriving all alpha from new RGB."""
    cache=Path(cache);cache.mkdir(parents=True,exist_ok=True)
    if not any(frame.getchannel('A').getbbox() for frame in frames):
        return [Image.new('RGBA',target) for frame in frames],dict(method='original-empty-primitive',model=False)
    logical,physical=placement_with_external_context(frames,target,external_padding)
    colour=None;constant=True
    for frame in frames:
        pixels=np.asarray(frame);visible=pixels[:,:,:3][pixels[:,:,3]>0]
        if not len(visible):continue
        low,high=visible.min(axis=0),visible.max(axis=0)
        if not np.array_equal(low,high) or (colour is not None and not np.array_equal(low,colour)):
            constant=False;break
        colour=low
    sequence,selected=held_context(list(range(len(frames))),4) if len(frames)>1 else ([0],{0:0})
    inputs=[]
    for index in sequence:
        frame=frames[index].crop(logical)
        if constant:
            frame=Image.merge('RGBA',(*[Image.new('L',frame.size,0)]*3,frame.getchannel('A')))
        white=Image.new('RGBA',frame.size,'white');white.alpha_composite(frame);inputs.append(white.convert('RGB'))
    engine='seedvr_video' if len(frames)>1 else 'seedvr'
    size=(physical[2]-physical[0],physical[3]-physical[1])
    identity=dict(engine=engine,target=list(target),logical=list(logical),physical=list(physical),
                  inputs=[pixels_sha(im) for im in inputs],version=1)
    key=hashlib.sha256(json.dumps(identity,sort_keys=True).encode()).hexdigest()
    folder=cache/key;folder.mkdir(exist_ok=True);job_path=folder/'seed-job.json'
    if pilot and not job_path.exists():
        import shutil
        shutil.copy2(pilot,job_path)
    rgb_paths=[folder/f'rgb-{pose:03d}.png' for pose in range(len(frames))]
    if not all(p.exists() for p in rgb_paths):
        outputs,job=client.run(engine,inputs,size,job_path,steps=1)
        for pose,path in enumerate(rgb_paths):path.write_bytes(outputs[selected[pose]])
        atomic_json(folder/'identity.json',identity)
    else:
        if json.loads((folder/'identity.json').read_text())!=identity:raise ValueError('Shadow cache identity changed')
        job=json.loads(job_path.read_text())
        for pose,path in enumerate(rgb_paths):
            if hashlib.sha256(path.read_bytes()).hexdigest()!=job['output_sha256'][selected[pose]]:
                raise ValueError('Cached shadow RGB changed')
    results=[];quality=[]
    for source,path in zip(frames,rgb_paths):
        with Image.open(path) as rgb:alpha=optical_alpha(rgb)
        pigment=tuple(map(int,colour)) if constant and colour is not None else (0,0,0)
        cutout=Image.new('RGBA',alpha.size,(*pigment,255));cutout.putalpha(alpha)
        result=rectangular_guard(place_cutout(cutout,target,physical),source)
        if not source.getchannel('A').getbbox():result=Image.new('RGBA',target)
        results.append(result);quality.append(matte_quality(source,result))
    return results,dict(method='SeedVR optical matte video' if len(frames)>1 else 'SeedVR optical matte',
        model=True,prompt_id=job['prompt_id'],job=str(job_path),cache_key=key,
        geometry=dict(logical=logical,physical=physical,target=target),quality=quality,
        opacity='New RGB inverse luminance;opaque core calibrated;runtime opacity unchanged',
        source_mask_reapplied=False,rectangular_padding_guard=3,constant_pigment=bool(constant),
        external_padding_logical=external_padding)


def restore_dual_frame(source,target,cache,client,external_padding=0):
    """Restore coloured transparent stills on black/white, then solve a new RGBA matte."""
    logical,physical=placement_with_external_context([source],target,external_padding);crop=source.crop(logical);inputs=[]
    for colour in [0,255]:
        backdrop=Image.new('RGBA',crop.size,(colour,colour,colour,255));backdrop.alpha_composite(crop)
        inputs.append(backdrop.convert('RGB'))
    size=(physical[2]-physical[0],physical[3]-physical[1])
    identity=dict(size=size,inputs=[pixels_sha(i) for i in inputs],version=1)
    key=hashlib.sha256(json.dumps(identity,sort_keys=True).encode()).hexdigest()
    folder=Path(cache)/key;folder.mkdir(parents=True,exist_ok=True);record=folder/'seed-job.json'
    raw=[folder/'black.png',folder/'white.png']
    if not all(p.exists() for p in raw):
        outputs,job=client.run('seedvr',inputs,size,record,steps=1)
        for path,data in zip(raw,outputs):path.write_bytes(data)
        atomic_json(folder/'identity.json',identity)
    else:
        if json.loads((folder/'identity.json').read_text())!=json.loads(json.dumps(identity)):raise ValueError('Dual cache identity changed')
        job=json.loads(record.read_text())
        for index,path in enumerate(raw):
            if hashlib.sha256(path.read_bytes()).hexdigest()!=job['output_sha256'][job['identity']['output_order'][index]]:
                raise ValueError('Cached dual RGB changed')
    with Image.open(raw[0]) as black,Image.open(raw[1]) as white:cutout=dual_cutout(black,white)
    result=rectangular_guard(place_cutout(cutout,target,physical),source)
    return result,dict(method='SeedVR dual-background RGB and new optical alpha',model=True,
        prompt_id=job['prompt_id'],job=str(record),cache_key=key,
        geometry=dict(logical=logical,physical=physical,target=target),quality=matte_quality(source,result),
        source_mask_reapplied=False,rectangular_padding_guard=3,external_padding_logical=external_padding)
