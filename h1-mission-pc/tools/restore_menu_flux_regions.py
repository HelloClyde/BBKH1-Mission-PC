"""Give vines, the mounted rider and distant architecture independent high-detail FLUX passes."""
import argparse,json
from pathlib import Path

import cv2
import numpy as np
from PIL import Image
from mission_assets.flux_surface import surface_workflow
from restore_map_lora import sha,write_json
from restore_menu_flux_tile import protected_ui
from restore_tree_family import run_recorded

COMMON=('Restore the exact visible fragment of this fantasy title illustration. This is a '
        'spatial crop from a larger image, not a request for a new composition. Keep the existing '
        'perspective, large outlines, placement and original sunset lighting. Replace old smeared '
        'low-resolution surface texture with explicit readable high-resolution material detail. '
        'Keep the reference colors, avoid halos and random speckle. Do not add objects, lettering, '
        'new silhouettes, frames or borders. Do not zoom, recenter or complete objects cut by the crop. ')
REGIONS=[dict(name='vines',box=[0,0,512,1280],denoise=.875,
    priority=('Detail the existing trailing vines, small leaf clusters and tree along the left '
              'edge. Draw individual existing leaves with crisp tips and fine veins, small twigs, '
              'twisting woody vine strands, bark fissures and moss on existing surfaces. Preserve '
              'the original branch paths, leaf coverage and empty sky gaps. Keep the dark cool '
              'foliage with warm sunset rim light. No new large branches or new trees.')),
    dict(name='knight',box=[448,256,1088,960],denoise=.875,
    priority=('Detail this exact single rear-view mounted warrior and horse. Preserve their '
              'outlines, anatomy, pose, head direction, existing hood, cloak, belts, sword and tack. '
              'Resolve fine fabric weave, stitched leather, clear cloak folds, seams, subtle edges '
              'on existing metal, bridle fittings, mane and tail hair strands. Make material detail '
              'readable within the backlit subject without flattening it into a black blob. Do '
              'not invent armor plates, ornaments, weapons, people, legs or a front-facing face. '
              'Keep the existing birds at their exact locations.')),
    dict(name='castle',box=[1088,520,1856,1312],denoise=.875,
    priority=('Detail the existing distant castle and old stone city. Preserve the skyline, '
              'dome, spire, facade, all major arches, roof outlines and building positions. Resolve '
              'individual masonry blocks, carved window arches, columns, mortar joints, stone '
              'relief and roof-tile courses. Retain depth with subtle warm contrast, but replace '
              'old blurry brush smears with legible architectural detail. No new towers, buildings, '
              'windows floating in the sky, enlarged castle or changed architectural layout.'))]


def color_match(reference,target):
    """Match local chroma while allowing the new material lightness/contrast to remain readable."""
    a=cv2.cvtColor(np.asarray(reference,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    b=cv2.cvtColor(np.asarray(target,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    delta=cv2.GaussianBlur(a,(0,0),24)-cv2.GaussianBlur(b,(0,0),24)
    b[:,:,1:]+=delta[:,:,1:];b[:,:,0]+=np.clip(delta[:,:,0],-4,4);b[:,:,0]=np.clip(b[:,:,0],0,100)
    return Image.fromarray(np.rint(np.clip(cv2.cvtColor(b,cv2.COLOR_LAB2RGB),0,1)*255).astype(np.uint8))


def feather(width,height,box,canvas_size):
    """Fade only crop boundaries inside the image; no faded strip along the actual screen edge."""
    x0,y0,x1,y1=box;wx=np.ones(width,np.float32);wy=np.ones(height,np.float32);band=48
    ramp=np.linspace(0,1,band,dtype=np.float32);ramp=ramp*ramp*(3-2*ramp)
    if x0:wx[:band]=ramp
    if x1<canvas_size[0]:wx[-band:]=ramp[::-1]
    if y0:wy[:band]=ramp
    if y1<canvas_size[1]:wy[-band:]=ramp[::-1]
    return wy[:,None]*wx[None,:]


def main():
    """Generate three registered 2x region passes and composite only their new detail into the menu."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True);parser.add_argument('--comfy-input',type=Path,required=True)
    parser.add_argument('--url',default='http://127.0.0.1:8188');args=parser.parse_args()
    repo=args.repo.resolve();out=args.out.resolve();out.mkdir(parents=True,exist_ok=True)
    master=repo/'assets/mission-hd-scene';profile_path=master/'profile.json';profile=json.loads(profile_path.read_text())
    current=master/next(r for r in profile['resources'] if r['id']==1)['tiles'][0]
    # Begin each regional inference from the unmodified SeedVR result, not from successive FLUX generations.
    seedvr=repo/'assets/mission-menu-flux-tile-20261201/before.png'
    original=Image.open(seedvr).convert('RGB');base=Image.open(current).convert('RGB')
    if original.size!=(2560,1440) or base.size!=original.size:raise ValueError('Unexpected menu geometry')
    identity=dict(source=str(seedvr),source_sha256=sha(seedvr),base=str(current),base_sha256=sha(current),
        profile_sha256=sha(profile_path),size=list(base.size),regions=REGIONS,scale=2,tile_size=1024,
        overlap=128,steps=8,seed=42,model='flux-2-klein-9b-fp8.safetensors',
        color_match='local Lab chroma sigma24; lightness correction limited to +/-4',blend_band=48)
    previous=out/'identity.json'
    if previous.exists() and json.loads(previous.read_text())!=identity:raise ValueError('Regional inference inputs changed')
    write_json(previous,identity);base.save(out/'before.png')
    core,ui_weight,rectangles=protected_ui(base.size);core.save(out/'protected-ui.png')
    result=np.asarray(base,dtype=np.float32).copy();reports=[]
    for region in REGIONS:
        name=region['name'];folder=out/name;folder.mkdir(exist_ok=True);box=region['box']
        crop=original.crop(box);crop.save(folder/'input.png');width,height=crop.size
        reference='h1_menu_flux_regions/'+sha(folder/'input.png')+'.png'
        upload=args.comfy_input.resolve()/reference;upload.parent.mkdir(parents=True,exist_ok=True);crop.save(upload)
        graph=surface_workflow(reference,(width*2,height*2),COMMON+region['priority'],
                               'h1_menu_flux_regions/'+name,region['denoise'],initialize=False)
        write_json(folder/'workflow.api.json',graph);job=run_recorded(graph,folder,args.url)
        native=Image.open(folder/'tile-rgb.png').convert('RGB')
        if native.size!=(width*2,height*2):raise ValueError('Regional model output geometry changed')
        restored=native.resize(crop.size,Image.Resampling.LANCZOS)
        matched=color_match(base.crop(box),restored);matched.save(folder/'color-matched.png')
        x0,y0,x1,y1=box;weight=feather(width,height,box,base.size)*(1-ui_weight[y0:y1,x0:x1])
        result[y0:y1,x0:x1]=result[y0:y1,x0:x1]*(1-weight[:,:,None])+np.asarray(matched)*weight[:,:,None]
        report=dict(name=name,box=box,denoise=region['denoise'],model_size=list(native.size),
                    prompt_id=job['prompt_id'],native_sha256=job['output_sha256'],
                    crop_sha256=sha(folder/'input.png'),palette_corrected_sha256=sha(folder/'color-matched.png'))
        reports.append(report);write_json(folder/'result.json',report)
        write_json(out/'progress.json',dict(stage=name,completed=len(reports),total=3));print('Regional detail ready '+name,flush=True)
    pixels=np.rint(np.clip(result,0,255)).astype(np.uint8);protected=np.asarray(core)==255
    if not np.array_equal(pixels[protected],np.asarray(base)[protected]):raise ValueError('Menu UI pixels changed')
    final=Image.fromarray(pixels).convert('RGBA');temporary=out/'background.new.png';final.save(temporary);temporary.replace(out/'background.png')
    write_json(out/'result.json',dict(complete=True,identity=identity,regions=reports,final_sha256=sha(out/'background.png'),
        ui_core_pixels=int(protected.sum()),ui_pixels_bit_exact=True,size=list(final.size),game_installed=False))
    print('Three high-strength regions merged; baked UI remains byte-exact.',flush=True)


if __name__=='__main__':main()
