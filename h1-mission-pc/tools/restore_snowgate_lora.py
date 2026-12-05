"""Restore the reported snow-town gate from original RGBA with V17B's generated alpha."""
import argparse
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image

from restore_map_lora import PROJECT, LORA, LORA_SHA, sha, write_json
from restore_foreground_lora_pilot import generate

PRIORITY = (
    'Restore this exact isometric snow-covered stone town gate fragment. Preserve its exact '
    'silhouette, arch, pillars, ironwork, brick positions, snow coverage, lighting and colors. '
    'Recover existing stone, brick, iron and snow texture without changing the structure. '
    'The archway is empty transparent air: preserve every existing transparent opening and '
    'gap. Never fill the archway with a gray, black, white or colored solid surface. '
    'Invisible padding must remain transparent. Do not add doors, walls, objects, ground, '
    'shadows or a backdrop. This is a spatial crop; preserve the visible fragment and never '
    'invent missing parts or a second gate.'
)


def prepare(repo, out, resource_id):
    """Freeze original key-restored RGBA, existing grid and the accepted V17B checkpoint."""
    sys.path.insert(0, str(PROJECT))
    from rgba_sr import resize_rgba
    assert sha(LORA) == LORA_SHA
    assets, base = repo/'assets/mission', repo/'assets/mission-hd-scene'
    entries = {e['id']: e for e in json.loads((assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    resources = {r['id']: r for r in json.loads((base/'profile.json').read_text(encoding='utf-8'))['resources']}
    entry, resource = entries[resource_id], resources[resource_id]
    assert entry['image']['tile_count'] == resource['columns'] == resource['rows'] == 1
    for name in ('original', 'inputs', 'native', 'tiles', 'records'):
        (out/name).mkdir(parents=True, exist_ok=True)
    pixels = np.array(Image.open(assets/entry['editable']).convert('RGBA'))
    key = (pixels[...,0] >= 248) & (pixels[...,1] <= 8) & (pixels[...,2] >= 248)
    pixels[key] = 0
    pixels[pixels[...,3] == 0, :3] = 0
    original = Image.fromarray(pixels)
    source = out/'original'/f'{resource_id:05d}.png'; original.save(source)
    width, height = resource['width'], resource['height']
    # Align the canvas to the VAE grid. The 1003px gate fits a single 1024px column;
    # two vertical crops retain overlap without creating unnecessary horizontal seams.
    native_width = (width+31)//32*32
    native_height = (height+64+31)//32*32
    left, top = (native_width-width)//2, 32
    canvas = Image.new('RGBA', (native_width,native_height))
    canvas.paste(resize_rgba(original,(width,height)),(left,top))
    def positions(length):
        return [0] if length <= 1024 else sorted(set([*range(0,length-1024,768),length-1024]))
    jobs = []
    for y in positions(native_height):
        for x in positions(native_width):
            job_id=resource_id*1000+len(jobs)
            tile=canvas.crop((x,y,x+min(1024,native_width),y+min(1024,native_height)))
            path=out/'inputs'/f'{job_id:05d}.png';tile.save(path)
            jobs.append(dict(id=job_id,parent_id=resource_id,source=str(path),input=str(path),
                source_sha256=sha(path),input_sha256=sha(path),native_size=list(tile.size),
                crop=[0,0,*tile.size],position=[x,y],priority=PRIORITY))
    plan=dict(format='h1-snowgate-v17b',version=1,resource_id=resource_id,
        original_source=str(assets/entry['editable']),original_source_sha256=sha(assets/entry['editable']),
        source_rgba=str(source),source_rgba_sha256=sha(source),logical=list(original.size),
        size=[width,height],native_size=[native_width,native_height],crop=[left,top,left+width,top+height],
        prior_resource=resource,prior_png_sha256=sha(base/resource['tiles'][0]),
        lora=str(LORA),lora_sha256=LORA_SHA,implementation_sha256=sha(PROJECT/'qwen_rgba_sr.py'),
        driver_sha256=sha(Path(__file__)),seed=2026,strength=1.,
        sigma_policy='last official Turbo sigma, one guided Euler step',
        input_policy='original RGBA; magenta to transparent; premultiplied sizing only',
        external_matting=False,source_mask_reapplied=False,color_match=False,
        text_vision_max_pixels=None,spatial_tile=dict(size=1024,minimum_overlap=256),
        vae_tiling=dict(threshold_pixels=1000000,tile_size=768,tile_stride=640),jobs=jobs)
    previous=out/'plan.json'
    if previous.exists() and json.loads(previous.read_text(encoding='utf-8')) != plan:
        raise ValueError('Frozen inputs changed; use a new output directory')
    write_json(previous,plan)
    return plan


def assemble(plan,out):
    """Only generated premultiplied RGBA is blended; original alpha is never pasted back."""
    width,height=plan['native_size']
    colors=np.zeros((height,width,3),np.float32)
    opacity=np.zeros((height,width),np.float32)
    total=np.zeros((height,width),np.float32)
    for job in plan['jobs']:
        key=f'{job["id"]:05d}'
        record=json.loads((out/'records'/f'{key}.json').read_text(encoding='utf-8'))
        path=out/'native'/f'{key}.png'
        assert record['output_alpha_native'] and not record['source_mask_reapplied']
        assert sha(path)==record['native_sha256']
        pixels=np.asarray(Image.open(path).convert('RGBA'),dtype=np.float32)/255
        x,y=job['position'];h,w=pixels.shape[:2]
        wx,wy=np.ones(w,np.float32),np.ones(h,np.float32)
        if x:wx[:256]=np.linspace(.001,1,256)
        if x+w<width:wx[-256:]*=np.linspace(1,.001,256)
        if y:wy[:256]=np.linspace(.001,1,256)
        if y+h<height:wy[-256:]*=np.linspace(1,.001,256)
        weights=wy[:,None]*wx[None,:];alpha=pixels[...,3]*weights
        colors[y:y+h,x:x+w]+=pixels[...,:3]*alpha[...,None]
        opacity[y:y+h,x:x+w]+=alpha;total[y:y+h,x:x+w]+=weights
    assert (total>0).all()
    rgb=np.divide(colors,opacity[...,None],out=np.zeros_like(colors),where=opacity[...,None]>1e-8)
    pixels=np.rint(np.clip(np.dstack([rgb,opacity/total]),0,1)*255).astype(np.uint8)
    pixels[pixels[...,3]==0,:3]=0
    result=Image.fromarray(pixels).crop(plan['crop'])
    assert list(result.size)==plan['size'] and result.getchannel('A').getextrema()==(0,255)
    output=out/'tiles'/f'{plan["resource_id"]:05d}.png';result.save(output)
    write_json(out/'profile.json',dict(format='h1-mission-texture-profile',version=1,complete=True,
        resources=[dict(id=plan['resource_id'],columns=1,rows=1,width=result.width,height=result.height,
                        tiles=[output.relative_to(out).as_posix()])]))
    write_json(out/'completion.json',dict(complete=True,id=plan['resource_id'],
        output_sha256=sha(output),generated_alpha_only=True,source_mask_reapplied=False,
        external_matting=False,color_match=False,spatial_crops=len(plan['jobs']),installed=False))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--resource',type=int,choices=(8202,8203),default=8202)
    parser.add_argument('--plan-only',action='store_true')
    args=parser.parse_args();out=args.out.resolve()
    plan=prepare(args.repo.resolve(),out,args.resource)
    print(f'Prepared original RGBA gate {args.resource}: {len(plan["jobs"])} model crops',flush=True)
    if not args.plan_only:
        generate(plan,out);assemble(plan,out)
        print('Completed V17B snow gate with generated alpha only',flush=True)


if __name__=='__main__':main()
