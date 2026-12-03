"""Recorded full-map FLUX restoration with actual neighbors and unchanged 6x geometry."""
import argparse
from collections import defaultdict
import functools
import hashlib
import json
from pathlib import Path
import shutil
import time

import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt
import requests

from mission_assets.flux_surface import surface_workflow
from mission_assets.ground_context import map_cells
from mission_assets.ground_edges import diamond_mask, repair_center
from restore_map_lora import sha, write_json
from restore_menu_flux_regions import color_match
from trial_map_flux_detail import COMMON

PROMPT = COMMON + ('Use the source image as a strict surface and material reference. '
    'Recover only fine microtexture belonging to each existing surface. Preserve exact '
    'surface types, shape, coverage, color, flatness, feature scale and lighting. '
    'The coarse diamond seams are an old texture artifact, not new surface boundaries. '
    'Resolve them into a continuous version of the SAME original material. '
    'Do not introduce a different ground material, new flooring or a new layout.')

SNOW_MAPS = {732,746,754,758,764,768,838}
SNOW_PROMPT = ('High-resolution restoration of this exact snowy winter game ground. '
    'The white areas are soft bright WHITE POWDER SNOW covering the ground. '
    'Recover delicate natural snow grains, tiny ice crystals, fine windblown powder, '
    'very shallow soft snow depressions and existing tiny dry stems. Keep the snow '
    'blanket soft, continuous, bright white and gently cool. Dark exposed earth and '
    'existing bare paths remain only in their exact original dark regions. '
    'Pale blue frozen water remains smooth ice in its exact original region, with '
    'delicate frost and fine hairline ice details. Preserve every snow/soil/ice '
    'boundary, feature scale, existing path, layout and original color palette. '
    'The diamond seams are old texture artifacts; blend them into continuous snow. '
    'No new roads, cobblestones, paving slabs, masonry, brickwork, rubble piles, '
    'tile mosaic, buildings, characters, letters, borders or new objects. '
    'Flat isometric ground surface in neutral diffuse winter daylight.')


def prepare(repo, out):
    """Cover every unique frame with a safe center inside a genuine neighboring patch."""
    old = json.loads((repo/'assets/mission-map-lora-v17b/plan.json').read_text())
    ids = {m['image_id'] for m in old['maps']}
    resources = [r for r in json.loads((repo/'assets/mission-hd-scene/profile.json').read_text())['resources'] if r['id'] in ids]
    identity = hashlib.sha256(json.dumps(resources,sort_keys=True).encode()).hexdigest()
    if (out/'plan.json').exists():
        plan = json.loads((out/'plan.json').read_text())
        if plan['source_terrain_sha256'] != identity:
            raise ValueError('Source changed; select a new restoration directory')
        return plan
    by_id = {r['id']:r for r in resources}; candidates = []; keys = set()
    for meta in old['maps']:
        path = repo/'assets/mission'/meta['map_file']
        if sha(path) != meta['map_sha256']: raise ValueError('Map changed')
        _,_,_,cells = map_cells(path.read_bytes(),len(by_id[meta['image_id']]['tiles']))
        buckets = defaultdict(dict)
        for cell in cells:
            tile = by_id[meta['image_id']]['tiles'][cell['slot']]
            if not isinstance(tile,str): continue
            key = Path(tile).stem; keys.add(key)
            buckets[(cell['x']//320,cell['y']//160)].setdefault(key,cell)
        for frames in buckets.values():
            candidates.append(dict(map_id=meta['map_id'],image_id=meta['image_id'],frames=frames))
    if keys != {j['key'] for j in old['jobs']}: raise ValueError('Terrain coverage changed')
    remaining = set(keys); city = [c for c in candidates if c['map_id']==742]
    city_remaining = set().union(*(set(c['frames']) for c in city)); jobs = []
    while remaining:
        choice = max(city if city_remaining else candidates,key=lambda c:len(remaining.intersection(c['frames'])))
        selected = sorted(remaining.intersection(choice['frames']))
        if not selected: raise ValueError('Could not cover every frame')
        frames = {key:choice['frames'][key] for key in selected}
        box = [min(c['x'] for c in frames.values())-64,min(c['y'] for c in frames.values())-32,
               max(c['x'] for c in frames.values())+128,max(c['y'] for c in frames.values())+64]
        jobs.append(dict(index=len(jobs),map_id=choice['map_id'],image_id=choice['image_id'],box=box,frames=frames))
        remaining.difference_update(selected); city_remaining.difference_update(selected)
    files = {t:sha(repo/'assets/mission-hd-scene'/t) for t in {t for r in resources for t in r['tiles'] if isinstance(t,str)}}
    plan = dict(format='h1-map-flux-all',version=1,maps=old['maps'],jobs=jobs,source_resources=resources,
        source_terrain_sha256=identity,source_files_sha256=files,unique_frames=len(keys),map_count=len(ids),
        model='flux-2-klein-9b-fp8.safetensors',denoise=1.0,steps=4,seed=42,target_density=6,inference_density=12,
        tile_size=1024,overlap=128,prompt=PROMPT,
        alpha_policy='Accepted 6x alpha preserved byte-for-byte; RGB-only refinement, no low-resolution mask resizing',
        context_policy='Actual owner diamonds with full neighbor margins; invisible RGB fitted from adjacent ground')
    out.mkdir(parents=True,exist_ok=True); write_json(out/'plan.json',plan)
    write_json(out/'source-profile.json',dict(format='h1-mission-texture-profile',version=1,complete=True,resources=resources))
    print(json.dumps(dict(prepared=True,patches=len(jobs),frames=len(keys),maps=len(ids))),flush=True)
    return plan


class Ground:
    """Sample exactly the native renderer's owner diamonds, including transparent transitions."""
    def __init__(self,repo,meta,resource):
        self.base = repo/'assets/mission-hd-scene'; self.resource = resource
        self.columns,self.rows = meta['columns'],meta['rows']
        path = repo/'assets/mission'/meta['map_file']
        if sha(path)!=meta['map_sha256']: raise ValueError('Map bytes changed')
        self.cells = np.frombuffer(path.read_bytes(),dtype='<u4',offset=36,count=self.rows*self.columns).reshape(self.rows,self.columns)
        with Image.open(repo/'assets/mission'/meta['atlas_file']) as im: self.original = im.convert('RGBA')

    @functools.lru_cache(maxsize=128)
    def frame(self,slot):
        """Fill only raster-edge samples; real cutouts are fitted at the complete-context level."""
        tile = self.resource['tiles'][slot]
        if not isinstance(tile,str): return None
        with Image.open(self.base/tile) as im: pixels = np.array(im.convert('RGBA'))
        visible = pixels[:,:,3]>0
        if not visible.any(): return None
        distance,indices = distance_transform_edt(~visible,return_indices=True)
        rgb = pixels[:,:,:3].copy(); rgb[~visible] = rgb[indices[0][~visible],indices[1][~visible]]
        return rgb,distance

    def render(self,box):
        """Reconstruct actual world neighbors without ever sending the game key color to FLUX."""
        left,top,right,bottom = box; h,w = (bottom-top)*6,(right-left)*6
        yy,xx = np.mgrid[:h,:w].astype(np.float32); wx,wy = left+(xx+.5)/6,top+(yy+.5)/6
        u,v = wx/64+wy/32-.5,-wx/64+wy/32+.5
        a,b = np.floor(u).astype(np.int32),np.floor(v).astype(np.int32); col,row = a-b,2*(a+b)
        valid = (col>=0)&(col<self.columns)&(row>=0)&(row<self.rows)
        slots = np.full((h,w),-1,np.int32); slots[valid] = self.cells[row[valid],col[valid]]&32767
        fu,fv = u-a,v-b; result = np.zeros((h,w,3),np.uint8); support = np.zeros((h,w),bool)
        for slot in np.unique(slots):
            if slot<0: continue
            frame = self.frame(int(slot))
            if frame is None: continue
            rgb,distance = frame; mask = slots==slot
            tx = np.clip(((fu[mask]-fv[mask]+1)*.5*384).astype(int),0,383)
            ty = np.clip(((fu[mask]+fv[mask])*.5*192).astype(int),0,191)
            result[mask] = rgb[ty,tx]; support[mask] = distance[ty,tx]<=3
        key = (result[:,:,0]>245)&(result[:,:,1]<20)&(result[:,:,2]>245); support &= ~key
        if not support.any(): raise ValueError('No visible ground in context')
        if not support.all():
            _,indices = distance_transform_edt(~support,return_indices=True)
            result[~support] = result[indices[0][~support],indices[1][~support]]
        if ((result[:,:,0]>245)&(result[:,:,1]<20)&(result[:,:,2]>245)).any(): raise ValueError('Key color reached model input')
        return Image.fromarray(result),dict(fitted_input_pixels=int((~support).sum()),key_pixels_removed=int(key.sum()))


def cleanup_duplicate(record,folder,upload,comfy_output):
    """Defer only Windows sharing violations after a verified native copy is durable."""
    file = record['server_file']
    server_path = (comfy_output/file.get('subfolder','')/file['filename']).resolve()
    if not server_path.is_relative_to(comfy_output) or 'h1_map_flux_all_20261201' not in str(server_path):
        raise ValueError('Output escaped batch directory')
    pending = False
    if server_path.exists():
        if sha(server_path)!=record['native_sha256']: raise ValueError('Server/master mismatch')
        try: server_path.unlink()
        except PermissionError as error:
            if getattr(error,'winerror',None)!=32: raise
            pending = True
    try: upload.unlink(missing_ok=True)
    except PermissionError as error:
        if getattr(error,'winerror',None)!=32: raise
        pending = True
    record['cleanup_pending'] = pending
    write_json(folder/'job.json',record)
    return pending


def infer(graph,folder,upload,comfy_output,url):
    """Persist a prompt before polling, retain its native PNG, and delete only verified duplicates."""
    record_path,native_path = folder/'job.json',folder/'native.png'; client = requests.Session()
    if record_path.exists():
        record = json.loads(record_path.read_text())
        if record['workflow']!=graph: raise ValueError('Workflow changed')
        if record.get('status')=='complete':
            if sha(native_path)!=record['native_sha256']: raise ValueError('Native master changed')
            cleanup_duplicate(record,folder,upload,comfy_output)
            return record
    else:
        queue = client.get(url+'/queue',timeout=30).json()
        if queue.get('queue_running') or queue.get('queue_pending'): raise RuntimeError('Comfy queue occupied')
        response = client.post(url+'/prompt',json={'prompt':graph,'client_id':'h1-map-flux-all'},timeout=60); response.raise_for_status()
        record = dict(prompt_id=response.json()['prompt_id'],workflow=graph,status='submitted',submitted=time.time())
        write_json(record_path,record); print('SUBMITTED '+record['prompt_id'],flush=True)
    while True:
        response = client.get(url+'/history/'+record['prompt_id'],timeout=45); response.raise_for_status()
        history = response.json().get(record['prompt_id'])
        if history:
            if not history.get('status',{}).get('completed'):
                write_json(record_path,dict(record,status='failed',server_status=history.get('status')))
                raise RuntimeError('Comfy failed; inspect recorded history before retrying')
            break
        if time.time()-record['submitted']>3600: raise TimeoutError('Resume this same prompt ID')
        time.sleep(2)
    files = history['outputs']['5']['images']
    if len(files)!=1 or files[0].get('type')!='output': raise ValueError('Expected one merged output')
    file = files[0]; response = client.get(url+'/view',params=file,timeout=120); response.raise_for_status()
    native_path.write_bytes(response.content)
    with Image.open(native_path) as im: im.verify()
    server_path = (comfy_output/file.get('subfolder','')/file['filename']).resolve()
    if not server_path.is_relative_to(comfy_output) or 'h1_map_flux_all_20261201' not in str(server_path): raise ValueError('Output escaped batch directory')
    digest = sha(native_path)
    if sha(server_path)!=digest: raise ValueError('Server/master mismatch')
    record.update(status='complete',native_sha256=digest,server_file=file,seconds=round(time.time()-record['submitted'],3))
    write_json(record_path,record); cleanup_duplicate(record,folder,upload,comfy_output)
    return record


def run(repo,out,scratch,comfy_input,comfy_output,url,limit,tile_batch=1):
    """Generate resumably, retain large intermediates on the scratch volume, export native-size centers."""
    plan = prepare(repo,out); scratch.mkdir(parents=True,exist_ok=True); (out/'tiles').mkdir(exist_ok=True)
    material_recipe = dict(version=1,snow_maps=sorted(SNOW_MAPS),snow_prompt=SNOW_PROMPT,other_prompt=plan['prompt'])
    recipe_path = out/'material-prompts.json'
    if recipe_path.exists() and json.loads(recipe_path.read_text())!=material_recipe:
        raise ValueError('Material prompt recipe changed; preserve previous candidates before changing it')
    write_json(recipe_path,material_recipe)
    resources = {r['id']:r for r in plan['source_resources']}; maps = {m['map_id']:m for m in plan['maps']}
    for rel,digest in plan['source_files_sha256'].items():
        if sha(repo/'assets/mission-hd-scene'/rel)!=digest: raise ValueError('Accepted source changed: '+rel)
    ground = None; ground_id = None; complete = []; pending_cleanup = []
    for job in plan['jobs']:
        if limit and job['index']>=limit: break
        folder = scratch/f"patch-{job['index']:04d}"; report_path = folder/'result.json'
        actual_prompt = SNOW_PROMPT if job['map_id'] in SNOW_MAPS else plan['prompt']
        still_pending = []
        for previous_folder,previous_upload in pending_cleanup:
            previous = json.loads((previous_folder/'job.json').read_text())
            if cleanup_duplicate(previous,previous_folder,previous_upload,comfy_output):
                still_pending.append((previous_folder,previous_upload))
        pending_cleanup = still_pending
        if report_path.exists():
            result = json.loads(report_path.read_text())
            previous = json.loads((folder/'job.json').read_text())
            if previous['workflow']['6']['inputs']['text']!=actual_prompt:
                raise ValueError('Cached material prompt differs; archive the rejected candidate before restoring it')
            for key,digest in result['tiles_sha256'].items():
                if sha(out/'tiles'/f'{key}.png')!=digest: raise ValueError('Center changed')
            previous = json.loads((folder/'job.json').read_text())
            if previous.get('cleanup_pending'):
                previous_upload = comfy_input/previous['workflow']['2']['inputs']['image']
                if cleanup_duplicate(previous,folder,previous_upload,comfy_output): pending_cleanup.append((folder,previous_upload))
            complete.append(result); continue
        if ground_id!=job['map_id']:
            if ground: ground.frame.cache_clear()
            ground = Ground(repo,maps[job['map_id']],resources[job['image_id']]); ground_id = job['map_id']
        folder.mkdir(parents=True,exist_ok=True); current,input_info = ground.render(job['box']); current.save(folder/'input.png')
        reference = f"h1_map_flux_all_20261201/patch-{job['index']:04d}.png"; upload = comfy_input/reference
        upload.parent.mkdir(parents=True,exist_ok=True); shutil.copyfile(folder/'input.png',upload)
        w,h = current.width*2,current.height*2
        graph = surface_workflow(reference,(w,h),actual_prompt,f"h1_map_flux_all_20261201/patch-{job['index']:04d}",denoise=1.0)
        if tile_batch>1:
            # Pair independent spatial samples on the batch axis, then restore the
            # original image-list order before the official spatial merge node.
            graph['19'] = dict(class_type='RebatchLatents',inputs=dict(latents=['9',0],batch_size=tile_batch))
            graph['10']['inputs']['latent'] = ['19',0]
            graph['16']['inputs']['latent_image'] = ['19',0]
            graph['20'] = dict(class_type='RebatchImages',inputs=dict(images=['17',0],batch_size=1))
            graph['18']['inputs']['image_list'] = ['20',0]
        write_json(folder/'workflow.api.json',graph)
        print(f"PATCH {job['index']+1}/{len(plan['jobs'])} map={job['map_id']} centers={len(job['frames'])} native={w}x{h}",flush=True)
        record = infer(graph,folder,upload,comfy_output,url)
        if record.get('cleanup_pending'): pending_cleanup.append((folder,upload))
        with Image.open(folder/'native.png') as im:
            if im.size!=(w,h): raise ValueError('Unexpected output dimensions')
            context = im.convert('RGB').resize(current.size,Image.Resampling.LANCZOS)
        context = color_match(current,context); context.save(folder/'matched.png'); hashes = {}; edges = {}
        for key,cell in job['frames'].items():
            x,y = (cell['x']-job['box'][0])*6,(cell['y']-job['box'][1])*6
            center = context.crop((x,y,x+384,y+192)).convert('RGBA')
            with Image.open(ground.base/ground.resource['tiles'][cell['slot']]) as im: alpha = np.array(im.convert('RGBA'))[:,:,3].copy()
            sx,sy = cell['slot']%10*64,cell['slot']//10*32
            repaired,edge = repair_center(center,ground.original.crop((sx,sy,sx+64,sy+32)),current.crop((x,y,x+384,y+192)))
            pixels = np.array(repaired)
            # Edge repair also has an older matte cleanup branch. This RGB-only
            # pass must not reveal zeroed RGB when retaining the accepted matte.
            restore = (alpha>0)&(pixels[:,:,3]==0)
            pixels[restore,:3] = np.asarray(center)[restore,:3]
            edge['rgb_restored_under_accepted_alpha'] = int(restore.sum())
            pixels[:,:,3] = alpha; pixels[alpha==0] = 0
            if np.any(pixels[~diamond_mask()]): raise ValueError('Alpha escaped fixed geometry')
            path = out/'tiles'/f'{key}.png'; temporary = path.with_name(path.stem+'.flux-new.png')
            Image.fromarray(pixels).save(temporary);temporary.replace(path)
            hashes[key] = sha(path); edges[key] = edge
        result = dict(index=job['index'],map_id=job['map_id'],centers=len(hashes),tiles_sha256=hashes,
            input_sha256=sha(folder/'input.png'),input_info=input_info,native_sha256=record['native_sha256'],
            prompt_id=record['prompt_id'],seconds=record['seconds'],accepted_alpha_exact=True,edge_reports=edges)
        write_json(report_path,result); complete.append(result)
        progress = dict(completed_patches=len(complete),total_patches=len(plan['jobs']),completed_frames=sum(r['centers'] for r in complete),
                        total_frames=plan['unique_frames'],complete=len(complete)==len(plan['jobs']),last_map=job['map_id'])
        write_json(out/'progress.json',progress); print('READY '+json.dumps(progress),flush=True)
        if shutil.disk_usage(out).free<260*1024**2: raise OSError('System disk reserve below 260 MiB; stopped safely')
    if len(complete)==len(plan['jobs']):
        final = [dict(r,tiles=[f'tiles/{Path(t).stem}.png' if isinstance(t,str) else t for t in r['tiles']]) for r in plan['source_resources']]
        write_json(out/'profile.json',dict(format='h1-mission-texture-profile',version=1,complete=True,resources=final))
        records = []
        for job in plan['jobs']:
            folder = scratch/f"patch-{job['index']:04d}"
            inference = json.loads((folder/'job.json').read_text())
            export = json.loads((folder/'result.json').read_text())
            records.append(dict(index=job['index'],map_id=job['map_id'],world_box=job['box'],
                prompt_id=inference['prompt_id'],workflow=inference['workflow'],input_sha256=export['input_sha256'],
                native_sha256=inference['native_sha256'],seconds=inference['seconds'],tiles_sha256=export['tiles_sha256']))
        write_json(out/'inference-records.json',dict(complete=True,native_context_root=str(scratch),records=records))
        write_json(out/'completion.json',dict(complete=True,frames=plan['unique_frames'],maps=plan['map_count'],patches=len(complete),
            plan_sha256=sha(out/'plan.json'),alpha_policy=plan['alpha_policy'],inference_records='inference-records.json',material_prompts='material-prompts.json',
            total_inference_seconds=sum(r['seconds'] for r in complete),game_installed=False))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2]); parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--scratch',type=Path); parser.add_argument('--comfy-input',type=Path); parser.add_argument('--comfy-output',type=Path)
    parser.add_argument('--url',default='http://127.0.0.1:8188'); parser.add_argument('--limit',type=int,default=0); parser.add_argument('--prepare-only',action='store_true')
    parser.add_argument('--tile-batch',type=int,choices=(1,2),default=1)
    args = parser.parse_args(); repo,out = args.repo.resolve(),args.out.resolve()
    if args.prepare_only: prepare(repo,out)
    else: run(repo,out,args.scratch.resolve(),args.comfy_input.resolve(),args.comfy_output.resolve(),args.url,args.limit,args.tile_batch)


if __name__=='__main__': main()
