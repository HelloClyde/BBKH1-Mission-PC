"""Reproduce recorded SeedVR samples from the existing real-map context inputs."""
import argparse
import hashlib
import json
from pathlib import Path
from PIL import Image
from mission_assets.comfy_batch import IndependentBatchClient


def main():
    """Restore independent source contexts without touching existing master tiles or the game."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['base','out','comfy-input']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--context',type=int,action='append',help='Defaults to the accepted grass context28')
    args=parser.parse_args();base=args.base.resolve();out=args.out.resolve()
    if out.is_relative_to(base):parser.error('Use an independent review directory')
    plan=json.loads((base/'ground-context-plan.json').read_text(encoding='utf-8'))
    client=IndependentBatchClient(args.comfy_input)
    for index in args.context or [28]:
        if not 0<=index<len(plan['contexts']):parser.error('Unknown context index')
        folder=out/'terrain-jobs'/f'context-{index:03d}';folder.mkdir(parents=True,exist_ok=True)
        source=base/'ground-context-jobs'/f"map-{plan['map_id']:05d}-patch-{index:03d}"/'input.png'
        if (folder/'rgb.png').exists():
            job=json.loads((folder/'job.json').read_text(encoding='utf-8'))
            if hashlib.sha256((folder/'rgb.png').read_bytes()).hexdigest()!=job['output_sha256'][0]:raise ValueError('Cached RGB changed')
            print('Reused context',index,job['prompt_id'],flush=True);continue
        with Image.open(source) as original:image=original.convert('RGB')
        image.save(folder/'input.png')
        results,job=client.run('seedvr',[image],(1920,1024),folder/'job.json',steps=1)
        (folder/'rgb.png').write_bytes(results[0]);print('Completed context',index,job['prompt_id'],flush=True)


if __name__=='__main__':main()
