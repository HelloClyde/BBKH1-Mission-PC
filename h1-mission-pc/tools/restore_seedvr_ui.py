"""Restore original HUD11 directly; explicit other IDs retain the earlier UI restoration mode."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import cv2
import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.ui_restore import label_regions,ui_matte,match_ui_palette,draw_labels
from mission_assets.hud_restore import direct_ui_input,padded_ui_cutout
from mission_assets.restoration_policy import load_policy


def prepare_seedvr_ui(original,labels):
    """Remove complete fixed-text boxes and extend foreground color before inpainting."""
    rgba=np.array(original.convert('RGBA'));mask=np.zeros(rgba.shape[:2],np.uint8)
    for text,box,*style in labels:
        x0,y0,x1,y1=box
        mask[max(0,y0-1):min(original.height,y1+1),max(0,x0-1):min(original.width,x1+1)]=255
    valid=(rgba[:,:,3]>=128)&(mask==0)
    if not valid.any():raise ValueError('UI has no unlettered artwork')
    _,nearest=distance_transform_edt(~valid,return_indices=True)
    context=rgba[:,:,:3].copy();transparent=rgba[:,:,3]<128
    context[transparent]=context[nearest[0],nearest[1]][transparent]
    # A dark inscription may occupy nearly the entire brass plate. Inpainting
    # the whole rectangle from the surrounding dark border would erase the
    # plate's light color. Extend actual unlettered brass samples within it.
    for text,box,*style in labels:
        if not style or style[0]!='dark':continue
        x0,y0,x1,y1=box;region=rgba[y0:y1,x0:x1,:3]
        brass=(region[:,:,0]>100)&(region[:,:,1]>70)&(region[:,:,1]>region[:,:,2]*1.2)
        if brass.sum()<8:continue
        _,closest=distance_transform_edt(~brass,return_indices=True)
        context[y0:y1,x0:x1]=region[closest[0],closest[1]]
        mask[y0:y1,x0:x1]=0
    rgba[:,:,:3]=cv2.inpaint(context,mask,3,cv2.INPAINT_TELEA)
    clean=Image.fromarray(rgba)
    white=Image.new('RGBA',original.size,'white');white.alpha_composite(clean)
    return clean,white.convert('RGB')


def main():
    """Write independent override candidates and actual job records; do not overwrite the base."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','base','out','comfy-input']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resource',type=int,action='append',help='Default: authorized direct-original HUD11; other IDs require an explicit selection')
    args=parser.parse_args();base=args.base.resolve();out=args.out.resolve()
    if out==base or out.is_relative_to(base):parser.error('Use a separate candidate directory')
    repo=Path(__file__).resolve().parents[2]
    profile=json.loads((base/'profile.json').read_text(encoding='utf-8'))
    resources={r['id']:r for r in profile['resources']}
    entries={r['id']:r for r in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    states=json.loads((base/'sources.json').read_text(encoding='utf-8'))
    definitions=json.loads((repo/'workflows/mission-ui-labels.json').read_text(encoding='utf-8'))
    policy=load_policy();targets=args.resource or policy['direct_original_ui_resources']
    client=IndependentBatchClient(args.comfy_input);report={};selected=[]
    for rid in targets:
        resource=resources[rid];key=Path(resource['tiles'][0]).stem;labels=label_regions(definitions,rid)
        if any(style and style[0]=='traced' for text,box,*style in labels):raise ValueError('Use actual font labels')
        pixels=np.array(Image.open(args.assets/entries[rid]['editable']).convert('RGBA'))
        pixels[np.all(pixels[:,:,:3]==[255,0,255],axis=2)]=0
        original=Image.fromarray(pixels);direct_original=(rid in policy['direct_original_ui_resources'])
        if direct_original:
            clean=original.copy();rgb=direct_ui_input(original,padding=0)
        else:clean,rgb=prepare_seedvr_ui(original,labels)
        folder=out/'seedvr-ui-jobs'/f'{rid:05d}';folder.mkdir(parents=True,exist_ok=True)
        atomic_png(original,folder/'original.png')
        atomic_png(clean,folder/('prepared-original.png' if direct_original else 'without-text.png'))
        size=(resource['width'],resource['height'])
        # Context padding protects delicate outer metal edges and very thin strips.
        pad=16;px=round(pad*size[0]/original.width);py=round(pad*size[1]/original.height)
        padded=Image.new('RGB',(rgb.width+pad*2,rgb.height+pad*2),'white');padded.paste(rgb,(pad,pad))
        model_size=(size[0]+px*2,size[1]+py*2);atomic_png(padded,folder/'input.png')
        print(f'SeedVR UI{rid} {original.size} -> {size}; padded {model_size}',flush=True)
        outputs,job=client.run('seedvr',[padded],model_size,folder/'job.json',steps=1)
        (folder/'rgb.png').write_bytes(outputs[0])
        with Image.open(io.BytesIO(outputs[0])) as restored:
            cropped=restored.convert('RGB').crop((px,py,px+size[0],py+size[1]))
        atomic_png(cropped,folder/'cropped-rgb.png')
        if direct_original:
            with Image.open(io.BytesIO(outputs[0])) as restored:
                matte=padded_ui_cutout(restored.convert('RGB'))
            atomic_png(matte,folder/'padded-rgba.png')
            result=matte.crop((px,py,px+size[0],py+size[1]))
            opaque=np.asarray(result.getchannel('A'))==255
            if not np.array_equal(np.asarray(result)[:,:,:3][opaque],np.asarray(cropped)[opaque]):
                raise ValueError('Direct HUD opaque RGB differs from actual SeedVR output')
        else:
            result=draw_labels(match_ui_palette(ui_matte(cropped,original,size),clean),original,labels,repo/'assets/fonts/NotoSansCJKsc-Regular.otf')
        path=out/'tiles'/(key+'.png');atomic_png(result,path)
        actual=np.asarray(result.getchannel('A'))>16
        reference=np.asarray(original.getchannel('A').resize(size,Image.Resampling.NEAREST))>16
        iou=float((actual&reference).sum()/max(1,(actual|reference).sum()))
        area=float(actual.sum()/max(1,reference.sum()))
        if iou<.88 or not .85<area<1.15:raise ValueError(f'UI{rid} new RGB matte needs review: IoU{iou}, area{area}')
        report[key]=dict(resource_id=rid,slot=0,method='SeedVR original UI + new white RGB matte + exact high-resolution font',
            prompt_id=job['prompt_id'],physical=list(size),logical=list(original.size),labels=labels,
            alpha_iou=iou,alpha_area_ratio=area,source_mask_reapplied=False,
            alpha_source='New white RGB connected regions; original interior layout used only as seeds',
            previous_method=states[key]['method'],output_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
            crop_box=[px,py,px+size[0],py+size[1]],inference_size=list(model_size))
        if direct_original:
            report[key].update(method='Direct SeedVR original HUD including lettering + padded exterior RGB alpha',
                text_removed=False,text_overlaid=False,palette_postprocess=False,opaque_rgb_identical_to_seedvr=True,
                alpha_source='Exterior white components and edge coverage from full padded new RGB; no original alpha overlay')
        selected.append(resource);atomic_json(out/'seedvr-ui-completion.json',report)
        print(f'UI{rid} ready, matte IoU={iou:.4f}',flush=True)
    profile['resources']=selected;profile['counts']={'resources':len(selected),'unique_frames':len(report)}
    profile['provenance']['seedvr_ui_correction']='seedvr-ui-completion.json'
    atomic_json(out/'profile.json',profile)


if __name__=='__main__':main()
