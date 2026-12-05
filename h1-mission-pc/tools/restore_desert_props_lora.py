"""Restore the reported dead tree and barrel cacti with V17B-generated RGBA only."""
import argparse
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image

from restore_map_lora import PROJECT, LORA, LORA_SHA, sha, write_json
from restore_foreground_lora_pilot import generate

PRIORITIES = {
    8274: ('Restore this exact leafless dead tree. Preserve every existing trunk, fork, thin '
           'branch, broken tip and the gray-brown bark colors. All spaces between branches '
           'are transparent empty air, never gray or beige solid surfaces. No leaves, '
           'extra branches, ground, shadows, backdrop or objects.'),
    8315: ('Restore this exact group of barrel cacti. Preserve the existing number, shape, '
           'positions, ribs, fine spines and muted dark colors. The spaces around and '
           'between the cacti remain transparent. No extra plants, ground, shadows or backdrop.'),
}


def tile_positions(length):
    """Keep 1024-pixel model crops with at least 256 pixels of shared context."""
    return [0] if length <= 1024 else sorted(set([*range(0, length-1024, 768), length-1024]))


def prepare(repo, out):
    """Freeze original keyed RGBA and matching runtime dimensions before inference."""
    sys.path.insert(0, str(PROJECT))
    from rgba_sr import resize_rgba
    assert sha(LORA) == LORA_SHA
    base = repo / 'assets/mission-hd-scene'
    assets = repo / 'assets/mission'
    entries = {entry['id']: entry for entry in json.loads((assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    resources = {item['id']: item for item in json.loads((base/'profile.json').read_text(encoding='utf-8'))['resources']}
    for name in ['original', 'inputs', 'native', 'tiles', 'records']:
        (out/name).mkdir(parents=True, exist_ok=True)
    jobs, samples = [], []
    for resource_id, priority in PRIORITIES.items():
        entry, resource = entries[resource_id], resources[resource_id]
        assert resource['columns'] == resource['rows'] == 1
        original = Image.open(assets/entry['editable']).convert('RGBA')
        assert original.size == (entry['image']['tile_width'], entry['image']['tile_height'])
        pixels = np.array(original)
        key = (pixels[...,0] >= 248) & (pixels[...,1] <= 8) & (pixels[...,2] >= 248)
        pixels[key] = 0
        pixels[pixels[...,3] == 0, :3] = 0
        original = Image.fromarray(pixels)
        source = out/'original'/f'{resource_id:05d}.png'
        original.save(source)
        width, height = resource['width'], resource['height']
        native_size = tuple((length+64+31)//32*32 for length in (width, height))
        canvas = Image.new('RGBA', native_size)
        canvas.paste(resize_rgba(original, (width, height)), (32, 32))
        sample = dict(id=resource_id, source=str(source), source_sha256=sha(source),
                      original_editable_sha256=sha(assets/entry['editable']),
                      logical=list(original.size), size=[width, height], native_size=list(native_size),
                      crop=[32, 32, 32+width, 32+height], key_pixels_removed=int(key.sum()),
                      current=resource['tiles'][0], current_sha256=sha(base/resource['tiles'][0]))
        samples.append(sample)
        positions = [(x,y) for y in tile_positions(canvas.height) for x in tile_positions(canvas.width)]
        for number, (x,y) in enumerate(positions):
            job_id = resource_id*1000+number
            tile = canvas.crop((x,y,x+min(1024,canvas.width),y+min(1024,canvas.height)))
            path = out/'inputs'/f'{job_id:05d}.png'
            tile.save(path)
            prompt = priority + (' This is a spatial crop of the original object; preserve exactly '
                                 'the visible fragment and do not invent a complete tree.' if len(positions)>1 else '')
            jobs.append(dict(id=job_id, parent_id=resource_id, source=str(path), source_sha256=sha(path),
                             input=str(path), input_sha256=sha(path), priority=prompt,
                             native_size=list(tile.size), crop=[0,0,*tile.size], position=[x,y]))
    plan = dict(format='h1-desert-props-lora', version=1, resources=list(PRIORITIES),
                lora=str(LORA), lora_sha256=LORA_SHA,
                implementation_sha256=sha(PROJECT/'qwen_rgba_sr.py'),
                inference_driver_sha256=sha(Path(__file__).with_name('restore_foreground_lora_pilot.py')),
                seed=2026, strength=1.0, sigma_policy='last official Turbo sigma, one guided Euler step',
                input_policy='original low-resolution RGBA; reserved magenta to transparent; premultiplied sizing only',
                external_matting=False, source_mask_reapplied=False, color_match=False,
                text_vision_max_pixels=None, spatial_tile=dict(size=1024, overlap=256),
                vae_tiling=dict(threshold_pixels=1000000, tile_size=768, tile_stride=640),
                jobs=jobs, samples=samples)
    previous = out/'plan.json'
    if previous.exists() and json.loads(previous.read_text(encoding='utf-8')) != plan:
        raise ValueError('Frozen inputs changed; select a new output directory')
    write_json(previous, plan)
    return plan


def stitch(plan, out):
    """Blend only newly predicted premultiplied RGBA in shared crop regions."""
    resources = []
    for sample in plan['samples']:
        width, height = sample['native_size']
        rgb = np.zeros((height,width,3), np.float32)
        alpha = np.zeros((height,width), np.float32)
        total = np.zeros((height,width), np.float32)
        patches = []
        for job in plan['jobs']:
            if job['parent_id'] != sample['id']:
                continue
            key = f'{job["id"]:05d}'
            record = json.loads((out/'records'/f'{key}.json').read_text(encoding='utf-8'))
            assert record['output_alpha_native'] and not record['source_mask_reapplied']
            native = out/'native'/f'{key}.png'
            assert sha(native) == record['native_sha256']
            pixels = np.asarray(Image.open(native).convert('RGBA'), dtype=np.float32)/255
            x, y = job['position']; ph,pw = pixels.shape[:2]
            wx, wy = np.ones(pw,np.float32), np.ones(ph,np.float32)
            if x: wx[:256] = np.linspace(.001,1,256)
            if x+pw<width: wx[-256:] *= np.linspace(1,.001,256)
            if y: wy[:256] = np.linspace(.001,1,256)
            if y+ph<height: wy[-256:] *= np.linspace(1,.001,256)
            weights = wy[:,None]*wx[None,:]
            opacity = pixels[...,3]*weights
            rgb[y:y+ph,x:x+pw] += pixels[...,:3]*opacity[...,None]
            alpha[y:y+ph,x:x+pw] += opacity
            total[y:y+ph,x:x+pw] += weights
            patches.append(dict(id=job['id'], position=[x,y], sha256=sha(native)))
        assert (total>0).all()
        colors = np.divide(rgb,alpha[...,None],out=np.zeros_like(rgb),where=alpha[...,None]>1e-8)
        pixels = np.rint(np.clip(np.dstack([colors,alpha/total]),0,1)*255).astype(np.uint8)
        pixels[pixels[...,3]==0,:3]=0
        output = Image.fromarray(pixels).crop(sample['crop'])
        key = f'{sample["id"]:05d}'
        output.save(out/'tiles'/f'{key}.png')
        assert output.size == tuple(sample['size']) and output.getchannel('A').getextrema() == (0,255)
        write_json(out/'records'/f'{key}.json', dict(complete=True, id=sample['id'], size=list(output.size),
                   output_sha256=sha(out/'tiles'/f'{key}.png'), patches=patches,
                   generated_alpha_only=True, source_mask_reapplied=False, external_matting=False,
                   assembly='overlap blend of generated premultiplied RGBA; original grid and anchors retained'))
        resources.append(dict(id=sample['id'], columns=1, rows=1, width=output.width, height=output.height,
                              tiles=[f'tiles/{key}.png']))
    write_json(out/'profile.json',dict(format='h1-mission-texture-profile',version=1,complete=True,resources=resources))
    write_json(out/'completion.json',dict(complete=True,resources=list(PRIORITIES),
               generated_alpha_only=True,source_mask_reapplied=False,external_matting=False,installed=False))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--plan-only',action='store_true')
    args = parser.parse_args()
    out = args.out.resolve()
    plan = prepare(args.repo.resolve(),out)
    print(f'Frozen {len(plan["samples"])} original RGBA resources / {len(plan["jobs"])} native model crops',flush=True)
    if not args.plan_only:
        generate(plan,out)
        stitch(plan,out)
        print('Completed V17B-generated RGBA restoration',flush=True)


if __name__ == '__main__':
    main()
