"""Restore reference snow/ice brightness without replacing generated texture or alpha."""
import json
from pathlib import Path

import cv2
import numpy as np
from PIL import Image

from .atomic_json import atomic_json

POLICY = 'reference-bright-cool-ground-luminance-v1'


def highlight_delta(reference,target):
    """Recover only originally bright, neutral/cool material that a repaint made too dark."""
    a = cv2.cvtColor(np.asarray(reference,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    b = cv2.cvtColor(np.asarray(target,dtype=np.float32)/255,cv2.COLOR_RGB2LAB)
    source = cv2.GaussianBlur(a,(0,0),24)
    model = cv2.GaussianBlur(b,(0,0),24)
    weight = np.clip((source[:,:,0]-70)/12,0,1)
    weight *= np.clip((12-source[:,:,2])/8,0,1)*np.clip((12-np.abs(source[:,:,1]))/6,0,1)
    return (source[:,:,0]-model[:,:,0])*weight,weight


def correct_completed(repo,out,scratch):
    """Apply a recorded CPU-only correction once, atomically replacing validated frame candidates."""
    from restore_map_lora import sha,write_json
    plan = json.loads((out/'plan.json').read_text())
    records = []
    for job in plan['jobs']:
        folder = scratch/f"patch-{job['index']:04d}"; result_path = folder/'result.json'
        if not result_path.exists(): continue
        result = json.loads(result_path.read_text())
        if result.get('highlight_policy')==POLICY:
            records.append(result.get('highlight_correction',{}));continue
        with Image.open(folder/'input.png') as im: reference = im.convert('RGB')
        # A cheap precheck skips warm ground and dark materials before Lab work.
        pixels = np.asarray(reference)
        bright = (pixels.min(axis=2)>170)&((pixels.max(axis=2).astype(np.int16)-pixels.min(axis=2))<50)
        changed = {}; max_delta = 0.
        if bright.mean()>.005:
            with Image.open(folder/'matched.png') as im: target = im.convert('RGB')
            delta,weight = highlight_delta(reference,target)
            max_delta = float(np.abs(delta).max())
            journal_path = folder/'highlight-journal.json'
            journal = json.loads(journal_path.read_text()) if journal_path.exists() else dict(policy=POLICY,frames={})
            if journal['policy']!=POLICY: raise ValueError('Palette journal policy changed')
            for key,cell in job['frames'].items():
                x,y = (cell['x']-job['box'][0])*6,(cell['y']-job['box'][1])*6
                local = delta[y:y+192,x:x+384]
                if np.max(np.abs(local))<.05: continue
                path = out/'tiles'/f'{key}.png'
                current_sha = sha(path)
                prior = journal['frames'].get(key)
                if prior and current_sha==prior['after_sha256']:
                    result['tiles_sha256'][key] = current_sha;changed[key] = prior;continue
                if current_sha!=result['tiles_sha256'][key]: raise ValueError('Center changed before palette correction')
                with Image.open(path) as im: rgba = np.array(im.convert('RGBA'))
                edge = result['edge_reports'][key]
                if edge.get('key_transition'):
                    # Recover old matte-cleanup zeroes before brightening them;
                    # otherwise an accidental black hole could become flat gray.
                    native_rgb = np.asarray(target)[y:y+192,x:x+384]
                    missing = (rgba[:,:,3]>0)&np.all(rgba[:,:,:3]==0,axis=2)&np.any(native_rgb>0,axis=2)
                    rgba[missing,:3] = native_rgb[missing]
                    edge['accepted_alpha_rgb_audited'] = True
                lab = cv2.cvtColor(rgba[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
                lab[:,:,0] = np.clip(lab[:,:,0]+local,0,100)
                rgba[:,:,:3] = np.rint(np.clip(cv2.cvtColor(lab,cv2.COLOR_LAB2RGB),0,1)*255).astype(np.uint8)
                rgba[rgba[:,:,3]==0] = 0
                previous = result['tiles_sha256'][key]
                temporary = path.with_name(path.stem+'.palette-new.png')
                Image.fromarray(rgba).save(temporary)
                entry = dict(before_sha256=previous,after_sha256=sha(temporary))
                journal['frames'][key] = entry;write_json(journal_path,journal)
                temporary.replace(path)
                result['tiles_sha256'][key] = entry['after_sha256'];changed[key] = entry
        report = dict(patch=job['index'],map_id=job['map_id'],changed=changed,max_luminance_delta=max_delta,alpha_unchanged=True)
        result.update(highlight_policy=POLICY,highlight_correction=report)
        write_json(result_path,result);records.append(report)
    atomic_json(out/'highlight-correction.json',dict(policy=POLICY,checked_patches=len(records),
        changed_frames=sum(len(r.get('changed',{})) for r in records),records=records,
        scope='Restore reference bright cool materials only; retain generated RGB detail and every alpha byte'))
