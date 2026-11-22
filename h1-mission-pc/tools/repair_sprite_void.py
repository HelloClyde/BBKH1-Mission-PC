"""Repair an explicitly reviewed internal opening from the existing SeedVR RGB."""
import argparse
from pathlib import Path
from PIL import Image
from mission_assets.void_mattes import recover_background_void
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_pack import digest


def main():
    """Create a separate candidate and provenance; never overwrite accepted masters."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['rgb','rgba','out']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--seed',type=int,nargs=2,required=True)
    parser.add_argument('--region',type=int,nargs=4,required=True)
    parser.add_argument('--background',type=int,nargs=3,default=[127,127,127])
    parser.add_argument('--threshold',type=int,default=12)
    parser.add_argument('--edge-radius',type=int,default=3)
    parser.add_argument('--rgb-origin',type=int,nargs=2,default=[0,0])
    args=parser.parse_args()
    if args.out.exists():parser.error('Use a new candidate output')
    with Image.open(args.rgba) as image:rgba=image.convert('RGBA')
    with Image.open(args.rgb) as image:
        x,y=args.rgb_origin
        if x<0 or y<0 or x+rgba.width>image.width or y+rgba.height>image.height:parser.error('RGB crop exceeds the model output')
        rgb=image.convert('RGB').crop((x,y,x+rgba.width,y+rgba.height))
    result,report=recover_background_void(rgb,rgba,args.seed,args.region,args.background,args.threshold,args.edge_radius)
    atomic_png(result,args.out)
    atomic_json(args.out.with_suffix('.json'),dict(report,input_rgb_sha256=digest(args.rgb),input_rgba_sha256=digest(args.rgba),
        rgb_origin=args.rgb_origin,output_sha256=digest(args.out),review_required=True))
    print(report)


if __name__=='__main__':main()
