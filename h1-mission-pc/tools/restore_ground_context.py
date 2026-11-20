"""Restore missing city terrain using real map context, recorded spatial jobs and source colors."""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import shutil

from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.flux_surface import run_surface
from mission_assets.ground_context import map_cells, compose_ground, context_plan, context_image, clean_source_tile, match_ground_color, extract_ground
from mission_assets.hybrid_plan import atomic_png


def main():
    """Use a separate candidate and atomically replace only the selected unique terrain PNGs."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', type=Path, required=True)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--map', type=int, default=742)
    parser.add_argument('--prompt', type=Path, required=True)
    parser.add_argument('--comfy-input', type=Path)
    parser.add_argument('--plan-only', action='store_true')
    args = parser.parse_args()
    base, output = args.base.resolve(), args.out.resolve()
    if base == output or output.is_relative_to(base):
        parser.error('Use a separate candidate directory')
    if not (output/'profile.json').exists():
        shutil.copytree(base, output, copy_function=os.link)
    profile = json.loads((output/'profile.json').read_text(encoding='utf-8'))
    state = json.loads((output/'sources.json').read_text(encoding='utf-8'))
    original_state = json.loads((base/'sources.json').read_text(encoding='utf-8'))
    manifest = json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))
    entries = {entry['id']: entry for entry in manifest['entries']}
    raw = (args.assets/entries[args.map]['editable']).read_bytes()
    image_id = int.from_bytes(raw[2:4], 'little')
    resource = next(r for r in profile['resources'] if r['id'] == image_id)
    _, columns, rows, cells = map_cells(raw, len(resource['tiles']))
    atlas = Image.open(args.assets/entries[image_id]['editable']).convert('RGBA')
    targets = {Path(tile).stem for tile in resource['tiles'] if isinstance(tile, str)
               and original_state[Path(tile).stem]['method'] == 'SeedVR RGB + new BiRefNet alpha'}
    canvas = compose_ground(atlas, columns, rows, cells)
    plan = context_plan(cells, resource, targets, canvas.size)
    atomic_json(output/'ground-context-plan.json', dict(map_id=args.map, image_id=image_id, unique_frames=len(targets), contexts=plan))
    print(f'Context plan: {len(targets)} unique frames, {len(plan)} real map patches', flush=True)
    if args.plan_only:
        return
    if not args.comfy_input:
        parser.error('--comfy-input is required for actual refinement')
    report_path = output/'ground-context-completion.json'
    reports = json.loads(report_path.read_text(encoding='utf-8')) if report_path.exists() else {}
    prompt = args.prompt.read_text(encoding='utf-8')
    for index, context in enumerate(plan):
        pending = context['frames'].keys() - reports.keys()
        if not pending:
            continue
        source = context_image(canvas, context)
        job_folder = output/'ground-context-jobs'/f'map-{args.map:05d}-patch-{index:03d}'
        restored, job = run_surface(source, prompt, job_folder, args.comfy_input, denoise=.75, size=(1920,1024), initialize=True)
        corrected = match_ground_color(restored, source)
        atomic_png(corrected, job_folder/'color-matched.png')
        for key in sorted(pending):
            cell = context['frames'][key]
            original = clean_source_tile(atlas, cell['slot'])
            tile = extract_ground(corrected, original, cell, context, (resource['width'],resource['height']))
            path = output/'tiles'/(key+'.png')
            atomic_png(tile,path)
            method = 'FLUX.2 real map context + source-color match + fixed diamond geometry'
            record = dict(method=method,map_id=args.map,image_id=image_id,slot=cell['slot'],cell=cell,
                          context_index=index,prompt_id=job['prompt_id'],output_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                          alpha_source='analytic diamond geometry',source_mask_reapplied=False,
                          color_match='low-frequency Lab source palette',source_color_seam_border_pixels=10)
            reports[key]=record
            state[key]=dict(record,previous=original_state[key])
        atomic_json(report_path,reports)
        atomic_json(output/'sources.json',state)
        print(f'Ground contexts {index+1}/{len(plan)}: {len(reports)}/{len(targets)} frames',flush=True)
    if len(reports) != len(targets):
        raise ValueError('Terrain coverage incomplete')
    profile['counts']['methods']=dict(Counter(s['method'] for s in state.values()))
    profile['counts']['ground_context_unique_frames']=len(reports)
    profile['provenance']['ground_context_restoration']='ground-context-completion.json'
    atomic_json(output/'profile.json',profile)


if __name__=='__main__':
    main()
