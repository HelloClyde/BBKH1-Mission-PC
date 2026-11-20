"""Export one consistently refined complete city terrain family from recorded map contexts."""
import argparse
from collections import Counter,defaultdict
import hashlib
import json
import os
from pathlib import Path
import shutil

from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.ground_context import map_cells,compose_ground,context_image,clean_source_tile,match_ground_color,extract_ground,fuse_ground_detail
from mission_assets.hybrid_plan import atomic_png


def main():
    """Reuse existing RGB inference; never submit GPU work or mix treatment within this family."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--jobs',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--initializers',type=Path,required=True)
    parser.add_argument('--allow-incomplete',action='store_true',help='Review only; do not use as a final profile')
    args=parser.parse_args()
    base,output,jobs=args.base.resolve(),args.out.resolve(),args.jobs.resolve()
    if output==base or output.is_relative_to(base) or output==jobs:parser.error('Use a separate output')
    if not (output/'profile.json').exists():shutil.copytree(base,output,copy_function=os.link)
    profile=json.loads((base/'profile.json').read_text(encoding='utf-8'))
    original_state=json.loads((base/'sources.json').read_text(encoding='utf-8'))
    state=dict(original_state)
    plan=json.loads((jobs/'ground-context-plan.json').read_text(encoding='utf-8'))
    resource=next(r for r in profile['resources'] if r['id']==plan['image_id'])
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    _,cols,rows,cells=map_cells((args.assets/entries[plan['map_id']]['editable']).read_bytes(),len(resource['tiles']))
    atlas=Image.open(args.assets/entries[plan['image_id']]['editable']).convert('RGBA')
    canvas=compose_ground(atlas,cols,rows,cells)
    targets={Path(tile).stem for tile in resource['tiles'] if isinstance(tile,str)
             and original_state[Path(tile).stem]['method'] in ('SeedVR RGB + new BiRefNet alpha','SeedVR-original-ground-held')}
    best={}
    for index,context in enumerate(plan['contexts']):
        folder=jobs/'ground-context-jobs'/f"map-{plan['map_id']:05d}-patch-{index:03d}"
        if not (folder/'rgb.png').exists() or not (args.initializers/f'initializer-{index:03d}/rgb.png').exists():continue
        job=json.loads((folder/'job.json').read_text(encoding='utf-8'))
        if job.get('status')!='complete':continue
        for cell in cells:
            tile=resource['tiles'][cell['slot']]
            if not isinstance(tile,str):continue
            key=Path(tile).stem
            if key not in targets:continue
            margin=min(cell['x']-context['x'],context['x']+context['width']-cell['x']-64,
                       cell['y']-context['y'],context['y']+context['height']-cell['y']-32)
            if margin>=8 and (key not in best or margin>best[key]['margin']):
                best[key]=dict(index=index,context=context,cell=cell,margin=margin,folder=folder)
    missing=sorted(targets-best.keys())
    if missing and not args.allow_incomplete:raise ValueError(f'{len(missing)} terrain frames still need a completed context')
    grouped=defaultdict(list)
    for key,choice in best.items():grouped[choice['index']].append((key,choice))
    reports={}
    for index,items in sorted(grouped.items()):
        choice=items[0][1];folder=choice['folder'];context=choice['context']
        with Image.open(folder/'rgb.png') as raw,Image.open(args.initializers/f'initializer-{index:03d}/rgb.png') as initializer:
            corrected,border=fuse_ground_detail(raw,initializer,context_image(canvas,context))
        job=json.loads((folder/'job.json').read_text(encoding='utf-8'))
        for key,choice in items:
            tile=extract_ground(corrected,clean_source_tile(atlas,choice['cell']['slot']),choice['cell'],context,
                                (resource['width'],resource['height']),seam_pixels=4,border_reference=border)
            path=output/'tiles'/(key+'.png');atomic_png(tile,path)
            record=dict(method='RealESRGAN faithful structure + FLUX.2 context microdetail + source palette',
                        map_id=plan['map_id'],image_id=plan['image_id'],context_index=index,cell=choice['cell'],
                        prompt_id=job['prompt_id'],source_color_seam_border_pixels=4,source_mask_reapplied=False,
                        alpha_source='fixed analytic ground geometry',low_frequency_luminance='faithful CNN structure',
                        detail_transfer='luminance frequency band, delta bounded4Lab, reject new unsupported edges',
                        output_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
            reports[key]=record;state[key]=dict(record,previous=original_state[key])
    profile['complete']=not missing
    profile['counts']['methods']=dict(Counter(v['method'] for v in state.values()))
    profile['counts']['ground_context_unique_frames']=len(reports)
    profile['provenance']['ground_context_restoration']='ground-family-completion.json'
    atomic_json(output/'ground-family-completion.json',dict(complete=not missing,unique_frames=len(reports),
                expected=len(targets),missing=missing,frames=reports,water_unchanged=True))
    atomic_json(output/'sources.json',state);atomic_json(output/'profile.json',profile)
    print(f'Consistent terrain family: {len(reports)}/{len(targets)}; complete={not missing}',flush=True)


if __name__=='__main__':main()
