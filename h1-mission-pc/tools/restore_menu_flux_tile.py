"""Refine the accepted title background with recorded FLUX Tile while preserving baked UI pixels."""
import argparse
import hashlib
import json
from pathlib import Path
import time

import cv2
import numpy as np
from PIL import Image,ImageDraw,ImageFilter
import requests

from mission_assets.flux_surface import surface_workflow
from restore_map_lora import sha,write_json
from restore_tree_family import run_recorded
from trial_road_tile import match_position_colors

PROMPT=('Refine this exact local crop of an existing fantasy game title illustration at its '
        'current composition. Recover fine existing rock strata, weathered cliff grain, small '
        'chips, masonry joints, roof tiles, distant city architecture, tree leaves and soft '
        'layered cloud wisps. Preserve the exact horse and rider silhouette, anatomy, pose, '
        'clothing, mane, saddle and location; refine only their existing surfaces. Keep the '
        'warm pink-orange sunset palette, original lighting, dark foreground, atmospheric '
        'perspective and soft distant haze. Keep the same horizon and building outlines. '
        'This is a partial tile: do not create a whole new composition or recenter the subject. '
        'Do not add buildings, people, birds, objects, weapons, symbols, letters, noise, halos '
        'or excessive sharpening. Keep all existing interface graphics and lettering unchanged.')


def protected_ui(size):
    """Protect the original baked title, four buttons and bottom lettering with a soft outside boundary."""
    width,height=size;mask=Image.new('L',size);draw=ImageDraw.Draw(mask)
    rectangles=[(1740,0,2559,420),(1840,408,2535,1350),(280,1295,830,1425)]
    for box in rectangles:draw.rectangle(box,fill=255)
    soft=mask.filter(ImageFilter.GaussianBlur(18))
    # The protected core remains byte-exact; only the surrounding background is feathered.
    weight=np.maximum(np.asarray(mask),np.asarray(soft)).astype(np.float32)/255
    return mask,weight,rectangles


def main():
    """Generate two bounded candidates with the approved spatial model; installation is separate."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True);parser.add_argument('--comfy-input',type=Path,required=True)
    parser.add_argument('--strengths',type=float,nargs='+',default=[.5,.75])
    parser.add_argument('--url',default='http://127.0.0.1:8188');args=parser.parse_args()
    repo=args.repo.resolve();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    profile_path=repo/'assets/mission-hd-scene/profile.json';profile=json.loads(profile_path.read_text())
    resource=next(r for r in profile['resources'] if r['id']==1)
    source=repo/'assets/mission-hd-scene'/resource['tiles'][0]
    image=Image.open(source).convert('RGB')
    if image.size!=(2560,1440):raise ValueError('Menu UI protection needs the accepted 2560x1440 geometry')
    identity=dict(source=str(source),source_sha256=sha(source),profile_sha256=sha(profile_path),
        prompt=PROMPT,size=list(image.size),model='flux-2-klein-9b-fp8.safetensors',
        tile_size=1024,overlap=128,steps=8,seed=42,source_latent=True,cnn_initializer=False)
    if (out/'identity.json').exists() and json.loads((out/'identity.json').read_text())!=identity:
        raise ValueError('Accepted background or settings changed; use a new candidate directory')
    write_json(out/'identity.json',identity);image.save(out/'before.png')
    start=time.monotonic();session=requests.Session()
    while True:
        try:
            reply=session.get(args.url+'/system_stats',timeout=8)
            if reply.status_code==200:break
        except requests.RequestException:pass
        if time.monotonic()-start>300:raise TimeoutError('ComfyUI did not finish startup')
        time.sleep(5)
    for node,field,name in [('UNETLoader','unet_name',identity['model']),
                            ('CLIPLoader','clip_name','qwen_3_8b_fp8mixed.safetensors'),
                            ('VAELoader','vae_name','flux2-vae.safetensors')]:
        info=session.get(args.url+'/object_info/'+node,timeout=30).json()
        if name not in info[node]['input']['required'][field][0]:raise ValueError('Required local model unavailable: '+name)
    reference='h1_menu_flux/'+identity['source_sha256']+'.png'
    upload=args.comfy_input.resolve()/reference;upload.parent.mkdir(parents=True,exist_ok=True)
    image.save(upload)
    core,weight,rectangles=protected_ui(image.size);core.save(out/'protected-ui.png')
    source_pixels=np.asarray(image)
    reports={}
    for path in out.glob('strength-*/result.json'):
        previous=json.loads(path.read_text());reports[previous['denoise']]=previous
    for strength in args.strengths:
        label='strength-'+str(strength).replace('.','');folder=out/label;folder.mkdir(exist_ok=True)
        graph=surface_workflow(reference,image.size,PROMPT,'h1_menu_flux/'+label,denoise=strength,initialize=False)
        write_json(folder/'workflow.api.json',graph)
        job=run_recorded(graph,folder,args.url)
        raw=Image.open(folder/'tile-rgb.png').convert('RGB')
        if raw.size!=image.size:raise ValueError('Tile merge geometry changed')
        matched=match_position_colors(image,raw,sigma=32);matched.save(folder/'color-matched.png')
        new=np.rint(np.asarray(matched,dtype=np.float32)*(1-weight[:,:,None])+source_pixels*weight[:,:,None]).astype(np.uint8)
        final=Image.fromarray(new).convert('RGBA');final.save(folder/'background.png')
        protected=np.asarray(core)==255
        if not np.array_equal(new[protected],source_pixels[protected]):raise ValueError('Baked UI pixels changed')
        report=dict(denoise=strength,prompt_id=job['prompt_id'],rgb_sha256=job['output_sha256'],
                    final_sha256=sha(folder/'background.png'),ui_core_pixels=int(protected.sum()),
                    ui_pixels_bit_exact=True,protected_rectangles=rectangles,color_match='local Lab low-frequency sigma32',
                    graph_sha256=sha(folder/'workflow.api.json'),size=list(final.size))
        write_json(folder/'result.json',report);reports[strength]=report
        write_json(out/'candidates.json',dict(complete=all(s in reports for s in args.strengths),identity=identity,candidates=list(reports.values()),game_installed=False))
        print('Menu candidate complete '+str(strength),flush=True)


if __name__=='__main__':main()
