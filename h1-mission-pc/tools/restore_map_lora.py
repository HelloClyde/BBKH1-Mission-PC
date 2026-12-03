"""Restore used map tiles with one true neighbor ring and the selected Qwen ground LoRA."""
import argparse
from collections import Counter, OrderedDict, defaultdict
import gc
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import sys
import time

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from mission_assets.ground_context import map_cells, compose_ground
from mission_assets.ground_edges import EDGE_POLICY, clean_source_tile, diamond_mask, repair_center
from mission_assets.ground_input import INPUT_POLICY, fit_context_rgb, model_condition

PROJECT=Path('E:/qwen-image2.1_超分')
LORA=PROJECT/'runs/v17b-ground-pairs/rgba-sr-step-00100.safetensors'
LORA_SHA='794d9127207b3c8e6a1a3fd1061f44ed39fef816ee695e20838ed6cf733074e7'
PRIORITY=('Restore this exact isometric game ground. Preserve the existing material, colors, '
    'lighting, paving stone shapes, joint positions, soil, grass, snow, lava, and water where '
    'they already appear. Recover readable existing edges and fine natural material texture. '
    'Keep the original ground layout and transparency. Do not add objects, paving stones, '
    'plants, lettering, outlines, or change one ground material into another. '
    'The alpha channel is the transparency condition. Fitted RGB underneath '
    'transparent pixels is padding and must remain invisible.')
DENSITY=6
EDGE_IMPLEMENTATION=Path(__file__).parent/'mission_assets/ground_edges.py'
INPUT_IMPLEMENTATION=Path(__file__).parent/'mission_assets/ground_input.py'

def sha(path):
    """Hash only relevant small inputs, output frames and the one selected adapter."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def write_json(path,value):
    """Keep progress resumable even if a worker is interrupted."""
    path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    tmp=path.with_suffix(path.suffix+'.new')
    tmp.write_text(json.dumps(value,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    tmp.replace(path)

def original_tile(atlas,slot,columns):
    """Retain exact source pixels except the game's reserved exact magenta key."""
    x,y=slot%columns*64,slot//columns*32
    pixels=np.array(atlas.crop((x,y,x+64,y+32)).convert('RGBA'))
    pixels[np.all(pixels[:,:,:3]==[255,0,255],axis=2)]=0
    return Image.fromarray(pixels)

def center_mask():
    """Compute the native half-open diamond at 6x density, without resizing an old mask."""
    return diamond_mask()

def make_plan(assets,base,out):
    """Cover every used non-solid source frame with a genuine, modal map neighborhood."""
    dest=out/'plan.json'
    if dest.exists():
        plan=json.loads(dest.read_text(encoding='utf-8'))
        if plan.get('final_edge_policy')!=EDGE_POLICY or plan.get('edge_implementation_sha256')!=sha(EDGE_IMPLEMENTATION):
            raise ValueError('This cached plan predates the boundary/key correction. Keep the native masters and use repair_map_lora_edges.py, or select a new inference output directory.')
        if plan.get('input_policy')!=INPUT_POLICY or plan.get('input_implementation_sha256')!=sha(INPUT_IMPLEMENTATION):
            raise ValueError('This plan uses different input RGB fitting. Use a new inference output directory.')
        assert plan['lora_sha256']==LORA_SHA and sha(LORA)==LORA_SHA
        assert sha(base/'profile.json')==plan['base_profile_sha256']
        return plan
    out.mkdir(parents=True,exist_ok=True)
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    profile=json.loads((base/'profile.json').read_text())
    resources={r['id']:r for r in profile['resources']}
    refs=defaultdict(set); candidates={};pixel_hashes={};key_ids={}; maps=[]
    occurrences=0;pure_slots=0
    def identity(tile):
        key=tile if isinstance(tile,str) else json.dumps(tile,sort_keys=True)
        if key not in key_ids:key_ids[key]=len(key_ids)
        return key_ids[key]
    for entry in entries.values():
        if entry['type']!=3:continue
        raw=(assets/entry['editable']).read_bytes()
        image_id,columns,rows=struct.unpack_from('<H2xHH',raw,2)
        image_entry=entries[image_id];metadata=image_entry['image']
        if (metadata['tile_width'],metadata['tile_height'])!=(64,32):
            raise ValueError('Unsupported map tile geometry: '+str(entry['id']))
        resource=resources[image_id]; tiles=resource['tiles']
        _,_,_,cells=map_cells(raw,len(tiles))
        placements={(c['x'],c['y']):c['slot'] for c in cells}
        occurrences+=len(cells)
        used=set(placements.values())
        with Image.open(assets/image_entry['editable']) as original:
            atlas=original.convert('RGBA')
        for slot in used:
            tile=tiles[slot]
            if not isinstance(tile,str):
                pure_slots+=1;continue
            key=Path(tile).stem
            signature=hashlib.sha256(original_tile(atlas,slot,metadata['width']//64).tobytes()).hexdigest()
            if key in pixel_hashes and pixel_hashes[key]!=signature:
                raise ValueError('Shared frame ID has different source pixels: '+key)
            pixel_hashes[key]=signature
            refs[key].add((entry['id'],image_id,slot))
        ids=[identity(tile) for tile in tiles]
        for cell in cells:
            x,y,slot=cell['x'],cell['y'],cell['slot']
            if not isinstance(tiles[slot],str):continue
            key=Path(tiles[slot]).stem
            neighbors=[];valid=0
            for a in (-1,0,1):
                for b in (-1,0,1):
                    pos=(x+32*(a-b),y+16*(a+b))
                    other=placements.get(pos)
                    neighbors.append(-1 if other is None else ids[other])
                    valid+=other is not None
            sign=(key,tuple(neighbors))
            if sign in candidates:candidates[sign]['count']+=1
            else:candidates[sign]=dict(map_id=entry['id'],image_id=image_id,slot=slot,x=x,y=y,count=1,valid=valid)
        maps.append(dict(map_id=entry['id'],image_id=image_id,columns=columns,rows=rows,
            map_file=entry['editable'],atlas_file=image_entry['editable'],
            map_sha256=sha(assets/entry['editable']),atlas_sha256=sha(assets/image_entry['editable']),
            used_slots=sorted(used),cells=len(cells)))
    chosen={}
    for (key,ring),c in candidates.items():
        score=(c['valid'],c['count'])
        if key not in chosen or score>chosen[key][0]:chosen[key]=(score,c)
    jobs=[]
    for key,(_,c) in chosen.items():
        job=dict(key=key,**c,references=[dict(map_id=m,image_id=i,slot=s) for m,i,s in sorted(refs[key])],
            source_pixel_sha256=pixel_hashes[key],context_size=[192,96],output_context_size=[1152,576],
            crop=[384,192,768,384],tile_size=[384,192],density=6,
            raw_native_reusable_across_contexts=False,reused_export_requires_policy=EDGE_POLICY)
        jobs.append(job)
    jobs.sort(key=lambda j:(not any(r['map_id']==742 for r in j['references']),j['map_id'],j['y'],j['x']))
    for index,job in enumerate(jobs):job['index']=index
    assert len(jobs)==len(refs) and len(maps)==30
    assert sha(LORA)==LORA_SHA
    plan=dict(format='h1-map-neighbor-lora',version=1,created=time.time(),assets=str(assets),base=str(base),
        base_profile_sha256=sha(base/'profile.json'),source_manifest_sha256=sha(assets/'manifest.json'),
        lora=str(LORA),lora_sha256=LORA_SHA,source_project=str(PROJECT),
        implementation_sha256=sha(PROJECT/'qwen_rgba_sr.py'),seed=2026,strength=1.,priority=PRIORITY,
        final_edge_policy=EDGE_POLICY,edge_implementation_sha256=sha(EDGE_IMPLEMENTATION),
        input_policy=INPUT_POLICY,input_implementation_sha256=sha(INPUT_IMPLEMENTATION),
        target_density=6,model_native_scale=2,conditioning_size=[576,288],maps=maps,jobs=jobs,
        map_count=len(maps),placements=occurrences,unique_used_frames=len(jobs),
        referenced_resource_slots=sum(map(len,refs.values())),code_solid_slots=pure_slots,
        selection='Most frequent fully observed real neighbor ring for each exact source frame; incomplete outer-map rings retain transparent padding',
        integration='Standalone terrain profile; accepted world-position surface remains untouched',
        game_assets_changed=False)
    write_json(dest,plan)
    print(json.dumps({k:plan[k] for k in ['map_count','placements','unique_used_frames','referenced_resource_slots','code_solid_slots']},ensure_ascii=False),flush=True)
    return plan

class Contexts:
    """Cache only two original map canvases; do not materialize HD whole-world images."""
    def __init__(self,plan,assets):
        self.maps={m['map_id']:m for m in plan['maps']};self.assets=assets;self.cache=OrderedDict()

    def get(self,job):
        mid=job['map_id']
        if mid not in self.cache:
            record=self.maps[mid]
            raw=(self.assets/record['map_file']).read_bytes()
            assert sha(self.assets/record['map_file'])==record['map_sha256']
            assert sha(self.assets/record['atlas_file'])==record['atlas_sha256']
            with Image.open(self.assets/record['atlas_file']) as atlas:
                atlas=atlas.convert('RGBA')
                # Resolve the key before compositing or interpolation, including near-key fringes.
                pixels=np.array(atlas)
                for slot in range(atlas.width//64*(atlas.height//32)):
                    x,y=slot%(atlas.width//64)*64,slot//(atlas.width//64)*32
                    cleaned,_=clean_source_tile(Image.fromarray(pixels[y:y+32,x:x+64]))
                    pixels[y:y+32,x:x+64]=np.asarray(cleaned)
                atlas=Image.fromarray(pixels)
                _,cols,rows,cells=map_cells(raw,atlas.width//64*(atlas.height//32))
                self.cache[mid]=compose_ground(atlas,cols,rows,cells)
            if len(self.cache)>2:self.cache.popitem(last=False)
        canvas=self.cache.pop(mid);self.cache[mid]=canvas
        x,y=job['x'],job['y']
        return fit_context_rgb(canvas.crop((x-64,y-32,x+128,y+64)))

    def original(self,job):
        """Read the center's own colors, independently of overlapping neighbor pixels."""
        meta=self.maps[job['map_id']]
        with Image.open(self.assets/meta['atlas_file']) as atlas:
            columns=atlas.width//64;slot=job['slot'];x,y=slot%columns*64,slot//columns*32
            return atlas.crop((x,y,x+64,y+32)).convert('RGBA')

def release(pipe,torch):
    """Explicitly release a large model before the next component is loaded."""
    for name in ('text_encoder','dit','vae'):
        if hasattr(pipe,name):setattr(pipe,name,None)
    gc.collect();torch.cuda.empty_cache()

def progress(out,plan,stage,done,**extra):
    write_json(out/'progress.json',dict(stage=stage,completed=done,total=len(plan['jobs']),updated=time.time(),**extra))

def generate(plan,assets,out,batch_size,limit=0):
    """Process bounded caches through VAE encode, text encode, DiT and VAE decode phases."""
    import torch
    from safetensors.torch import load_file,save_file
    from transformers import AutoProcessor
    from diffsynth.pipelines.qwen_image_21 import QwenImage21Pipeline,QwenImage21Unit_EditImageEmbedder,QwenImage21Unit_PromptEmbedder
    sys.path.insert(0,str(PROJECT))
    import qwen_rgba_sr as sr
    from rgba_sr import resize_rgba,restoration_prompt
    assert sha(LORA)==plan['lora_sha256'] and sha(PROJECT/'qwen_rgba_sr.py')==plan['implementation_sha256']
    inputs=out/'inputs';tiles=out/'tiles';records=out/'records';native=out/'native-centers'
    for path in (inputs,tiles,records,native,out/'samples',out/'cache'):path.mkdir(exist_ok=True)
    prompt=restoration_prompt(True,plan['priority'])
    jobs=plan['jobs'];complete=set()
    for job in jobs:
        record_path=records/(job['key']+'.json')
        if record_path.exists():
            record=json.loads(record_path.read_text())
            assert record['lora_sha256']==LORA_SHA and record['prompt']==prompt
            assert record.get('edge_policy')==EDGE_POLICY, 'Legacy exports require explicit edge repair'
            assert sha(tiles/(job['key']+'.png'))==record['tile_sha256']
            complete.add(job['key'])
    contexts=Contexts(plan,assets);geometry=center_mask()
    sample_maps=set()
    for job in jobs:
        if (out/'samples'/f"map-{job['map_id']:05d}.png").exists():sample_maps.add(job['map_id'])
    print(f'Resume: {len(complete)}/{len(jobs)} completed',flush=True)
    stop_after=min(len(jobs),len(complete)+limit) if limit else len(jobs)
    while len(complete)<stop_after:
        if shutil.disk_usage(out).free<2*2**30:raise OSError('Less than 2 GiB free; resume after freeing disk space')
        batch=[j for j in jobs if j['key'] not in complete][:min(batch_size,stop_after-len(complete))]
        todo=[]
        for job in batch:
            key=job['key'];folder=out/'cache'/key;folder.mkdir(exist_ok=True)
            source=contexts.get(job);source.save(inputs/(key+'.png'))
            identity=dict(lora_sha256=LORA_SHA,input_sha256=sha(inputs/(key+'.png')),prompt=prompt,
                seed=2026,strength=1.,size=[1152,576],crop=[384,192,768,384],
                edge_policy=EDGE_POLICY,neighbor_context=[job['map_id'],job['x'],job['y']],
                input_policy=INPUT_POLICY,input_implementation_sha256=sha(INPUT_IMPLEMENTATION),
                edge_implementation_sha256=sha(EDGE_IMPLEMENTATION))
            if (folder/'identity.json').exists():assert json.loads((folder/'identity.json').read_text())==identity
            else:write_json(folder/'identity.json',identity)
            todo.append((job,folder,identity))
        progress(out,plan,'vae-encode',len(complete),batch=[j['index'] for j in batch])
        need=[item for item in todo if not (item[1]/'edit.safetensors').exists() and not (item[1]/'latent.safetensors').exists()]
        if need:
            pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'vae')
            pipe.processor=AutoProcessor.from_pretrained(sr.DEFAULT_MODEL/'processor',local_files_only=True)
            unit=QwenImage21Unit_EditImageEmbedder()
            with torch.no_grad():
                for job,folder,_ in need:
                    low=model_condition(Image.open(inputs/(job['key']+'.png')).convert('RGBA'))
                    low.save(folder/'actual-vae-input.png')
                    low.convert('RGB').save(folder/'actual-vae-rgb.png')
                    low.getchannel('A').save(folder/'actual-input-alpha.png')
                    edit=unit.process(pipe,low,576,1152,False,256,192)
                    assert np.array_equal(np.asarray(edit['edit_image'][0]),np.asarray(low)), 'Edit resizer changed fitted RGB'
                    anchor=pipe.vae.encode(pipe.preprocess_image(low),tiled=False)
                    sr.atomic_tensors({'edit_latent':edit['edit_latents'][0].detach().cpu().contiguous(),
                                       'target':anchor.detach().cpu().contiguous()},folder/'edit.safetensors')
                    del edit,anchor,low
            release(pipe,torch);del pipe
        progress(out,plan,'text-encode',len(complete))
        need=[item for item in todo if not (item[1]/'conditions.safetensors').exists() and not (item[1]/'latent.safetensors').exists()]
        if need:
            pipe=QwenImage21Pipeline(device=sr.DEVICE,torch_dtype=sr.DTYPE)
            pipe.text_encoder=sr.load_component([sr.DEFAULT_MODEL/'text_encoder/model.safetensors'],'qwen_image_21_text_encoder')
            pipe.processor=AutoProcessor.from_pretrained(sr.DEFAULT_MODEL/'processor',local_files_only=True)
            pipe.vram_management_enabled=pipe.check_vram_management_state()
            pipe.eval().requires_grad_(False)
            prompt_unit=QwenImage21Unit_PromptEmbedder();edit_unit=QwenImage21Unit_EditImageEmbedder()
            print(f'Text encoding batch of {len(need)}; completed {len(complete)}/{len(jobs)}',flush=True)
            with torch.no_grad():
                for index,(job,folder,_) in enumerate(need,1):
                    low=model_condition(Image.open(inputs/(job['key']+'.png')).convert('RGBA'))
                    edit=load_file(str(folder/'edit.safetensors'))
                    resized=edit_unit.resize_edit_image(pipe,[low],1152*576)
                    ex=prompt_unit.process(pipe,prompt,resized,[edit['edit_latent']])
                    ex={k:v.detach().cpu().contiguous() for k,v in ex.items() if v is not None}
                    ex.update(edit);sr.atomic_tensors(ex,folder/'conditions.safetensors')
                    del low,edit,ex
                    if index%16==0:print(f'Text conditions {index}/{len(need)}',flush=True)
            release(pipe,torch);del pipe
        progress(out,plan,'denoise',len(complete))
        need=[item for item in todo if not (item[1]/'latent.safetensors').exists()]
        if need:
            pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'dit');sr.load_adapter(pipe,LORA,1.)
            gc.collect();torch.cuda.empty_cache()
            sigma=sr.turbo_sigmas(sr.DEFAULT_MODEL)[-1]
            print(f'Denoising {len(need)} centers; completed {len(complete)}/{len(jobs)}',flush=True)
            @torch.no_grad()
            def denoise(ex):
                tensors={k:v.to(device=sr.DEVICE) for k,v in ex.items() if k!='target'}
                noise=torch.randn((1,64,36,72),generator=torch.Generator(device='cpu').manual_seed(2026)).to(device=sr.DEVICE,dtype=sr.DTYPE)
                latent=ex['target'].to(device=sr.DEVICE,dtype=sr.DTYPE).lerp(noise,sigma)
                velocity=sr.predict(pipe,tensors,latent,sigma,kv_cache=None)
                return (latent.float()-sigma*velocity.float()).to(sr.DTYPE).detach().cpu().contiguous()
            for index,(job,folder,_) in enumerate(need,1):
                latent=denoise(load_file(str(folder/'conditions.safetensors')))
                sr.atomic_tensors({'latent':latent},folder/'latent.safetensors');del latent
                if index%16==0:print(f'Denoised {index}/{len(need)}',flush=True)
            del denoise
            release(pipe,torch);del pipe
        progress(out,plan,'decode',len(complete))
        pipe=sr.load_pipeline(sr.DEFAULT_MODEL,'vae')
        with torch.no_grad():
            for job,folder,identity in todo:
                key=job['key']
                latent=load_file(str(folder/'latent.safetensors'))['latent'].to(device=sr.DEVICE,dtype=sr.DTYPE)
                decoded=pipe.vae.decode(latent,tiled=False)
                image=sr.clean_rgba(pipe.vae_output_to_image(decoded))
                assert image.size==(1152,576) and image.mode=='RGBA'
                center=image.crop((384,192,768,384));center.save(native/(key+'.png'))
                source_tile=contexts.original(job)
                context_center=Image.open(inputs/(key+'.png')).convert('RGBA').crop((64,32,128,64))
                tile,edge_report=repair_center(center,source_tile,context_center)
                pixels=np.array(tile);tile.save(tiles/(key+'.png'))
                with Image.open(native/(key+'.png')) as check:
                    assert check.tobytes()==image.crop((384,192,768,384)).tobytes()
                with Image.open(tiles/(key+'.png')) as check:
                    assert not np.asarray(check)[~geometry].any()
                clean_source,_=clean_source_tile(source_tile)
                old_alpha=np.asarray(clean_source.getchannel('A').resize((384,192),Image.Resampling.NEAREST))
                original_opaque=(old_alpha>=250)&geometry
                lost=int((original_opaque&(np.asarray(center.getchannel('A'))<128)).sum())
                if job['map_id'] not in sample_maps:
                    image.save(out/'samples'/f"map-{job['map_id']:05d}.png");sample_maps.add(job['map_id'])
                record=dict(identity,**job,tile_sha256=sha(tiles/(key+'.png')),native_sha256=sha(native/(key+'.png')),
                    native_alpha_extrema=list(center.getchannel('A').getextrema()),
                    crop_pixel_exact=True,alpha_geometry_only=False,source_mask_enlarged=False,
                    edge_policy=EDGE_POLICY,edge_report=edge_report,
                    qa_original_opaque_pixels=int(original_opaque.sum()),qa_opaque_lost=lost,
                    qa_visual_review_flag=lost>max(20,int(original_opaque.sum())*.01) or edge_report['remaining_key_spill']>0 or (not edge_report['key_transition'] and edge_report['remaining_hot_edge']>0),
                    full_context_pixel_sha256=hashlib.sha256(image.tobytes()).hexdigest())
                write_json(records/(key+'.json'),record)
                complete.add(key)
                del latent,decoded,image,center,tile,pixels
                # Only newly-created and verified cache files are removed; inputs and final PNGs remain.
                for name in ('edit.safetensors','conditions.safetensors','latent.safetensors','identity.json'):
                    (folder/name).unlink(missing_ok=True)
                # Actual VAE-input PNGs are retained for input-color verification.
                if not any(folder.iterdir()):folder.rmdir()
                if len(complete)%16==0:print(f'Finished map tiles {len(complete)}/{len(jobs)}',flush=True)
                progress(out,plan,'decode',len(complete))
        release(pipe,torch);del pipe
        print(f'Batch complete: {len(complete)}/{len(jobs)}',flush=True)
    progress(out,plan,'generated' if len(complete)==len(jobs) else 'pilot-generated',len(complete))
    return len(complete)==len(jobs)

def map_reviews(plan,base,out):
    """Reassemble real map neighborhoods from final PNGs without generating a whole HD world."""
    assets=Path(plan['assets'])
    profiles={r['id']:r for r in json.loads((base/'profile.json').read_text())['resources']}
    contexts=Contexts(plan,assets)
    font=ImageFont.truetype('C:/Windows/Fonts/msyh.ttc',22)
    reports=[]
    folder=out/'map-review';folder.mkdir(exist_ok=True)
    for record in plan['maps']:
        raw=(assets/record['map_file']).read_bytes();resource=profiles[record['image_id']]
        _,cols,rows,cells=map_cells(raw,len(resource['tiles']))
        legal=[c for c in cells if 128<=c['x']<=cols*32-192 and 64<=c['y']<=rows*8-96
               and isinstance(resource['tiles'][c['slot']],str)]
        if record['map_id']==742:
            selected=next(c for c in cells if c['x']==2048 and c['y']==1440)
        else:
            selected=min(legal,key=lambda c:(c['x']-cols*16)**2+(c['y']-rows*4)**2)
        x,y=selected['x']-64,selected['y']-32
        original=contexts.get(dict(selected,map_id=record['map_id']))
        composed=Image.new('RGBA',(1152,576))
        cache={};drawn=0
        for cell in cells:
            cx,cy=cell['x'],cell['y']
            if cx+64<=x or cx>=x+192 or cy+32<=y or cy>=y+96:continue
            slot=cell['slot']
            if slot not in cache:
                tile=resource['tiles'][slot]
                if isinstance(tile,dict):
                    cache[slot]=Image.new('RGBA',(384,192),tuple(tile['solid']))
                else:
                    with Image.open(out/'tiles'/(Path(tile).stem+'.png')) as image:cache[slot]=image.convert('RGBA')
            image=cache[slot]
            left,top=max(0,(cx-x)*6),max(0,(cy-y)*6)
            right,bottom=min(1152,(cx+64-x)*6),min(576,(cy+32-y)*6)
            crop=image.crop((left-(cx-x)*6,top-(cy-y)*6,right-(cx-x)*6,bottom-(cy-y)*6))
            composed.alpha_composite(crop,(left,top));drawn+=1
        composed.save(folder/f"map-{record['map_id']:05d}-new.png")
        original.save(folder/f"map-{record['map_id']:05d}-original.png")
        sheet=Image.new('RGB',(2304,622),(240,240,240));draw=ImageDraw.Draw(sheet)
        for col,(label,panel) in enumerate([('原图整数放大',original.resize((1152,576),Image.Resampling.NEAREST)),('LoRA 图块按真实位置拼回',composed)]):
            bg=Image.new('RGBA',(1152,576),(65,65,65,255));bg.alpha_composite(panel)
            sheet.paste(bg.convert('RGB'),(1152*col,42));draw.text((1152*col+10,9),label,font=font,fill='black')
        sheet.save(folder/f"map-{record['map_id']:05d}-comparison.jpg",quality=96)
        reports.append(dict(map_id=record['map_id'],world_box=[x,y,x+192,y+96],drawn_cells=drawn,
            comparison=f"map-review/map-{record['map_id']:05d}-comparison.jpg"))
    write_json(out/'map-review.json',reports)

def finish(plan,base,out):
    """Validate full coverage and export a standalone terrain-only profile and review sheets."""
    profile=json.loads((base/'profile.json').read_text())
    map_ids={m['image_id'] for m in plan['maps']}
    jobs={j['key']:j for j in plan['jobs']}
    generated=set();stats=Counter();flags=[]
    for key,job in jobs.items():
        record=json.loads((out/'records'/(key+'.json')).read_text())
        assert record['lora_sha256']==LORA_SHA and record['crop_pixel_exact']
        assert record.get('edge_policy')==EDGE_POLICY
        edge_report=record['edge_report']
        assert edge_report['remaining_key_spill']==0 and (edge_report['key_transition'] or edge_report['remaining_hot_edge']==0), 'Unresolved boundary contamination; retain native outputs for review'
        if record.get('qa_visual_review_flag'):flags.append(dict(key=key,map_id=job['map_id'],slot=job['slot'],opaque_lost=record['qa_opaque_lost']))
        assert sha(out/'tiles'/(key+'.png'))==record['tile_sha256']
        with Image.open(out/'tiles'/(key+'.png')) as image:
            assert image.mode=='RGBA' and image.size==(384,192)
        generated.add(key)
    resources=[];unused=[]
    for resource in profile['resources']:
        if resource['id'] not in map_ids:continue
        r=dict(resource,width=384,height=192,tiles=[])
        for slot,tile in enumerate(resource['tiles']):
            if isinstance(tile,dict):r['tiles'].append(tile);stats['code_solid_slots']+=1
            elif Path(tile).stem in generated:
                r['tiles'].append('tiles/'+Path(tile).stem+'.png');stats['lora_resource_slots']+=1
            else:
                r['tiles'].append(dict(original_frame=slot));unused.append([resource['id'],slot])
        resources.append(r)
    partial=dict(format=profile['format'],version=profile['version'],complete=True,render=profile['render'],
        source_sha256=profile['source_sha256'],resources=resources,
        provenance=dict(method='Qwen-Image-2.1 Turbo ground LoRA V17B step100, true neighbors, native center and own-material boundary export',
            edge_policy=EDGE_POLICY,raw_native_reusable_across_contexts=False,
            lora_sha256=LORA_SHA,plan='plan.json',standalone_terrain_only=True))
    write_json(out/'profile.json',partial)
    font=ImageFont.truetype('C:/Windows/Fonts/msyh.ttc',16)
    for offset in range(0,len(plan['jobs']),64):
        page=plan['jobs'][offset:offset+64]
        sheet=Image.new('RGB',(1024,8*88),(60,60,60));draw=ImageDraw.Draw(sheet)
        for index,job in enumerate(page):
            x,y=index%8*128,index//8*88
            with Image.open(out/'tiles'/(job['key']+'.png')) as tile:
                thumb=tile.resize((128,64),Image.Resampling.LANCZOS)
                bg=Image.new('RGBA',(128,64),(90,90,90,255));bg.alpha_composite(thumb)
                sheet.paste(bg.convert('RGB'),(x,y+20))
            draw.text((x+2,y+1),f"{job['image_id']}/{job['slot']}",font=font,fill='white')
        (out/'review').mkdir(exist_ok=True)
        sheet.save(out/'review'/f'page-{offset//64:03d}.jpg',quality=94)
    map_reviews(plan,base,out)
    write_json(out/'completion.json',dict(complete=True,generated_unique_frames=len(generated),
        map_count=len(plan['maps']),covered_used_resource_slots=plan['referenced_resource_slots'],
        original_placements=plan['placements'],stats=dict(stats),
        unused_slots_retained_as_original=unused,game_runtime_installed=False,
        alpha_review_flags=flags,all_30_map_sample_reassemblies=True,
        source_masters_modified=False,profile='profile.json',review='review/',
        limitation='Representative true neighbor ring per unique source tile; per-occurrence variants and elimination of all seams are not claimed.'))
    (out/'README.txt').write_text('H1 全地图地表 LoRA 图块\n\n'
        '30 张地图的全部在用非纯色图块，按原图内容去重，每张选择真实地图中的完整邻接代表位置，'
        '拼一圈 192x96 → 目标尺寸1152x576 → 原坐标裁中心384x192。Qwen原生2x，条件先对齐576x288。\n'
        'LoRA：V17B 地面第100步，强度1，种子2026。原生 RGBA 中心保存在 native-centers/；'
        'tiles/ 按固定地图菱形导出，并用模型内部颜色修复邻格串色；洋红透明过渡按新 RGB／新 Alpha 去串色，没有放大套回旧图遮罩。inputs/ 与 records/ 保存原图上下文、坐标和指纹。\n'
        'profile.json 是独立的地表专用回包输入，仅含30套地图图集；无实际摆放位置的废弃槽位保持原图，'
        '纯色/空白槽位按代码处理，不伪造邻接。原始母版与游戏运行目录未改动。\n'
        '这批采用每个独特原图的代表邻接，不是对348750个摆放位置分别生成；仍可能存在邻接差异和接缝。'
        'review/ 是全量缩略检查页，不能把几何与覆盖检查当成逐图美术验收。\n',encoding='utf-8-sig')
    progress(out,plan,'complete',len(jobs))
    print('All map tile masters complete: '+str(out),flush=True)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--plan-only',action='store_true')
    parser.add_argument('--batch-size',type=int,default=64)
    parser.add_argument('--limit',type=int,default=0,help='Generate only this many additional frames for a pipeline check; never marks a partial profile complete.')
    parser.add_argument('--keys',nargs='+',help='Generate an explicit pilot subset only; never export it as a full profile')
    args=parser.parse_args()
    assets,base,out=(p.resolve() for p in (args.assets,args.base,args.out))
    if out==base or out.is_relative_to(base) or out.is_relative_to(assets):parser.error('Use a separate output directory')
    if not 1<=args.batch_size<=128:parser.error('Batch size must be 1..128')
    plan=make_plan(assets,base,out)
    if not args.plan_only:
        if args.keys:
            wanted=set(args.keys);selected=[j for j in plan['jobs'] if j['key'] in wanted]
            if len(selected)!=len(wanted):parser.error('Unknown pilot key')
            pilot=dict(plan,jobs=selected)
            complete=generate(pilot,assets,out,args.batch_size,args.limit)
            write_json(out/'pilot-completion.json',dict(complete=complete,keys=sorted(wanted),input_policy=INPUT_POLICY,full_profile_exported=False))
            return
        complete=generate(plan,assets,out,args.batch_size,args.limit)
        if complete:finish(plan,base,out)

if __name__=='__main__':main()
