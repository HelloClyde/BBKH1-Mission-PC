"""Repack editable accepted world-ground PNGs without ComfyUI or a GPU."""
import argparse
import json
from pathlib import Path
from mission_assets.ground_world_pack import pack_world_ground

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    result=pack_world_ground(args.source,args.out)
    if result is None:parser.error('No completed world-ground manifest')
    print(json.dumps(result))
