"""Preserve a selected inference refresh and overlay it on the corrected terrain profile."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
import shutil

import numpy as np
from PIL import Image

from build_map_comparison import update_latest
from mission_assets.ground_edges import diamond_mask
from mission_assets.ground_input import INPUT_POLICY, model_condition
from repair_map_lora_edges import fingerprint, write_json


def publish(repo, pilot, destination):
    """Install only explicitly completed pilot frames; retain both old and new native images."""
    assets=repo/'assets';base=assets/'mission-map-lora-v17b';fixed=assets/'mission-map-lora-v17b-edgefix'
    assert destination.is_relative_to(assets) and destination not in (base,fixed)
    done=json.loads((pilot/'pilot-completion.json').read_text(encoding='utf-8'))
    assert done['complete'] and not done['full_profile_exported'] and done['input_policy']==INPUT_POLICY
    keys=done['keys'];assert keys and all(len(k)==64 and set(k)<=set('0123456789abcdef') for k in keys)
    profile_sha=fingerprint(base/'profile.json')
    generation_plan=json.loads((pilot/'plan.json').read_text(encoding='utf-8'))
    selected=[j for j in generation_plan['jobs'] if j['key'] in keys]
    geometry=diamond_mask();maps=set();proof=[];alpha_flags=[]
    for key in keys:
        record=json.loads((pilot/'records'/(key+'.json')).read_text(encoding='utf-8'))
        for sub,field in [('native-centers','native_sha256'),('tiles','tile_sha256'),('inputs','input_sha256')]:
            assert fingerprint(pilot/sub/(key+'.png'))==record[field]
        actual=Image.open(pilot/'cache'/key/'actual-vae-input.png').convert('RGBA')
        regenerated=model_condition(Image.open(pilot/'inputs'/(key+'.png')).convert('RGBA'))
        assert np.array_equal(np.array(actual),np.array(regenerated)), 'Saved VAE input differs from fitted conditioning'
        condition=np.array(actual)
        assert not np.any((condition[...,0]>220)&(condition[...,2]>220)&(condition[...,1]<45))
        native=np.array(Image.open(pilot/'native-centers'/(key+'.png')))
        tile=np.array(Image.open(pilot/'tiles'/(key+'.png')))
        assert not tile[~geometry].any() and np.all(tile[...,3]<=native[...,3])
        assert record['edge_report']['remaining_key_spill']==0
        for sub in ('inputs','native-centers','tiles','records'):
            extension='.json' if sub=='records' else '.png';source=pilot/sub/(key+extension);target=destination/sub/(key+extension)
            target.parent.mkdir(parents=True,exist_ok=True)
            if target.exists():assert fingerprint(target)==fingerprint(source), 'Use a new refresh directory for different native results'
            else:shutil.copyfile(source,target)
        for filename in ('actual-vae-input.png','actual-vae-rgb.png','actual-input-alpha.png'):
            target=destination/'conditions'/key/filename;target.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(pilot/'cache'/key/filename,target)
        corrected=fixed/'tiles'/(key+'.png');temporary=corrected.with_suffix('.new.png')
        shutil.copyfile(pilot/'tiles'/(key+'.png'),temporary);temporary.replace(corrected)
        receipt_path=fixed/'records'/(key+'.json');receipt=json.loads(receipt_path.read_text(encoding='utf-8'))
        receipt.update(record['edge_report'])
        receipt.update(previous_native_sha256=receipt['native_sha256'],native_sha256=record['native_sha256'],
                       native_source_path=os.path.relpath(destination/'native-centers'/(key+'.png'),fixed).replace('\\','/'),
                       input_sha256=record['input_sha256'],input_policy=INPUT_POLICY,
                       inference_refreshed=True,corrected_sha256=record['tile_sha256'],
                       original_alpha_resized_and_applied=False)
        write_json(receipt_path,receipt)
        refs=next(j for j in selected if j['key']==key)['references'];maps.update(r['map_id'] for r in refs)
        if record['qa_visual_review_flag']:alpha_flags.append(dict(key=key,source_edge_opaque_loss=record['qa_opaque_lost'],reason='Fresh model matte differs along source edge; no old alpha was copied'))
        proof.append(dict(key=key,actual_vae_input_sha256=fingerprint(pilot/'cache'/key/'actual-vae-input.png'),
                          fitted_hidden_rgb_pixels=int(((condition[...,3]==0)&(condition[...,:3].sum(axis=2)>0)).sum()),
                          native_sha256=record['native_sha256'],export_sha256=record['tile_sha256']))
    plan_subset={k:v for k,v in generation_plan.items() if k!='jobs'}
    plan_subset.update(jobs=selected,selected_subset_only=True,full_profile_exported=False)
    write_json(destination/'inference-plan.json',plan_subset)
    write_json(destination/'completion.json',dict(complete=True,selected_frames=len(keys),input_policy=INPUT_POLICY,
               full_profile_exported=False,keys=keys,proof=proof,alpha_review_flags=alpha_flags,
               old_native_masters_modified=False))
    profile_path=fixed/'profile.json';profile=json.loads(profile_path.read_text(encoding='utf-8'))
    refresh=dict(keys=keys,source='../'+destination.name,input_policy=INPUT_POLICY)
    profile['provenance']['input_refresh']=refresh;write_json(profile_path,profile)
    complete_path=fixed/'completion.json';completion=json.loads(complete_path.read_text(encoding='utf-8'))
    records=[json.loads(p.read_text(encoding='utf-8')) for p in (fixed/'records').glob('*.json')]
    completion['stats']['key_spill_pixels']=sum(r['key_spill_pixels'] for r in records)
    completion.update(input_refresh=refresh,new_conditioned_inference_frames=len(keys),alpha_review_flags=alpha_flags)
    completion['pixel_checks']=[s.replace('fresh key matte only loses coverage','key correction only loses coverage relative to each current native master') for s in completion['pixel_checks']]
    completion['validation_reuse']='Ordinary-ground 2020-frame checks retained; selected key frames were regenerated and checked against their new native outputs.'
    write_json(complete_path,completion)
    assert fingerprint(base/'profile.json')==profile_sha
    update_latest(repo,repo/'docs/map-comparison',fixed,maps)
    return dict(keys=keys,maps=sorted(maps),input_policy=INPUT_POLICY,proof=proof,alpha_review_flags=alpha_flags)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--pilot',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    result=publish(args.repo.resolve(),args.pilot.resolve(),args.out.resolve())
    print(json.dumps(result,ensure_ascii=False),flush=True)


if __name__=='__main__':main()
