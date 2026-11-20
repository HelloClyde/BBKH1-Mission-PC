"""Re-export exact UI text from recorded RGB jobs without repeating model inference."""
import argparse
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.ui_restore import label_regions,erase_label_residue,ui_matte,match_ui_palette,draw_labels


def main():
    """Clear small original text remnants found in the actual game while retaining all model artwork."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--profile',type=Path,required=True)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--resource',type=int,action='append',help='Limit a corrective export to these resource IDs')
    args=parser.parse_args()
    repo=Path(__file__).resolve().parents[2];root=args.profile.resolve()
    definitions=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    reports=json.loads((root/'ui-art-completion.json').read_text(encoding='utf-8'))
    state=json.loads((root/'sources.json').read_text(encoding='utf-8'))
    for key,record in reports.items():
        rid=record['resource_id'];labels=label_regions(definitions,rid)
        if args.resource and rid not in args.resource:continue
        if not labels:continue
        source=np.array(Image.open(args.assets/entries[rid]['editable']).convert('RGBA'))
        source[np.all(source[:,:,:3]==[255,0,255],axis=2)]=0
        original=Image.fromarray(source)
        with Image.open(root/f'ui-art-jobs/ui-{rid:05d}/rgb.png') as raw:
            cleaned=erase_label_residue(raw,original,labels)
            result=ui_matte(cleaned,original,tuple(record['physical']))
        result=match_ui_palette(result,original)
        result=draw_labels(result,original,labels,repo/'assets/fonts/NotoSansCJKsc-Regular.otf')
        path=root/'tiles'/(key+'.png');atomic_png(result,path)
        a=np.asarray(result.getchannel('A'))>16;b=np.asarray(original.getchannel('A').resize(result.size,Image.Resampling.NEAREST))>16
        iou=float((a&b).sum()/max(1,(a|b).sum()));area=float(a.sum()/max(1,b.sum()))
        if iou<.85 or not .8<area<1.2:raise ValueError(f'UI{rid}: matte/layout changed')
        record.update(output_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),labels=labels,
                      alpha_iou=iou,alpha_area_ratio=area,old_text_edge_cleanup=True)
        state[key]=dict(record,previous=state[key]['previous'])
    atomic_json(root/'ui-art-completion.json',reports);atomic_json(root/'sources.json',state)
    print('Fixed labels re-exported from existing model jobs')


if __name__=='__main__':main()
