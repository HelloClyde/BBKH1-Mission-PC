"""Keep true snow/soil/ice coverage while combining two recorded high-detail material passes."""
import argparse
import json
from pathlib import Path
import shutil

import cv2
import numpy as np
from PIL import Image

from mission_assets.flux_surface import surface_workflow
from mission_assets.ground_edges import diamond_mask,repair_center
from restore_map_flux_all import SNOW_MAPS,SNOW_PROMPT,infer
from restore_map_lora import sha,write_json
from restore_menu_flux_regions import color_match

POLICY = 'reference-6x-rgb-snow-soil-material-mix-v1'


def snow_weight(reference):
    """Use the accepted 6x RGB material distribution, independently of the opacity channel."""
    lab = cv2.cvtColor(np.asarray(reference,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    lab = cv2.GaussianBlur(lab,(0,0),3)
    return (np.clip((lab[:,:,0]-45)/20,0,1)*np.clip((16-lab[:,:,2])/10,0,1)
            *np.clip((16-np.abs(lab[:,:,1]))/8,0,1))


def restore(repo,out,scratch,comfy_input,comfy_output,url,only_patch=None):
    """Reuse archived neutral inference where possible; record any necessary extra GPU passes."""
    plan = json.loads((out/'plan.json').read_text())
    resources = {r['id']:r for r in plan['source_resources']}
    maps = {m['map_id']:m for m in plan['maps']}; atlases = {}; reports = []
    for job in plan['jobs']:
        if job['map_id'] not in SNOW_MAPS or (only_patch is not None and job['index']!=only_patch): continue
        folder = scratch/f"patch-{job['index']:04d}"; result_path = folder/'result.json'
        result = json.loads(result_path.read_text())
        if result.get('material_mix_policy')==POLICY:
            reports.append(result['material_mix']);continue
        if result.get('highlight_policy'): raise ValueError('Material mixing must precede luminance postprocessing')
        main_record = json.loads((folder/'job.json').read_text())
        if main_record['workflow']['6']['inputs']['text']!=SNOW_PROMPT: raise ValueError('Snow-specific inference is missing')
        with Image.open(folder/'input.png') as im: reference = im.convert('RGB')
        saved_snow = folder/'matched-snow.png'
        if not saved_snow.exists(): shutil.copy2(folder/'matched.png',saved_snow)
        with Image.open(saved_snow) as im: snow_context = im.convert('RGB')
        base = scratch/'rejected-neutral-snow'/folder.name
        reused = (base/'job.json').exists()
        if reused:
            base_record = json.loads((base/'job.json').read_text())
            if base_record.get('status')!='complete' or base_record['workflow']['6']['inputs']['text']!=plan['prompt']:
                raise ValueError('Archived neutral pass has the wrong provenance')
            if sha(base/'input.png')!=sha(folder/'input.png'): raise ValueError('Neutral and snow world contexts differ')
            if sha(base/'native.png')!=base_record['native_sha256']: raise ValueError('Archived neutral native master changed')
        else:
            base = folder/'neutral-material-base';base.mkdir(exist_ok=True)
            shutil.copy2(folder/'input.png',base/'input.png')
            ref = f"h1_map_flux_all_20261201/material-neutral/patch-{job['index']:04d}.png"
            upload = comfy_input/ref;upload.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(base/'input.png',upload)
            graph = surface_workflow(ref,(reference.width*2,reference.height*2),plan['prompt'],
                f"h1_map_flux_all_20261201/material-neutral/patch-{job['index']:04d}",denoise=1.0)
            write_json(base/'workflow.api.json',graph)
            print(f"SNOW MATERIAL BASE {job['index']+1}/{len(plan['jobs'])} map={job['map_id']}",flush=True)
            base_record = infer(graph,base,upload,comfy_output,url)
        with Image.open(base/'native.png') as im:
            if im.size!=(reference.width*2,reference.height*2): raise ValueError('Neutral native geometry differs')
            neutral_context = color_match(reference,im.convert('RGB').resize(reference.size,Image.Resampling.LANCZOS))
        weight = snow_weight(reference)
        mixed_context = Image.fromarray(np.rint(np.asarray(neutral_context,dtype=np.float32)*(1-weight[:,:,None])
                            +np.asarray(snow_context,dtype=np.float32)*weight[:,:,None]).astype(np.uint8))
        journal_path = folder/'material-mix-journal.json'
        journal = json.loads(journal_path.read_text()) if journal_path.exists() else dict(policy=POLICY,frames={})
        if journal['policy']!=POLICY: raise ValueError('Material mix journal changed')
        rid = job['image_id']
        if rid not in atlases:
            atlas_path = repo/'assets/mission'/maps[job['map_id']]['atlas_file']
            if sha(atlas_path)!=maps[job['map_id']]['atlas_sha256']: raise ValueError('Original atlas changed')
            with Image.open(atlas_path) as im: atlases[rid] = im.convert('RGBA')
        for key,cell in job['frames'].items():
            path = out/'tiles'/f'{key}.png';current_sha = sha(path);prior = journal['frames'].get(key)
            if prior and current_sha==prior['after_sha256']:
                result['tiles_sha256'][key] = current_sha;continue
            if current_sha!=result['tiles_sha256'][key]: raise ValueError('Snow center changed before material mixing')
            with Image.open(path) as im: snow = np.array(im.convert('RGBA'))
            x,y = (cell['x']-job['box'][0])*6,(cell['y']-job['box'][1])*6
            neutral_crop = neutral_context.crop((x,y,x+384,y+192)).convert('RGBA')
            sx,sy = cell['slot']%10*64,cell['slot']//10*32
            repaired,_ = repair_center(neutral_crop,atlases[rid].crop((sx,sy,sx+64,sy+32)),reference.crop((x,y,x+384,y+192)))
            neutral = np.array(repaired);alpha = snow[:,:,3].copy()
            cleared = (alpha>0)&(neutral[:,:,3]==0)
            neutral[cleared,:3] = np.asarray(neutral_crop)[cleared,:3]
            local = weight[y:y+192,x:x+384,None]
            snow[:,:,:3] = np.rint(neutral[:,:,:3].astype(np.float32)*(1-local)
                                  +snow[:,:,:3].astype(np.float32)*local).astype(np.uint8)
            snow[snow[:,:,3]==0] = 0
            if not np.array_equal(alpha,snow[:,:,3]) or np.any(snow[~diamond_mask()]): raise ValueError('Material mix changed opacity or geometry')
            temporary = path.with_name(path.stem+'.material-new.png');Image.fromarray(snow).save(temporary)
            entry = dict(before_sha256=current_sha,after_sha256=sha(temporary))
            journal['frames'][key] = entry;write_json(journal_path,journal);temporary.replace(path)
            result['tiles_sha256'][key] = entry['after_sha256']
        temporary_context = folder/'matched-material-new.png';mixed_context.save(temporary_context);temporary_context.replace(folder/'matched.png')
        report = dict(index=job['index'],map_id=job['map_id'],policy=POLICY,alpha_exact=True,
            reference_sha256=sha(folder/'input.png'),snow_native_sha256=main_record['native_sha256'],
            neutral_native_sha256=base_record['native_sha256'],neutral_prompt_id=base_record['prompt_id'],
            neutral_workflow=base_record['workflow'],neutral_seconds=base_record['seconds'],
            reused_neutral=reused,mixed_context_sha256=sha(folder/'matched.png'))
        result.update(material_mix_policy=POLICY,material_mix=report);write_json(result_path,result);reports.append(report)
        print('SNOW MATERIAL READY '+str(job['index']),flush=True)
    report_name = 'snow-material-layout.json' if only_patch is None else f'snow-material-layout-patch-{only_patch}.json'
    write_json(out/report_name,dict(complete=only_patch is None,policy=POLICY,patches=len(reports),records=reports,
        note='Both RGB sources are recorded FLUX outputs; accepted 6x RGB only guides material coverage; opacity is byte-exact'))
    if only_patch is not None: return
    completion_path = out/'completion.json';completion = json.loads(completion_path.read_text())
    completion['material_layout'] = 'snow-material-layout.json'
    completion.setdefault('primary_inference_seconds',completion['total_inference_seconds'])
    completion['total_inference_seconds'] = completion['primary_inference_seconds']+sum(r['neutral_seconds'] for r in reports)
    write_json(completion_path,completion)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2]);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--scratch',type=Path,required=True);p.add_argument('--comfy-input',type=Path,required=True);p.add_argument('--comfy-output',type=Path,required=True)
    p.add_argument('--only-patch',type=int)
    p.add_argument('--url',default='http://127.0.0.1:8188');a = p.parse_args()
    restore(a.repo.resolve(),a.out.resolve(),a.scratch.resolve(),a.comfy_input.resolve(),a.comfy_output.resolve(),a.url,a.only_patch)
