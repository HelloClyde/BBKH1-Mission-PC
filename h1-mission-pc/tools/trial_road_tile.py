"""Create a separate, recorded FLUX.2 Klein Tile road candidate from accepted world PNGs."""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import cv2
import numpy as np
from PIL import Image
from mission_assets.comfy_batch import atomic_json
from restore_tree_family import run_recorded

ROAD_PROMPT = ('Restore this exact orthographic isometric fantasy game ground texture. '
    'Preserve the exact existing road path, camera angle, scale, every individual irregular '
    'rectangular paving stone, every stone border, spacing, shape and perspective. Add fine '
    'natural weathered limestone grain, shallow pits, small chips, and crisp existing mortar '
    'crevices on the paving stones only. Keep the pale warm grey-beige stone palette, worn '
    'historical finish, original light direction and contrast. The road must stay embedded '
    'in the same dusty earth. Do not add stones, remove stones, shift outlines, change paving '
    'pattern, grow plants, add decorations, create raised blocks, change hue, or redraw the '
    'ground layout. Do not sharpen noise. Restore realistic small-scale material texture '
    'with clean readable existing edges.')


def read_world_region(surface, box):
    """Read verified neighboring masters at native density; refuse water, gaps or stale PNGs."""
    surface = Path(surface).resolve()
    meta = json.loads((surface/'manifest.json').read_text(encoding='utf-8'))
    if meta.get('format') != 'h1-seedvr-world-ground' or not meta.get('complete'):
        raise ValueError('Use a completed accepted world surface')
    left, top, right, bottom = box
    width, height = meta['logical_size']; density = meta['density']
    if not (0 <= left < right <= width and 0 <= top < bottom <= height):
        raise ValueError('Region must lie inside the accepted world')
    image = Image.new('RGBA', ((right-left)*density, (bottom-top)*density))
    covered = np.zeros((image.height, image.width), dtype=bool)
    inputs = []
    for chunk in meta['chunks']:
        x, y, cw, ch = (chunk[k] for k in ('x','y','width','height'))
        l, t, r, b = max(x,left), max(y,top), min(x+cw,right), min(y+ch,bottom)
        if l >= r or t >= b:
            continue
        path = (surface/chunk['png']).resolve()
        if not path.is_relative_to(surface):
            raise ValueError('Master path escapes surface')
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        if digest != chunk['sha256']:
            raise ValueError('Master fingerprint changed')
        with Image.open(path) as master:
            if master.mode != 'RGBA' or master.size != (cw*density,ch*density):
                raise ValueError('Master geometry changed')
            image.paste(master.crop(((l-x)*density,(t-y)*density,(r-x)*density,(b-y)*density)),
                        ((l-left)*density,(t-top)*density))
        covered[(t-top)*density:(b-top)*density,(l-left)*density:(r-left)*density] = True
        inputs.append(dict(png=chunk['png'], sha256=digest))
    if not covered.all() or np.asarray(image)[:,:,3].min() != 255:
        raise ValueError('Trial includes an uncovered or excluded water/empty area')
    return image.convert('RGB'), dict(world_box=list(box), density=density, inputs=inputs)


def match_position_colors(source, target, sigma=24):
    """Restore local source Lab colour while retaining the candidate's high-frequency grain."""
    if source.size != target.size:
        raise ValueError('Colour matching requires identical world registration')
    reference = cv2.cvtColor(np.asarray(source,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    restored = cv2.cvtColor(np.asarray(target.convert('RGB'),dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    corrected = restored + cv2.GaussianBlur(reference,(0,0),sigma) - cv2.GaussianBlur(restored,(0,0),sigma)
    corrected[:,:,0] = np.clip(corrected[:,:,0],0,100)
    return Image.fromarray(np.clip(np.rint(cv2.cvtColor(corrected,cv2.COLOR_LAB2RGB)*255),0,255).astype(np.uint8))


def main():
    """Record a review candidate only; never install it or replace accepted map masters."""
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('surface','template','out','comfy-input'):
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--box',type=int,nargs=4,required=True,metavar=('LEFT','TOP','RIGHT','BOTTOM'))
    parser.add_argument('--denoise',type=float,choices=(.5,.75),default=.75)
    parser.add_argument('--url',default='http://127.0.0.1:8188')
    args = parser.parse_args(); out = args.out.resolve()
    if out == args.surface.resolve() or out.is_relative_to(args.surface.resolve()):
        parser.error('Use a separate candidate directory')
    image,geometry = read_world_region(args.surface,args.box); out.mkdir(parents=True,exist_ok=True)
    image.save(out/'input.png')
    payload = (out/'input.png').read_bytes(); digest = hashlib.sha256(payload).hexdigest()
    reference = 'h1_road_tile/'+digest+'.png'
    upload = args.comfy_input/reference; upload.parent.mkdir(parents=True,exist_ok=True)
    if not upload.exists(): upload.write_bytes(payload)
    graph = copy.deepcopy(json.loads(args.template.read_text(encoding='utf-8')))
    if (graph['1']['inputs']['unet_name'] != 'flux-2-klein-9b-fp8.safetensors' or
        graph['8']['inputs']['tile_width'] != 1024 or graph['8']['inputs']['overlap'] != 128 or
        graph['14']['inputs']['steps'] != 4):
        parser.error('Use the accepted 1024/128,4-step Klein Tile template')
    for key in ('30','31'): graph.pop(key,None)
    graph['2']['inputs']['image'] = reference
    graph['7']['inputs'].update(image=['2',0],width=image.width,height=image.height)
    graph['18']['inputs'].update(final_width=image.width,final_height=image.height)
    graph['6']['inputs']['text'] = ROAD_PROMPT
    graph['34'] = dict(class_type='SplitSigmasDenoise',inputs=dict(sigmas=['14',0],denoise=args.denoise))
    graph['16']['inputs'].update(sigmas=['34',1],latent_image=['9',0])
    graph['5']['inputs']['filename_prefix'] = 'h1_road_tile/citygate-src'+('050' if args.denoise==.5 else '075')
    atomic_json(out/'geometry.json',dict(geometry,input_sha256=digest,pixels=list(image.size),
        initialization='Existing SeedVR master latents',review_required=True))
    run_recorded(graph,out,args.url)
    with Image.open(out/'tile-rgb.png') as candidate:
        matched = match_position_colors(image,candidate)
    matched.save(out/'color-matched.png')
    atomic_json(out/'color-match.json',dict(method='Position-matched low-frequency Lab transfer',sigma=24,
        geometry_resampled=False,output_sha256=hashlib.sha256((out/'color-matched.png').read_bytes()).hexdigest(),
        review_required=True))


if __name__ == '__main__': main()
