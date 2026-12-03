"""Generate six review-only foreground samples with the accepted V17B ground LoRA."""
import argparse
import gc
import hashlib
import json
from pathlib import Path
import sys
import time

import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt, binary_dilation

from restore_map_lora import PROJECT, LORA, LORA_SHA, sha, write_json, release

SAMPLES=[(1032,'树木','Keep the exact branch structure, leaf shapes and existing transparent gaps.'),
         (1072,'茅屋','Keep the exact roof outline, poles, openings and thatch direction.'),
         (8028,'城门','Keep the exact arch, opening, stone blocks and iron gate geometry.'),
         (1092,'陶罐','Keep every pot, handle, rim and hole in its exact existing position.'),
         (1100,'木栅栏','Keep every thin pole, crossbar and transparent gap; do not thicken the structure.'),
         (1054,'木料','Keep the exact number, arrangement and ends of the wooden planks.')]
PRIORITY=('Restore this exact isometric game foreground object. Preserve the original silhouette, '
          'object identity, framing, layout, camera, lighting and colors. Recover existing material '
          'texture and fine edges inside the original shapes. Do not add plants, stones, objects, '
          'lettering or outlines. The alpha channel is the transparency condition. RGB fitted '
          'under transparent pixels is invisible padding and must remain transparent. ')


def resize_condition(image,size):
    """Resize hidden RGB independently from alpha so key colors cannot leak into conditioning."""
    rgb=image.convert('RGB').resize(size,Image.Resampling.LANCZOS)
    alpha=image.getchannel('A').resize(size,Image.Resampling.LANCZOS)
    rgb.putalpha(alpha)
    return rgb


def fitted_rgba(image):
    """Remove connected near-exact color-key remnants, then extend the object's own RGB into holes."""
    pixels=np.array(image.convert('RGBA'));rgb=pixels[:,:,:3]
    key=(rgb[:,:,0]>=248)&(rgb[:,:,1]<=8)&(rgb[:,:,2]>=248)
    transparent=pixels[:,:,3]==0
    keyed=key&binary_dilation(transparent,iterations=2)
    pixels[keyed,3]=0;holes=pixels[:,:,3]==0
    if not (~holes).any():raise ValueError('Foreground input is entirely transparent')
    if holes.any():
        _,indices=distance_transform_edt(holes,return_indices=True)
        pixels[holes,:3]=pixels[indices[0][holes],indices[1][holes],:3]
    return Image.fromarray(pixels),int(keyed.sum())


def prepare(repo,out,spatial_tile=False):
    """Freeze a small review set; neither accepted masters nor the installed game are edited."""
    out.mkdir(parents=True,exist_ok=True)
    assets=repo/'assets/mission';base=repo/'assets/mission-hd-scene'
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    profile=json.loads((base/'profile.json').read_text());resources={r['id']:r for r in profile['resources']}
    assert sha(LORA)==LORA_SHA
    jobs=[]
    for rid,label,priority in SAMPLES:
        e=entries[rid];m=e['image'];resource=resources[rid]
        if resource['columns']!=1 or resource['rows']!=1 or not isinstance(resource['tiles'][0],str):
            raise ValueError('Pilot expects one complete static object per resource')
        with Image.open(assets/e['editable']) as atlas:
            original=atlas.convert('RGBA').crop((0,0,m['tile_width'],m['tile_height']))
        width,height=resource['width'],resource['height']
        native_size=tuple(((v+64+31)//32)*32 for v in (width,height))
        original_path=out/'original'/f'{rid:05d}.png';original_path.parent.mkdir(exist_ok=True)
        original.save(original_path)
        fitted,keyed=fitted_rgba(original)
        resized=resize_condition(fitted,(width,height))
        canvas=Image.new('RGBA',native_size);canvas.paste(resized,(32,32))
        # Only invisible pixels are filled; this does not replace the generated output alpha.
        canvas,_=fitted_rgba(canvas)
        half=(native_size[0]//2,native_size[1]//2)
        condition=resize_condition(resize_condition(canvas,half),native_size)
        input_path=out/'inputs'/f'{rid:05d}.png';input_path.parent.mkdir(exist_ok=True);condition.save(input_path)
        current=(base/resource['tiles'][0]).resolve()
        jobs.append(dict(id=rid,label=label,source=str(original_path),source_sha256=sha(original_path),
            current=str(current),current_sha256=sha(current),input=str(input_path),input_sha256=sha(input_path),
            logical=[m['tile_width'],m['tile_height']],size=[width,height],native_size=list(native_size),
            crop=[32,32,32+width,32+height],priority=PRIORITY+priority,key_pixels_removed=keyed))
    samples=jobs
    if spatial_tile:
        jobs=[]
        def positions(length):
            return [0] if length<=1024 else sorted(set([*range(0,length-1024,768),length-1024]))
        for sample in samples:
            with Image.open(sample['input']) as im:canvas=im.convert('RGBA')
            number=0
            for y in positions(canvas.height):
                for x in positions(canvas.width):
                    width=min(1024,canvas.width);height=min(1024,canvas.height)
                    tid=sample['id']*1000+number;number+=1;tile_path=out/'inputs'/f'{tid:05d}.png'
                    tile=canvas.crop((x,y,x+width,y+height));tile.save(tile_path)
                    priority=sample['priority']
                    if len(positions(canvas.width))*len(positions(canvas.height))>1:
                        priority+=' This is a spatial crop; structures may continue beyond its edges. Preserve exactly the visible fragment without inventing a complete object.'
                    jobs.append(dict(sample,id=tid,parent_id=sample['id'],source=str(tile_path),input=str(tile_path),
                        source_sha256=sha(tile_path),input_sha256=sha(tile_path),size=[width,height],
                        native_size=[width,height],crop=[0,0,width,height],position=[x,y],priority=priority))
    plan=dict(format='h1-foreground-lora-pilot',version=1,pilot_only=True,bulk_authorized=False,
              lora=str(LORA),lora_sha256=LORA_SHA,implementation_sha256=sha(PROJECT/'qwen_rgba_sr.py'),
              source_manifest_sha256=sha(assets/'manifest.json'),base_profile_sha256=sha(base/'profile.json'),
              seed=2026,strength=1.,sigma_policy='last official Turbo sigma, one guided Euler step',
              input_policy='independent RGB/alpha resize; nearest own-material hidden RGB; no magenta background',
              output_alpha='native model RGBA, never enlarged source mask',
              text_vision_max_pixels=None,
              spatial_tile=dict(enabled=spatial_tile,size=1024,overlap=256),samples=samples,
              vae_tiling=dict(threshold_pixels=1000000,tile_size=768,tile_stride=640),jobs=jobs)
    old=out/'plan.json'
    if old.exists() and json.loads(old.read_text())!=plan:raise ValueError('Pilot inputs changed; use another output directory')
    write_json(old,plan)
    print(f'Prepared six foreground samples / {len(jobs)} inference patches; installed assets unchanged',flush=True)
    return plan


def generate(plan,out):
    """Use the existing staged VAE/text/DiT/VAE chain, with whole-image denoising for consistency."""
    import torch
    from safetensors.torch import load_file
    from transformers import AutoProcessor
    from diffsynth.pipelines.qwen_image_21 import QwenImage21Pipeline,QwenImage21Unit_EditImageEmbedder,QwenImage21Unit_PromptEmbedder
    sys.path.insert(0,str(PROJECT))
    import qwen_rgba_sr as sr
    from rgba_sr import restoration_prompt
    assert sha(LORA)==plan['lora_sha256'] and sha(PROJECT/'qwen_rgba_sr.py')==plan['implementation_sha256']
    for name in ['cache','native','tiles','records']:(out/name).mkdir(exist_ok=True)
    pending=[]
    for job in plan['jobs']:
        key=f'{job["id"]:05d}';folder=out/'cache'/key;folder.mkdir(exist_ok=True)
        identity=dict(lora_sha256=plan['lora_sha256'],input_sha256=job['input_sha256'],
                      prompt=restoration_prompt(True,job['priority']),size=job['native_size'],seed=2026,
                      text_vision_max_pixels=plan['text_vision_max_pixels'],
                      vae_tiling=plan['vae_tiling'],implementation_sha256=plan['implementation_sha256'])
        record=out/'records'/(key+'.json')
        if record.exists():
            saved=json.loads(record.read_text())
            if saved['identity']!=identity or sha(out/'tiles'/(key+'.png'))!=saved['tile_sha256']:
                raise ValueError('Existing pilot result does not match frozen inputs')
            continue
        old=folder/'identity.json'
        if old.exists() and json.loads(old.read_text())!=identity:raise ValueError('Cached conditions changed')
        write_json(old,identity);pending.append((job,key,folder,identity))
    if not pending:return
    def stage(name):
        write_json(out/'progress.json',dict(stage=name,pending=len(pending),total=len(plan['jobs']),updated=time.time()))
        print(name,flush=True)
    def tiling(job):return job['native_size'][0]*job['native_size'][1]>plan['vae_tiling']['threshold_pixels']
    need=[j for j in pending if not (j[2]/'edit.safetensors').exists() and not (j[2]/'latent.safetensors').exists()]
    if need:
        stage('vae-encode');pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'vae')
        pipe.processor=AutoProcessor.from_pretrained(sr.DEFAULT_MODEL/'processor',local_files_only=True)
        unit=QwenImage21Unit_EditImageEmbedder()
        with torch.no_grad():
            for job,key,folder,identity in need:
                low=Image.open(job['input']).convert('RGBA');width,height=job['native_size']
                edit=unit.process(pipe,low,height,width,tiling(job),768,640)
                if not np.array_equal(np.asarray(low),np.asarray(edit['edit_image'][0])):
                    raise ValueError('Edit preprocessing changed fitted RGB: '+key)
                anchor=pipe.vae.encode(pipe.preprocess_image(low),tiled=tiling(job),tile_size=768,tile_stride=640)
                sr.atomic_tensors({'edit_latent':edit['edit_latents'][0].detach().cpu().contiguous(),
                    'target':anchor.detach().cpu().contiguous()},folder/'edit.safetensors')
                del edit,anchor,low;print('encoded '+key,flush=True)
        release(pipe,torch);del pipe
    need=[j for j in pending if not (j[2]/'conditions.safetensors').exists() and not (j[2]/'latent.safetensors').exists()]
    if need:
        stage('text-encode');pipe=QwenImage21Pipeline(device=sr.DEVICE,torch_dtype=sr.DTYPE)
        pipe.text_encoder=sr.load_component([sr.DEFAULT_MODEL/'text_encoder/model.safetensors'],'qwen_image_21_text_encoder')
        pipe.processor=AutoProcessor.from_pretrained(sr.DEFAULT_MODEL/'processor',local_files_only=True)
        # Image-token count must match the VAE condition; never resize only the vision preview.
        pipe.vram_management_enabled=pipe.check_vram_management_state();pipe.eval().requires_grad_(False)
        unit=QwenImage21Unit_PromptEmbedder()
        with torch.no_grad():
            for job,key,folder,identity in need:
                low=Image.open(job['input']).convert('RGBA');edit=load_file(str(folder/'edit.safetensors'))
                ex=unit.process(pipe,identity['prompt'],[low],[edit['edit_latent']])
                ex={k:v.detach().cpu().contiguous() for k,v in ex.items() if v is not None};ex.update(edit)
                sr.atomic_tensors(ex,folder/'conditions.safetensors');del ex,edit,low
                print('text conditions '+key,flush=True)
        release(pipe,torch);del pipe
    need=[j for j in pending if not (j[2]/'latent.safetensors').exists()]
    if need:
        stage('denoise');pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'dit');sr.load_adapter(pipe,LORA,1.)
        gc.collect();torch.cuda.empty_cache();sigma=sr.turbo_sigmas(sr.DEFAULT_MODEL)[-1]
        with torch.no_grad():
            for job,key,folder,identity in need:
                ex=load_file(str(folder/'conditions.safetensors'))
                tensors={k:v.to(device=sr.DEVICE) for k,v in ex.items() if k!='target'}
                noise=torch.randn(ex['target'].shape,generator=torch.Generator(device='cpu').manual_seed(2026)).to(device=sr.DEVICE,dtype=sr.DTYPE)
                latent=ex['target'].to(device=sr.DEVICE,dtype=sr.DTYPE).lerp(noise,sigma)
                velocity=sr.predict(pipe,tensors,latent,sigma,kv_cache=None)
                result=(latent.float()-sigma*velocity.float()).to(sr.DTYPE).detach().cpu().contiguous()
                sr.atomic_tensors({'latent':result},folder/'latent.safetensors')
                del ex,tensors,noise,latent,velocity,result;print('denoised '+key,flush=True)
        release(pipe,torch);del pipe
    stage('decode');pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'vae')
    with torch.no_grad():
        for job,key,folder,identity in pending:
            latent=load_file(str(folder/'latent.safetensors'))['latent'].to(device=sr.DEVICE,dtype=sr.DTYPE)
            decoded=pipe.vae.decode(latent,tiled=tiling(job),tile_size=768,tile_stride=640)
            image=sr.clean_rgba(pipe.vae_output_to_image(decoded))
            if image.mode!='RGBA' or list(image.size)!=job['native_size']:raise ValueError('Unexpected native RGBA geometry')
            image.save(out/'native'/(key+'.png'));tile=image.crop(job['crop']);tile.save(out/'tiles'/(key+'.png'))
            baseline=Image.open(job['source']).getchannel('A').resize(tile.size,Image.Resampling.NEAREST)
            old=np.asarray(baseline)>127;new=np.asarray(tile.getchannel('A'))>127
            iou=float((old&new).sum()/max(1,(old|new).sum()))
            write_json(out/'records'/(key+'.json'),dict(identity=identity,tile_sha256=sha(out/'tiles'/(key+'.png')),
                native_sha256=sha(out/'native'/(key+'.png')),output_alpha_native=True,source_mask_reapplied=False,
                size=list(tile.size),alpha_extrema=list(tile.getchannel('A').getextrema()),
                source_mask_iou_for_review_only=iou,rgba_crop_pixel_exact=True,vae_tiled=tiling(job)))
            del latent,decoded,image,tile,baseline,old,new
            for name in ['edit.safetensors','conditions.safetensors','latent.safetensors']:(folder/name).unlink(missing_ok=True)
            print('saved native RGBA '+key,flush=True)
    release(pipe,torch);del pipe
    write_json(out/'progress.json',dict(stage='patches-complete',completed=len(plan['jobs']),total=len(plan['jobs']),updated=time.time()))


def stitch(plan,out):
    """Blend only generated premultiplied RGBA patches; no source alpha or source RGB is overlaid."""
    if not plan['spatial_tile']['enabled']:return
    for sample in plan['samples']:
        width,height=sample['native_size'];rgb=np.zeros((height,width,3),np.float32)
        alpha=np.zeros((height,width),np.float32);weight=np.zeros((height,width),np.float32)
        patches=[]
        for job in plan['jobs']:
            if job['parent_id']!=sample['id']:continue
            key=f'{job["id"]:05d}';pixels=np.array(Image.open(out/'tiles'/(key+'.png')).convert('RGBA'),np.float32)/255
            x,y=job['position'];h,w=pixels.shape[:2];wx=np.ones(w,np.float32);wy=np.ones(h,np.float32)
            if x>0:wx[:min(256,w)]=np.linspace(.001,1,min(256,w))
            if x+w<width:wx[-min(256,w):]*=np.linspace(1,.001,min(256,w))
            if y>0:wy[:min(256,h)]=np.linspace(.001,1,min(256,h))
            if y+h<height:wy[-min(256,h):]*=np.linspace(1,.001,min(256,h))
            weights=wy[:,None]*wx[None,:];a=pixels[:,:,3]
            rgb[y:y+h,x:x+w]+=pixels[:,:,:3]*(a*weights)[:,:,None]
            alpha[y:y+h,x:x+w]+=a*weights;weight[y:y+h,x:x+w]+=weights
            patches.append(dict(id=job['id'],position=[x,y],sha256=sha(out/'native'/(key+'.png'))))
        if (weight<=0).any():raise ValueError('Uncovered foreground patch pixels')
        rgb=np.divide(rgb,alpha[:,:,None],out=np.zeros_like(rgb),where=alpha[:,:,None]>1e-8)
        pixels=np.rint(np.clip(np.concatenate([rgb,(alpha/weight)[:,:,None]],axis=2),0,1)*255).astype(np.uint8)
        pixels[pixels[:,:,3]==0,:3]=0;native=Image.fromarray(pixels);key=f'{sample["id"]:05d}'
        native.save(out/'native'/(key+'.png'));tile=native.crop(sample['crop']);tile.save(out/'tiles'/(key+'.png'))
        old=np.asarray(Image.open(sample['source']).getchannel('A').resize(tile.size,Image.Resampling.NEAREST))>127
        new=np.asarray(tile.getchannel('A'))>127
        write_json(out/'records'/(key+'.json'),dict(tile_sha256=sha(out/'tiles'/(key+'.png')),
            native_sha256=sha(out/'native'/(key+'.png')),source_mask_reapplied=False,output_alpha_native=False,
            generated_alpha_only=True,
            source_mask_iou_for_review_only=float((old&new).sum()/max(1,(old|new).sum())),
            spatial_tiles=patches,blend='feathered premultiplied generated RGBA only',size=sample['size']))
        print('Stitched sample '+key,flush=True)
    write_json(out/'progress.json',dict(stage='pilot-complete',completed=6,total=6,updated=time.time()))


def main():
    """Limit this invocation to six pilot cases; batch installation requires later user acceptance."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--plan-only',action='store_true')
    parser.add_argument('--spatial-tile',action='store_true')
    args=parser.parse_args();plan=prepare(args.repo.resolve(),args.out.resolve(),args.spatial_tile)
    if not args.plan_only:generate(plan,args.out.resolve());stitch(plan,args.out.resolve())


if __name__=='__main__':main()
