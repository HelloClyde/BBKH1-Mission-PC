"""Feed the original low-resolution portal RGBA directly to the training project's native CLI."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

import numpy as np
from PIL import Image

PROJECT = Path('E:/qwen-image2.1_超分')
LORA = PROJECT / 'runs/v17b-ground-pairs/rgba-sr-step-00100.safetensors'
LORA_SHA = '794d9127207b3c8e6a1a3fd1061f44ed39fef816ee695e20838ed6cf733074e7'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def write_json(path, record):
    temporary = path.with_suffix('.tmp')
    temporary.write_text(json.dumps(record, indent=2) + '\n', encoding='utf-8')
    temporary.replace(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--resource', type=int, choices=[8342,8344], default=8342)
    parser.add_argument('--plan-only', action='store_true')
    args = parser.parse_args()
    repo, out = args.repo.resolve(), args.out.resolve()
    resource_id=args.resource
    out.mkdir(parents=True, exist_ok=True)
    assets = repo / 'assets/mission'
    base = repo / 'assets/mission-hd-scene'
    manifest = json.loads((assets / 'manifest.json').read_text(encoding='utf-8'))
    entry = next(e for e in manifest['entries'] if e['id'] == resource_id)
    base_profile = json.loads((base / 'profile.json').read_text(encoding='utf-8'))
    resource = next(r for r in base_profile['resources'] if r['id'] == resource_id)
    assert (resource['columns'], resource['rows']) == (3, 1)
    assert sha(LORA) == LORA_SHA
    atlas = Image.open(assets / entry['editable']).convert('RGBA')
    width, height = entry['image']['tile_width'], entry['image']['tile_height']
    frames = [atlas.crop((i*width, 0, (i+1)*width, height)) for i in range(3)]
    assert all(frame.tobytes() == frames[0].tobytes() for frame in frames[1:])
    pixels = np.array(frames[0])
    # Restore the game-reserved key to genuine transparent RGBA, leaving all subject pixels intact.
    key = (pixels[:, :, 0] >= 248) & (pixels[:, :, 1] <= 8) & (pixels[:, :, 2] >= 248)
    pixels[key] = 0
    source = out / 'source-rgba.png'
    Image.fromarray(pixels).save(source)
    native = out / 'portal-native.png'
    priority=('Keep the exact octagonal stone platform, colors and all existing transparent openings. '
              'Keep cutouts and slots transparent, without a gray background.' if resource_id==8342 else
              'This is only a flat pure-black cast-shadow mask with transparency. Preserve its exact '
              'silhouette, slanted projection and every cutout. Keep empty holes fully transparent. '
              'The foreground stays pure black; no stone, texture, light, color or background.')
    command = [sys.executable, str(PROJECT / 'qwen_rgba_sr.py'), 'infer',
               '--input', str(source), '--output', str(native), '--lora', str(LORA),
               '--strength', '1', '--seed', '2026', '--guided', '--redraw', '--native-alpha',
               '--long-edge', str(resource['width']), '--prompt',priority]
    plan = dict(resource_id=resource_id, original_source_sha256=sha(assets / entry['editable']),
                source_rgba_sha256=sha(source), source_size=[width, height],
                color_key_pixels_removed=int(key.sum()), lora_sha256=LORA_SHA,
                implementation_sha256=sha(PROJECT / 'qwen_rgba_sr.py'),
                selected_resource=resource, command=command, distinct_inferences=1,
                identical_source_frames=3, external_rgb_fitting=False, external_matting=False,
                source_mask_reapplied=False)
    previous = out / 'plan.json'
    if previous.exists() and json.loads(previous.read_text(encoding='utf-8')) != plan:
        raise ValueError('Inputs changed; use a new output directory')
    write_json(previous, plan)
    print(f'Direct source RGBA {width}x{height}; official CLI native alpha; one inference / three identical frames', flush=True)
    if args.plan_only:
        return
    completed = out / 'completion.json'
    if not native.exists():
        subprocess.run(command, check=True)
    elif not completed.exists():
        raise ValueError('Unverified native file exists; inspect it before resuming')
    else:
        assert sha(native) == json.loads(completed.read_text(encoding='utf-8'))['native_sha256']
    sys.path.insert(0, str(PROJECT))
    from rgba_sr import resize_rgba
    image = Image.open(native).convert('RGBA')
    target = resource['width'], resource['height']
    # Keep the existing runtime grid/anchor, including its small display-aspect correction.
    frame = resize_rgba(image, target)
    if resource_id==8344:
        alpha=frame.getchannel('A')
        frame=Image.new('RGBA',frame.size)
        frame.putalpha(alpha)  # Shadow RGB is black by definition; predicted Alpha is untouched.
    output = out / 'portal-runtime.png'
    frame.save(output)
    profile = dict(format='h1-mission-texture-profile', version=1, complete=True,
                   resources=[dict(id=resource_id, width=target[0], height=target[1],
                   columns=3, rows=1, tiles=['portal-runtime.png']*3)])
    write_json(out / 'profile.json', profile)
    write_json(completed, dict(complete=True, resource_id=resource_id, input_size=[width, height],
               native_size=list(image.size), runtime_size=list(target),
               native_sha256=sha(native), output_sha256=sha(output),
               model_native_alpha=True, source_mask_reapplied=False, external_matting=False,
               monochrome_shadow_rgb=resource_id==8344,
               runtime_resize='premultiplied RGBA display-aspect correction only', installed=False))
    print('Completed direct RGBA super-resolution with native predicted alpha', flush=True)


if __name__ == '__main__':
    main()
