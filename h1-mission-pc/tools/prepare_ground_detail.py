"""Extract only source-derived fine grass texture from a recorded SeedVR map context."""
import argparse
import hashlib
import json
from pathlib import Path
import cv2
import numpy as np
from PIL import Image
from mission_assets.comfy_batch import atomic_json
from mission_assets.ground_detail import pack_ground_detail


def extract_detail(rgb,source_size,world_origin):
    """Exclude source grid imprints while retaining model-restored grass frequencies elsewhere."""
    rgb=np.asarray(rgb,dtype=np.float32)
    luminance=rgb@np.array([.2126,.7152,.0722],np.float32)
    detail=np.clip(luminance-cv2.GaussianBlur(luminance,(0,0),3),-24,24)
    yy,xx=np.mgrid[:rgb.shape[0],:rgb.shape[1]]
    wx=world_origin[0]+(xx+.5)*source_size[0]/rgb.shape[1]
    wy=world_origin[1]+(yy+.5)*source_size[1]/rgb.shape[0]
    u=wx/64+wy/32-.5;v=-wx/64+wy/32+.5
    gradient=np.hypot(source_size[0]/rgb.shape[1]/64,source_size[1]/rgb.shape[0]/32)
    seam=(np.minimum(np.abs(u-np.rint(u)),np.abs(v-np.rint(v)))/gradient<9).astype(np.uint8)*255
    repaired=cv2.inpaint(detail.astype(np.float32),seam,6,cv2.INPAINT_NS)
    blend=cv2.GaussianBlur(seam.astype(np.float32)/255,(0,0),2)
    blend=np.maximum(blend,seam/255)
    return np.clip(detail*(1-blend)+repaired*blend,-24,24)


def main():
    """Preserve source provenance; high-pass detail cannot move roads or introduce large plants."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--job',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--pack',type=Path)
    parser.add_argument('--world-origin',type=float,nargs=2,required=True,help='Original map context x/y, needed to exclude baked tile seams')
    args=parser.parse_args();job=json.loads((args.job/'job.json').read_text(encoding='utf-8'))
    payload=(args.job/'rgb.png').read_bytes()
    if hashlib.sha256(payload).hexdigest()!=job['output_sha256'][0]:raise ValueError('SeedVR RGB changed')
    rgb=np.asarray(Image.open(args.job/'rgb.png').convert('RGB'),dtype=np.float32)
    source=Image.open(args.job/'input.png')
    # The model input already contained bad tile seams: exclude that signal rather than repeat it as grass grain.
    detail=extract_detail(rgb,source.size,args.world_origin)
    encoded=np.rint(detail*256+32768).clip(0,65535).astype(np.uint16)
    args.out.mkdir(parents=True,exist_ok=True);Image.fromarray(encoded).save(args.out/'grass-detail.png')
    metadata=dict(format='h1-seedvr-ground-detail',version=1,width=rgb.shape[1],height=rgb.shape[0],
        logical_size=list(source.size),detail_png='grass-detail.png',encoding='signed luminance*256 +32768',
        sigma=3,clip=24,source_prompt_id=job['prompt_id'],source_rgb_sha256=job['output_sha256'][0],
        source_world_origin=args.world_origin,source_grid_signal_excluded=True,seam_exclusion_pixels=9,
        method='Recorded SeedVR grass context high-frequency luminance; mirrored world-space sampling',
        macro_geometry='Existing ground textures; no SeedVR stone geometry used')
    atomic_json(args.out/'material.json',metadata)
    if args.pack:print(pack_ground_detail(args.out,args.pack))


if __name__=='__main__':main()
