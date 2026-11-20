"""Restore both complete original travel-book images directly with SeedVR, including original text."""
import argparse
import hashlib
import io
import json
from pathlib import Path
from PIL import Image
import numpy as np

from mission_assets.book_restore import book_cutout
from mission_assets.seedvr import neutral_rgb
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.ui_restore import label_regions
from mission_assets.restoration_policy import rgb_engine


def main():
    """Generate only two-page override masters; leave the base profile untouched until acceptance."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--comfy-input',type=Path,required=True)
    args=parser.parse_args()
    if args.out.resolve().is_relative_to(args.base.resolve()):parser.error('Use a separate candidate directory')
    repo=Path(__file__).resolve().parents[2];out=args.out;out.mkdir(parents=True,exist_ok=True)
    profile=json.loads((args.base/'profile.json').read_text(encoding='utf-8'))
    resources={r['id']:r for r in profile['resources']}
    entries={r['id']:r for r in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    definitions=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))
    client=IndependentBatchClient(args.comfy_input)
    report={};selected=[]
    for rid in [45,46]:
        resource=resources[rid];key=Path(resource['tiles'][0]).stem;labels=label_regions(definitions,rid)
        pixels=np.array(Image.open(args.assets/entries[rid]['editable']).convert('RGBA'))
        pixels[np.all(pixels[:,:,:3]==[255,0,255],axis=2)]=0
        original=Image.fromarray(pixels);rgb=neutral_rgb(original)
        folder=out/'book-direct-jobs'/f'{rid:05d}';folder.mkdir(parents=True,exist_ok=True)
        original.save(folder/'original.png');rgb.save(folder/'input.png')
        size=(resource['width'],resource['height'])
        print(f'SeedVR book {rid}: {original.size} -> {size}',flush=True)
        engine=rgb_engine(rid)
        if engine!='seedvr':raise ValueError('Tree assets use restore_tree_family.py')
        outputs,job=client.run(engine,[rgb],size,folder/'job.json',steps=1)
        (folder/'rgb.png').write_bytes(outputs[0]);restored=Image.open(io.BytesIO(outputs[0])).convert('RGB')
        result=book_cutout(restored)
        path=out/'tiles'/(key+'.png');atomic_png(result,path)
        actual=np.asarray(result.getchannel('A'))>16
        reference=np.asarray(original.getchannel('A').resize(size,Image.Resampling.NEAREST))>16
        opaque=np.asarray(result.getchannel('A'))==255
        if not np.array_equal(np.asarray(result)[:,:,:3][opaque],np.asarray(restored)[opaque]):
            raise ValueError('Direct SeedVR opaque RGB was modified')
        iou=float((actual&reference).sum()/max(1,(actual|reference).sum()))
        if iou<.94:raise ValueError(f'Book{rid} silhouette changed: {iou}')
        report[key]=dict(resource_id=rid,slot=0,method='Direct SeedVR original book including lettering + new gray RGB alpha',
            prompt_id=job['prompt_id'],physical=list(size),labels=labels,alpha_iou=iou,source_mask_reapplied=False,
            output_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),old_glyph_tracing=False,
            alpha_source='new RGB neutral separation including enclosed holes; color-key residue removed',
            text_removed=False,text_overlaid=False,palette_postprocess=False,opaque_rgb_identical_to_seedvr=True,
            original_fold_preserved=True)
        selected.append(resource)
        atomic_json(out/'book-completion.json',report)
        print(f'Book{rid} ready; alpha IoU={iou:.4f}',flush=True)
    profile['resources']=selected;profile['counts']={'resources':2,'unique_frames':2}
    profile['provenance']['book_direct_seedvr']='book-completion.json'
    atomic_json(out/'profile.json',profile)


if __name__=='__main__':main()
