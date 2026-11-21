"""Recover omitted blood from frozen SeedVR RGB and rebuild only changed actor candidates."""

import argparse
import json
from pathlib import Path
import time

from PIL import Image

from mission_assets.actor_mattes import retain_chromatic_foreground,retain_white_background_foreground
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_pack import assemble_resource,digest
from mission_assets.temporal import inferred_cutout,place_cutout
from pack_missing_assets import pack_one
from repair_missing_asset_edges import retire_directory


def revise_resource(assets,work,candidate,pack,record,image_info):
    """Keep model RGB/raw alpha immutable; retire old cutouts and retain exact revision evidence."""
    rid=record['id'];state_path=work/'actor-chroma-state-v3'/f'{rid:05d}.json'
    if state_path.exists():
        saved=json.loads(state_path.read_text())
        if digest(candidate/f'completion/{rid:05d}/resource.json')!=saved['receipt_sha256']:
            raise ValueError('Revised actor changed after assembly')
        return saved
    root=work/'actor-results'/f'{rid:05d}'
    revision=work/'actor-chroma-revisions-v3'/f'{rid:05d}'
    backup=work.parent/'rejected/actor-semantic-alpha-v3'/f'{rid:05d}'
    changed=[];poses=[]
    for direction in range(record['virtual']['rows']):
        folder=root/f'direction-{direction}'
        report=json.loads((folder/'result.json').read_text())
        identity=json.loads((folder/'identity.json').read_text())
        revisions=[]
        for pose,name in enumerate(report['rgba']):
            with Image.open(folder/f'restored-rgb/{pose:03d}.png') as image:rgb=image.convert('RGB')
            with Image.open(folder/f'inferred-alpha/{pose:03d}.png') as image:original_matte=image.convert('L')
            background=report.get('background_rgb')
            if background is None:
                alpha,details=retain_chromatic_foreground(rgb,original_matte)
            elif background==[255,255,255] and report.get('white_background_matte_recovery'):
                alpha,details=retain_white_background_foreground(rgb,original_matte)
            else:
                # A contrasting input already has its own recorded matting result;
                # the neutral-background chroma heuristic must not treat it as foreground.
                alpha=original_matte
                details=dict(added_pixels=0,added_core_pixels=0,method='Recorded contrast-background BiRefNet',
                             background_rgb=background,original_mask_used=False)
            tile=place_cutout(inferred_cutout(rgb,alpha,127 if background is None else background),
                             report['output_size'],identity['geometry']['physical'])
            current=folder/name
            with Image.open(current) as image:pixel_changed=image.convert('RGBA').tobytes()!=tile.tobytes()
            if pixel_changed:
                revised=revision/f'direction-{direction}'/name
                atomic_png(tile,revised)
                if digest(current)!=digest(revised):
                    retired=backup/f'direction-{direction}'/name
                    assert current.resolve().is_relative_to(root.resolve())
                    assert retired.resolve().is_relative_to(backup.resolve())
                    assert not retired.exists()
                    retired.parent.mkdir(parents=True,exist_ok=True)
                    current.rename(retired)
                    revised.replace(current)
                    changed.append(dict(direction=direction,pose=pose,**details))
            revisions.append(details)
            poses.append(dict(direction=direction,pose=pose,**details))
        # Preserve the previous report alongside the exact old cutouts.
        previous=backup/f'direction-{direction}/result.json'
        if not previous.exists():
            previous.parent.mkdir(parents=True,exist_ok=True)
            previous.write_bytes((folder/'result.json').read_bytes())
        report['rgb_chroma_matte_revision']=dict(version=3,poses=revisions,
            method='BiRefNet matte supplemented only from restored RGB colored foreground',original_mask_used=False)
        atomic_json(folder/'result.json',report)
    existing=candidate/f'completion/{rid:05d}'
    # Receipt also carries the exact new matte method even when no pixels needed repair.
    retire_directory(existing,backup/'candidate',candidate/'completion',backup)
    receipt=assemble_resource(work,assets,candidate,record)
    receipt_sha=digest(existing/'resource.json')
    retired_native=pack/'rejected/actor-semantic-alpha-v3'
    retired_native.mkdir(parents=True,exist_ok=True)
    for suffix in ('.h1tx','.h1tx.json'):
        source=pack/(f'{rid:05d}'+suffix);target=retired_native/source.name
        assert source.resolve().is_relative_to(pack.resolve()) and target.resolve().is_relative_to(retired_native.resolve())
        assert not target.exists()
        source.rename(target)
    native=pack_one(candidate,record,image_info,pack)
    item=dict(id=rid,complete=True,receipt_sha256=receipt_sha,native=native,
        changed_poses=changed,poses=poses,source_mask_reapplied=False,
        review_required=True,installed=False,original_model_rgb_retained=True)
    atomic_json(state_path,item)
    return item


def main():
    """Optionally follow completed resources without restarting or changing the GPU worker."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('assets','work','candidate','pack'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--watch',action='store_true')
    parser.add_argument('--resources',type=int,nargs='+')
    args=parser.parse_args()
    assets,work,candidate,pack=[p.resolve() for p in (args.assets,args.work,args.candidate,args.pack)]
    if work.parent!=candidate.parent or any(p.is_relative_to(assets) for p in (work,candidate,pack)):
        parser.error('Use sibling work/candidate directories outside immutable source assets')
    plan=json.loads((work/'plan.json').read_text())
    targets=[r for r in plan['resources'] if r['kind'] in ('actor','actor-alt')
             and (not args.resources or r['id'] in args.resources)]
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']}
    done={}
    while True:
        for record in targets:
            rid=record['id']
            if rid in done or not (pack/f'{rid:05d}.h1tx.json').exists():continue
            item=revise_resource(assets,work,candidate,pack,record,entries[rid]['image'])
            done[rid]=item
            print(f"ACTOR_MATTE {len(done)}/{len(targets)} id={rid} changed_poses={len(item['changed_poses'])}",flush=True)
            atomic_json(work/'actor-matte-progress.json',dict(resources=list(done.values()),
                selected_complete=len(done)==len(targets),complete=len(done)==75,
                final_native_index_replay_required=True,review_required=True))
        if len(done)==len(targets) or not args.watch:break
        time.sleep(30)


if __name__=='__main__':main()
