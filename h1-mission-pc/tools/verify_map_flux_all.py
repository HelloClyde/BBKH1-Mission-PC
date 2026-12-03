"""Audit all FLUX exports and retain accepted geometry without repeating GPU inference."""
import argparse
import json
from pathlib import Path

import numpy as np
from PIL import Image

from mission_assets.ground_edges import diamond_mask
from restore_map_lora import sha,write_json


def audit(repo,out,scratch,repair=False):
    """Check each unique PNG once against its accepted 6x matte and recorded native context."""
    plan = json.loads((out/'plan.json').read_text())
    if repair:
        from mission_assets.ground_flux_palette import correct_completed
        correct_completed(repo,out,scratch)
    source = {Path(t).stem:repo/'assets/mission-hd-scene'/t for r in plan['source_resources'] for t in r['tiles'] if isinstance(t,str)}
    checked = {}; restored = {}; geometry = diamond_mask(); cached = {}
    implementation = sha(Path(__file__))
    if (out/'validation.json').exists():
        previous = json.loads((out/'validation.json').read_text())
        if previous.get('implementation_sha256')==implementation and previous.get('plan_sha256')==sha(out/'plan.json'):
            cached = previous['frames']
    for job in plan['jobs']:
        folder = scratch/f"patch-{job['index']:04d}"; record_path = folder/'result.json'
        if not record_path.exists(): continue
        result = json.loads(record_path.read_text()); context = None
        for key,cell in job['frames'].items():
            path = out/'tiles'/f'{key}.png'
            if sha(path)!=result['tiles_sha256'][key]: raise ValueError('Export hash mismatch')
            edge = result['edge_reports'][key]
            if cached.get(key,{}).get('sha256')==result['tiles_sha256'][key] and (not repair or not edge.get('key_transition') or edge.get('accepted_alpha_rgb_audited')):
                checked[key] = cached[key]
                continue
            with Image.open(path) as im:
                if im.mode!='RGBA' or im.size!=(384,192): raise ValueError('Wrong output geometry')
                pixels = np.array(im)
            with Image.open(source[key]) as im: accepted = np.array(im.convert('RGBA'))
            if not np.array_equal(pixels[:,:,3],accepted[:,:,3]): raise ValueError('Accepted alpha changed')
            if np.any(pixels[~geometry]) or np.any(pixels[pixels[:,:,3]==0]): raise ValueError('Nonzero hidden/outside pixels')
            # Older edge repair may zero RGB as part of its matte-cleanup branch.
            # Recover those visible RGB samples directly from this new native context,
            # never from old RGB or resized low-resolution alpha.
            if repair and edge.get('key_transition') and not edge.get('accepted_alpha_rgb_audited'):
                if context is None:
                    with Image.open(folder/'matched.png') as im: context = np.array(im.convert('RGB'))
                x,y = (cell['x']-job['box'][0])*6,(cell['y']-job['box'][1])*6
                native_rgb = context[y:y+192,x:x+384]
                missing = (pixels[:,:,3]>0)&np.all(pixels[:,:,:3]==0,axis=2)&np.any(native_rgb>0,axis=2)
                pixels[missing,:3] = native_rgb[missing]
                if missing.any():
                    Image.fromarray(pixels).save(path); result['tiles_sha256'][key] = sha(path); restored[key] = int(missing.sum())
                edge['accepted_alpha_rgb_audited'] = True
            key_pixels = (pixels[:,:,3]>0)&(pixels[:,:,0]>245)&(pixels[:,:,1]<20)&(pixels[:,:,2]>245)
            if key_pixels.any(): raise ValueError('Reserved magenta survived in visible RGB')
            visible = pixels[:,:,3]>128
            difference = np.abs(pixels[:,:,:3].astype(np.int16)-accepted[:,:,:3]).mean(axis=2)
            checked[key] = dict(sha256=sha(path),alpha_exact=True,size=[384,192],visible_rgb_mae=round(float(difference[visible].mean()),3) if visible.any() else 0)
        if repair: write_json(record_path,result)
    complete = len(checked)==plan['unique_frames']
    report = dict(complete=complete,checked_frames=len(checked),expected_frames=plan['unique_frames'],
        maps=plan['map_count'],accepted_alpha_exact=True,reserved_key_pixels=0,nonzero_outside_geometry=0,
        zeroed_rgb_restored_from_native=restored,frames=checked,plan_sha256=sha(out/'plan.json'),implementation_sha256=implementation)
    write_json(out/'validation.json',report)
    print(json.dumps({k:v for k,v in report.items() if k!='frames'}),flush=True)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2]);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--scratch',type=Path,required=True);p.add_argument('--repair',action='store_true')
    a = p.parse_args();audit(a.repo.resolve(),a.out.resolve(),a.scratch.resolve(),a.repair)
