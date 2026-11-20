"""Add only missing real-map contexts needed for a complete, consistently treated terrain family."""
import argparse
import json
from pathlib import Path
from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.flux_surface import run_surface
from mission_assets.ground_context import map_cells,context_plan,compose_ground,context_image


def main():
    """Preserve all recorded context IDs and add jobs only for uncovered original terrain keys."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--jobs',type=Path,required=True)
    parser.add_argument('--initializers',type=Path,required=True)
    parser.add_argument('--prompt',type=Path,required=True)
    parser.add_argument('--comfy-input',type=Path,required=True)
    args=parser.parse_args()
    path=args.jobs/'ground-context-plan.json';plan=json.loads(path.read_text(encoding='utf-8'))
    profile=json.loads((args.base/'profile.json').read_text(encoding='utf-8'))
    state=json.loads((args.base/'sources.json').read_text(encoding='utf-8'))
    resource=next(r for r in profile['resources'] if r['id']==plan['image_id'])
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    raw=(args.assets/entries[plan['map_id']]['editable']).read_bytes()
    _,cols,rows,cells=map_cells(raw,len(resource['tiles']))
    targets={Path(tile).stem for tile in resource['tiles'] if isinstance(tile,str)
             and state[Path(tile).stem]['method'] in ('SeedVR RGB + new BiRefNet alpha','SeedVR-original-ground-held')}
    covered=set()
    for context in plan['contexts']:
        for cell in cells:
            if (context['x']+8<=cell['x'] and cell['x']+64<=context['x']+context['width']-8 and
                context['y']+8<=cell['y'] and cell['y']+32<=context['y']+context['height']-8):
                tile=resource['tiles'][cell['slot']]
                if isinstance(tile,str):covered.add(Path(tile).stem)
    missing=targets-covered
    if missing:
        extra=context_plan(cells,resource,missing,(cols*32+32,rows*8+32))
        plan['contexts'].extend(extra)
        plan['unique_frames']=len(targets)
        plan['consistent_family_coverage']=True
        atomic_json(path,plan)
        print(f'Added {len(extra)} contexts for {len(missing)} uncovered terrain keys',flush=True)
    atlas=Image.open(args.assets/entries[plan['image_id']]['editable']).convert('RGBA')
    canvas=compose_ground(atlas,cols,rows,cells);prompt=args.prompt.read_text(encoding='utf-8')
    for index,context in enumerate(plan['contexts']):
        folder=args.jobs/'ground-context-jobs'/f"map-{plan['map_id']:05d}-patch-{index:03d}"
        init=args.initializers/f'initializer-{index:03d}'
        if (folder/'rgb.png').exists() and (init/'rgb.png').exists():continue
        source=context_image(canvas,context)
        run_surface(source,prompt,folder,args.comfy_input,denoise=.75,size=(1920,1024),initialize=True,allow_owned_queue=True)
        run_surface(source,'',init,args.comfy_input,denoise=.75,size=(1920,1024),initialize=True,
                    initializer_only=True,allow_owned_queue=True)
        print(f'Complete family context {index+1}/{len(plan["contexts"])}',flush=True)


if __name__=='__main__':main()
