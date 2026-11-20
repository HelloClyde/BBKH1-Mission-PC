"""Refine original UI artwork independently from exact fixed labels and dynamic C fonts."""
import argparse
from collections import Counter
import hashlib
import json
import math
import os
from pathlib import Path
import shutil

import numpy as np
from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.flux_surface import run_surface
from mission_assets.hybrid_plan import atomic_png
from mission_assets.ui_restore import label_regions, prepare_ui_input, erase_label_residue, ui_matte, match_ui_palette, draw_labels, ending_lettering, vector_slot_frame


def main():
    """Generate candidates with recorded source text and fresh image-derived alpha."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--comfy-input',type=Path,required=True)
    parser.add_argument('--prompt',type=Path,required=True)
    args=parser.parse_args()
    repo=Path(__file__).resolve().parents[2]
    definitions=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))
    ending=json.loads((repo/'workflows/mission-ui-ending-lines.json').read_text(encoding='utf-8'))
    font=repo/'assets/fonts/NotoSansCJKsc-Regular.otf'
    base,output=args.base.resolve(),args.out.resolve()
    if output==base or output.is_relative_to(base):parser.error('Use a separate candidate directory')
    if not (output/'profile.json').exists():shutil.copytree(base,output,copy_function=os.link)
    profile=json.loads((output/'profile.json').read_text(encoding='utf-8'))
    state=json.loads((output/'sources.json').read_text(encoding='utf-8'))
    original_state=json.loads((base/'sources.json').read_text(encoding='utf-8'))
    manifest=json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))
    entries={entry['id']:entry for entry in manifest['entries']}
    report_path=output/'ui-art-completion.json'
    reports=json.loads(report_path.read_text(encoding='utf-8')) if report_path.exists() else {}
    prompt=args.prompt.read_text(encoding='utf-8')
    targets=[]
    for resource in profile['resources']:
        for index,tile in enumerate(resource['tiles']):
            if isinstance(tile,str) and original_state.get(Path(tile).stem,{}).get('method')=='original-UI-preserved':
                targets.append((resource,index,Path(tile).stem))
    for resource,index,key in targets:
        if key in reports:continue
        rid=resource['id'];entry=entries[rid]
        original=Image.open(args.assets/entry['editable']).convert('RGBA')
        pixels=np.array(original)
        pixels[np.all(pixels[:,:,:3]==[255,0,255],axis=2)]=0
        original=Image.fromarray(pixels)
        labels=label_regions(definitions,rid)
        size=(resource['width'],resource['height'])
        job=None
        if rid==57:
            result=ending_lettering(original,size,font,ending)
            method='Exact source ending text + high-resolution font'
        elif rid==61:
            result=vector_slot_frame(original,size)
            method='Analytic original slot frame + antialiased bevel'
        else:
            source=prepare_ui_input(original,labels)
            job_folder=output/'ui-art-jobs'/f'ui-{rid:05d}'
            atomic_png(original,job_folder/'original.png')
            model_size=(math.ceil(size[0]/16)*16,math.ceil(size[1]/16)*16)
            restored,job=run_surface(source,prompt,job_folder,args.comfy_input,denoise=.5,size=model_size,initialize=True)
            restored=erase_label_residue(restored,original,labels)
            result=ui_matte(restored,original,size)
            result=match_ui_palette(result,original)
            result=draw_labels(result,original,labels,font)
            method='FLUX.2 original UI + new RGB matte + source palette + exact vector labels'
        path=output/'tiles'/(key+'.png');atomic_png(result,path)
        output_alpha=np.asarray(result.getchannel('A'))>16
        source_alpha=np.asarray(original.getchannel('A').resize(size,Image.Resampling.NEAREST))>16
        union=(output_alpha|source_alpha).sum()
        iou=float((output_alpha&source_alpha).sum()/max(1,union))
        area=float(output_alpha.sum()/max(1,source_alpha.sum()))
        if rid!=57 and (iou<.85 or not .8<area<1.2):raise ValueError(f'UI{rid} layout/matte needs review: IoU{iou}, area{area}')
        record=dict(resource_id=rid,slot=index,method=method,output_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                    labels=labels,physical=list(size),logical=list(original.size),alpha_iou=iou,alpha_area_ratio=area,
                    source_mask_reapplied=False,alpha_source=('font outlines' if rid==57 else 'analytic slot geometry' if rid==61 else 'new white RGB connected regions with interior layout seeds'),
                    prompt_id=job['prompt_id'] if job else None)
        reports[key]=record;state[key]=dict(record,previous=original_state[key])
        atomic_json(report_path,reports);atomic_json(output/'sources.json',state)
        print(f'UI{rid}: {len(reports)}/{len(targets)} IoU{iou:.4f}',flush=True)
    profile['counts']['methods']=dict(Counter(item['method'] for item in state.values()))
    profile['counts']['ui_refined_unique_frames']=len(reports)
    profile['provenance']['ui_art_restoration']='ui-art-completion.json'
    atomic_json(output/'profile.json',profile)


if __name__=='__main__':main()
