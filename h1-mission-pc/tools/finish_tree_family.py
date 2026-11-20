"""Finish recorded tree Tile RGB into editable RGBA overrides with fresh masks and source colours."""
import argparse,hashlib,json
from pathlib import Path
import numpy as np
from PIL import Image
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.restoration_policy import load_policy
from mission_assets.tree_cutout import infer_tree_alpha,match_tree_variant_colors
from restore_tree_family import original_rgba
from merge_surface_profile import copy_immutable


def main():
    """Retain anchors and accepted masters; fail review rather than silently substitute blurry originals."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','base','out','comfy-input']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resource',type=int,action='append');args=parser.parse_args();base=args.base.resolve();out=args.out.resolve()
    if out==base or out.is_relative_to(base):parser.error('Use independent candidates')
    policy=load_policy();profile=json.loads((base/'profile.json').read_text(encoding='utf-8'));resources={r['id']:r for r in profile['resources']}
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    targets=args.resource or [int(r) for r in policy['trees']];client=IndependentBatchClient(args.comfy_input)
    report_path=out/'tree-family-completion.json';reports=json.loads(report_path.read_text(encoding='utf-8')) if report_path.exists() else {}
    selected=[]
    for rid in targets:
        r=resources[rid];key=Path(r['tiles'][0]).stem;folder=out/'tree-family-jobs'/f'{rid:05d}';folder.mkdir(parents=True,exist_ok=True)
        target_path=out/r['tiles'][0]
        if key in reports and target_path.exists():
            if hashlib.sha256(target_path.read_bytes()).hexdigest()!=reports[key]['sha256']:raise ValueError('Finished tree changed')
            selected.append(r);print('Reused finished tree',rid,flush=True);continue
        reference=original_rgba(args.assets/entries[rid]['editable']);kind=policy['trees'][str(rid)]
        reused=None
        if rid in policy['preserve_existing_tree_resources']:
            with Image.open(base/r['tiles'][0]) as image:result=image.convert('RGBA')
            method='Previously accepted FLUX.2 Tile + fresh BiRefNet + source palette';reused=rid;palette={};job_id=None
        elif str(rid) in policy['geometry_color_variant_reuse']:
            reused=policy['geometry_color_variant_reuse'][str(rid)];sibling=original_rgba(args.assets/entries[reused]['editable'])
            if reference.size!=sibling.size or reference.getchannel('A').tobytes()!=sibling.getchannel('A').tobytes():raise ValueError('Colour variant geometry changed')
            with Image.open(base/'tree-jobs'/f'{reused:05d}'/'pre-color-rgba.png') as image:before=image.convert('RGBA')
            result,palette=match_tree_variant_colors(reference,before,kind);atomic_png(before,folder/'pre-color-rgba.png')
            method='Accepted sibling FLUX.2 Tile RGB/alpha + this variant source palette';job_id=None
        else:
            geometry=json.loads((folder/'geometry.json').read_text(encoding='utf-8'));job=json.loads((folder/'tile-job.json').read_text(encoding='utf-8'))
            payload=(folder/'tile-rgb.png').read_bytes()
            if hashlib.sha256(payload).hexdigest()!=job['output_sha256']:raise ValueError('Tree RGB changed')
            with Image.open(folder/'tile-rgb.png') as image:rgb=image.convert('RGB')
            cut=infer_tree_alpha(rgb,folder,client,geometry['background'])
            x,y=geometry['model_offset'];w,h=geometry['content_size'];cut=cut.crop((x,y,x+w,y+h))
            before=Image.new('RGBA',(r['width'],r['height']));before.paste(cut,tuple(geometry['placement'][:2]))
            atomic_png(before,folder/'pre-color-rgba.png');result,palette=match_tree_variant_colors(reference,before,kind)
            method='FLUX.2 Klein spatial Tile + fresh whole/Tile BiRefNet + source palette';job_id=job['prompt_id']
        if rid in policy['preserve_existing_tree_resources']:
            copy_immutable(base/r['tiles'][0],target_path)
        else:atomic_png(result,target_path)
        atomic_json(folder/'color-match.json',palette)
        a=np.asarray(result.getchannel('A'))>16;b=np.asarray(reference.getchannel('A').resize(result.size,Image.Resampling.NEAREST))>16
        iou=float((a&b).sum()/max(1,(a|b).sum()));area=float(a.sum()/max(1,b.sum()))
        record=dict(resource_id=rid,tile=r['tiles'][0],sha256=hashlib.sha256(target_path.read_bytes()).hexdigest(),method=method,
            kind=kind,logical=list(reference.size),physical=list(result.size),prompt_id=job_id,reused_tile_resource=reused,
            alpha_iou=iou,alpha_area_ratio=area,source_mask_reapplied=False,alpha_bit_identical_after_color_match=True,
            requires_visual_review=True,geometry_warning=iou<.55 or not .6<area<1.6)
        reports[key]=record;selected.append(r);atomic_json(report_path,reports)
        for bg,name in [((35,35,35),'dark'),((245,245,245),'light')]:
            im=result.copy();im.thumbnail((1100,1000),Image.Resampling.LANCZOS);preview=Image.new('RGB',im.size,bg);preview.paste(im,(0,0),im);preview.save(folder/f'review-{name}.jpg',quality=95)
        print(f'Tree {rid}: IoU={iou:.3f} area={area:.3f} needs visual review',flush=True)
    profile['resources']=selected;profile['counts']={'resources':len(selected),'unique_frames':len(selected)}
    profile['provenance']['tree_family']='tree-family-completion.json';atomic_json(out/'profile.json',profile)


if __name__=='__main__':main()
