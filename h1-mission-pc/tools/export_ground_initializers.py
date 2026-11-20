"""Save the faithful CNN structure references of recorded terrain patches without diffusion."""
import argparse
import json
from pathlib import Path
from PIL import Image

from mission_assets.flux_surface import run_surface
from mission_assets.ground_context import map_cells,compose_ground,context_image


def main():
    """Use the identical source crop and CNN stage of each recorded spatial job."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,required=True)
    parser.add_argument('--plan',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--comfy-input',type=Path,required=True)
    args=parser.parse_args()
    plan=json.loads(args.plan.read_text(encoding='utf-8'))
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    atlas=Image.open(args.assets/entries[plan['image_id']]['editable']).convert('RGBA')
    raw=(args.assets/entries[plan['map_id']]['editable']).read_bytes()
    _,cols,rows,cells=map_cells(raw,(atlas.width//64)*(atlas.height//32))
    canvas=compose_ground(atlas,cols,rows,cells)
    for i,context in enumerate(plan['contexts']):
        folder=args.out/f'initializer-{i:03d}'
        run_surface(context_image(canvas,context),'',folder,args.comfy_input,denoise=.75,
                    size=(1920,1024),initialize=True,initializer_only=True,allow_owned_queue=True)
        print(f'Initializer {i+1}/{len(plan["contexts"])}',flush=True)


if __name__=='__main__':main()
