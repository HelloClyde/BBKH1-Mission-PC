"""Evaluate native SAM3.1 temporal segmentation on recorded sprite RGB sequences."""
import argparse
import asyncio
import hashlib
import io
import json
from pathlib import Path
import time

import numpy as np
from PIL import Image
import requests

from mission_assets.comfy_batch import atomic_json
from try_actor_interpolation import execute_graph, digest


def upload(server, name, payload):
    """Upload only this trial's immutable input,scoped to its own ComfyUI subdirectory."""
    response=requests.post(server+'/upload/image',files={'image':(name,payload,'image/png')},
        data={'subfolder':'mission_sam31_video','type':'input','overwrite':'true'},timeout=90)
    response.raise_for_status();result=response.json()
    return '/'.join(v for v in [result.get('subfolder',''),result['name']] if v)


def run_case(server, case_file, output, checkpoint):
    """Track one object through RGB frames using a first mask or a short text prompt."""
    case=json.loads(case_file.read_text());output.mkdir(parents=True,exist_ok=True)
    paths=[Path(v) for v in case['rgb_files']];images=[Image.open(v).convert('RGB') for v in paths]
    text_prompt=case.get('text_prompt')
    seed=Path(case['seed_mask']) if case.get('seed_mask') else None
    if bool(text_prompt)==bool(seed):raise ValueError('Choose exactly one of seed_mask or text_prompt')
    fingerprint=dict(rgb=[digest(v) for v in paths],seed=digest(seed) if seed else None,checkpoint=checkpoint)
    if text_prompt:fingerprint['text_prompt']=text_prompt
    for option in ('max_objects','object_indices'):
        if option in case:fingerprint[option]=case[option]
    if (output/'result.json').exists():
        result=json.loads((output/'result.json').read_text())
        if result['input_fingerprint']!=fingerprint:raise ValueError('Input changed;use a fresh SAM candidate directory')
        if not all(digest(output/v['mask'])==v['mask_sha256'] and digest(output/v['rgba'])==v['rgba_sha256'] for v in result['frames']):
            raise ValueError('Existing SAM candidate changed')
        print('REUSE '+case['name'],flush=True);return result
    if len({im.size for im in images})!=1 or (seed and Image.open(seed).size!=images[0].size):
        raise ValueError('RGB sequence and first mask must have the same full-resolution canvas')
    buffer=io.BytesIO();images[0].save(buffer,format='PNG',save_all=True,append_images=images[1:],duration=40,loop=0,compress_level=2)
    with Image.open(io.BytesIO(buffer.getvalue())) as encoded:
        if encoded.n_frames!=len(images):raise ValueError('APNG coalesced a frame;do not lose temporal identity')
    batch=upload(server,case['name']+'-rgb.png',buffer.getvalue())
    graph={
        '1':{'class_type':'CheckpointLoaderSimple','inputs':{'ckpt_name':checkpoint}},
        '2':{'class_type':'LoadImage','inputs':{'image':batch},'_meta':{'title':'RGB batch '+hashlib.sha256(buffer.getvalue()).hexdigest()}},
        '5':{'class_type':'SAM3_VideoTrack','inputs':{'images':['2',0],'model':['1',0],
            'detection_threshold':0.5,'max_objects':case.get('max_objects',1),'detect_interval':1}},
        '6':{'class_type':'SAM3_TrackToMask','inputs':{'track_data':['5',0],'object_indices':case.get('object_indices','0')}},
        '7':{'class_type':'MaskToImage','inputs':{'mask':['6',0]}},
        '8':{'class_type':'SaveImage','inputs':{'images':['7',0],'filename_prefix':'mission_sam31_video/'+case['name']+'-mask'}},
        '9':{'class_type':'InvertMask','inputs':{'mask':['6',0]}},
        '10':{'class_type':'JoinImageWithAlpha','inputs':{'image':['2',0],'alpha':['9',0]}},
        '11':{'class_type':'SaveImage','inputs':{'images':['10',0],'filename_prefix':'mission_sam31_video/'+case['name']+'-rgba'}},
    }
    if seed:
        seed_name=upload(server,case['name']+'-seed.png',seed.read_bytes())
        graph['3']={'class_type':'LoadImage','inputs':{'image':seed_name},'_meta':{'title':'First-frame seed '+fingerprint['seed']}}
        graph['4']={'class_type':'ImageToMask','inputs':{'image':['3',0],'channel':'red'}}
        graph['5']['inputs']['initial_mask']=['4',0]
    else:
        graph['3']={'class_type':'CLIPTextEncode','inputs':{'clip':['1',1],'text':text_prompt}}
        graph['5']['inputs']['conditioning']=['3',0]
    atomic_json(output/'workflow.api.json',graph)
    start=time.monotonic();pid,history=asyncio.run(execute_graph(server,graph,output/'job.json'))
    masks=history['outputs']['8']['images'];cutouts=history['outputs']['11']['images']
    if len(masks)!=len(images) or len(cutouts)!=len(images):raise ValueError('SAM output count differs from RGB frames')
    frames=[];(output/'masks').mkdir(exist_ok=True);(output/'rgba').mkdir(exist_ok=True)
    for index,(mask,rgba) in enumerate(zip(masks,cutouts)):
        frame={}
        for field,info,folder in [('mask',mask,'masks'),('rgba',rgba,'rgba')]:
            response=requests.get(server+'/view',params=info,timeout=60);response.raise_for_status()
            path=output/folder/f'{index:04d}.png';path.write_bytes(response.content)
            frame[field]=path.relative_to(output).as_posix();frame[field+'_sha256']=digest(path)
        with Image.open(output/frame['mask']) as image:
            alpha=np.asarray(image.convert('L')).astype(np.float32)/255
            if image.size!=images[0].size:raise ValueError('SAM changed frame dimensions')
            frame['alpha_area']=float(alpha.sum());frame['empty']=not bool((alpha>.5).any())
        with Image.open(output/frame['rgba']) as image:
            if image.mode!='RGBA':raise ValueError('SAM cutout lost alpha')
            actual=np.asarray(image);reference=np.asarray(images[index]).astype(int)
            if np.abs(actual[...,:3].astype(int)-reference).max()>1:
                raise ValueError('Masking changed RGB beyond decode rounding')
            if np.abs(actual[...,3].astype(int)-np.rint(alpha*255).astype(int)).max()>1:
                raise ValueError('Comfy mask polarity incorrect')
        frames.append(frame)
    result=dict(case=case['name'],source_kind=case['source_kind'],prompt_id=pid,checkpoint=checkpoint,
        frames=frames,frame_count=len(frames),size=list(images[0].size),seconds=time.monotonic()-start,
        input_fingerprint=fingerprint,seed_method=('Text-prompt detection with native memory tracking' if text_prompt else
        'One first-frame full-resolution mask;native video memory propagation thereafter'),
        segmentation='SAM3.1 multiplex via native SAM3_VideoTrack',alpha_is_matte_ground_truth=False,
        rgb_unchanged=True,status='review-candidate-not-installed')
    atomic_json(output/'result.json',result)
    print(f'PASS {case["name"]}: {len(frames)} tracked masks,empty={sum(v["empty"] for v in frames)},{result["seconds"]:.2f}s',flush=True)
    return result


def main():
    """Run selected prepared cases,retaining prompt handles and leaving accepted art unchanged."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--case',type=Path,nargs='+',required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--server',default='http://127.0.0.1:8188')
    parser.add_argument('--checkpoint',default='sam3.1_multiplex_fp16.safetensors')
    args=parser.parse_args();args.server=args.server.rstrip('/');args.out.mkdir(parents=True,exist_ok=True)
    results=[]
    for case in args.case:
        result=run_case(args.server,case,args.out/case.stem,args.checkpoint);results.append(result)
        atomic_json(args.out/'trials.json',dict(cases=results))


if __name__=='__main__':main()
