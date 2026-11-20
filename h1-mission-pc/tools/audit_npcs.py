"""Report complete NPC coverage so a protagonist-only profile cannot pass as a complete NPC pack."""

import argparse
from pathlib import Path

from mission_assets.comfy_batch import atomic_json
from mission_assets.npc_catalog import inventory,coverage


def main():
    """Save source inventory and require full editable/native coverage when --check is selected."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,default=Path(__file__).resolve().parents[2]/'assets/mission')
    parser.add_argument('--profile',type=Path,required=True)
    parser.add_argument('--runtime',type=Path,help='Runtime data directory containing textures/')
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args()
    catalog=inventory(args.assets)
    result=coverage(catalog,args.profile,args.runtime)
    atomic_json(args.out,dict(inventory=catalog,coverage=result))
    print(f"NPC atlases {result['ready']}/{result['npc_atlases']}; original direction sheets {catalog['npc_directions']}; pose slots {catalog['npc_pose_slots']}")
    if args.check and result['missing_or_invalid']:
        parser.exit(1,'Missing or invalid NPC atlases: '+str(result['missing_or_invalid'])+'\n')


if __name__=='__main__':
    main()
