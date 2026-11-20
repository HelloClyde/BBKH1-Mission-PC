"""Restore every reviewed tree resource with recorded spatial FLUX.2 Tile and fresh alpha."""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import time
import requests
import numpy as np
from PIL import Image
from mission_assets.comfy_batch import atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.restoration_policy import load_policy


def original_rgba(path):
    """Normalize legacy magenta, including RGB565 and the source's near-key 252/17/251."""
    with Image.open(path) as image:a=np.array(image.convert('RGBA'))
    key=(a[:,:,0]>=240)&(a[:,:,1]<32)&(a[:,:,2]>=240)
    a[key]=0
    return Image.fromarray(a)


def tree_layout(original,physical):
    """Crop original content without changing its logical anchor; pad small inference tiles only."""
    box=original.getchannel('A').getbbox()
    if box is None:raise ValueError('Empty tree')
    x0,y0,x1,y1=box;box=(max(0,x0-2),max(0,y0-2),min(original.width,x1+2),min(original.height,y1+2))
    sx,sy=physical[0]/original.width,physical[1]/original.height
    placement=[round(box[0]*sx),round(box[1]*sy),round(box[2]*sx),round(box[3]*sy)]
    width,height=placement[2]-placement[0],placement[3]-placement[1]
    model=[max(1024,width),max(1024,height)];offset=[(model[0]-width)//2,(model[1]-height)//2]
    return dict(source_box=list(box),placement=placement,content_size=[width,height],model_size=model,model_offset=offset)


def tree_graph(template,reference,layout,prompt,prefix,background):
    """Reuse the approved real 1024/128 Tile graph, not merely tiled VAE decoding."""
    graph=copy.deepcopy(template);graph['2']['inputs']['image']=reference
    graph['6']['inputs']['text']=prompt
    graph['7']['inputs'].update(width=layout['content_size'][0],height=layout['content_size'][1])
    bg=[background]*3 if isinstance(background,int) else background
    graph['32']={'class_type':'EmptyImage','inputs':{'width':layout['model_size'][0],'height':layout['model_size'][1],'batch_size':1,'color':(bg[0]<<16)|(bg[1]<<8)|bg[2]}}
    graph['33']={'class_type':'ImageCompositeMasked','inputs':{'destination':['32',0],'source':['7',0],'x':layout['model_offset'][0],'y':layout['model_offset'][1],'resize_source':False}}
    graph['8']['inputs']['image']=['33',0]
    graph['18']['inputs'].update(final_width=layout['model_size'][0],final_height=layout['model_size'][1])
    graph['5']['inputs']['filename_prefix']=prefix
    return graph


def run_recorded(graph,folder,url):
    """Persist one submitted ID and reuse matching recorded RGB; never retry a failed model blindly."""
    folder=Path(folder);record_path=folder/'tile-job.json';output=folder/'tile-rgb.png';session=requests.Session()
    if record_path.exists():
        record=json.loads(record_path.read_text(encoding='utf-8'))
        if record['workflow']!=graph:raise ValueError('Tree workflow changed; use a new candidate directory')
        if record.get('status')=='complete' and output.exists():
            if hashlib.sha256(output.read_bytes()).hexdigest()!=record['output_sha256']:raise ValueError('Recorded tree RGB changed')
            return record
    else:
        while True:
            q=session.get(url+'/queue',timeout=45);q.raise_for_status();q=q.json()
            if not q.get('queue_running') and not q.get('queue_pending'):break
            time.sleep(30)
        reply=session.post(url+'/prompt',json={'prompt':graph,'client_id':'h1-tree-family-'+folder.name},timeout=45);reply.raise_for_status()
        record=dict(prompt_id=reply.json()['prompt_id'],workflow=graph,submitted=time.time(),status='submitted')
        atomic_json(record_path,record);print('Submitted',folder.name,record['prompt_id'],flush=True)
    while True:
        try:
            reply=session.get(url+'/history/'+record['prompt_id'],timeout=45);reply.raise_for_status();history=reply.json().get(record['prompt_id'])
        except requests.Timeout:
            history=None
        if history:
            if not history.get('status',{}).get('completed'):
                record.update(status='failed',server_status=history.get('status'));atomic_json(record_path,record)
                raise RuntimeError('Tree job failed; inspect recorded ID')
            break
        if time.time()-record['submitted']>7200:raise TimeoutError('Tree still running: resume the same recorded job')
        time.sleep(30)
    files=history['outputs']['5']['images']
    if len(files)!=1:raise ValueError('Expected one spatially merged tree')
    payload=session.get(url+'/view',params=files[0],timeout=120);payload.raise_for_status();output.write_bytes(payload.content)
    record.update(status='complete',seconds=round(time.time()-record['submitted'],3),output_sha256=hashlib.sha256(payload.content).hexdigest())
    atomic_json(record_path,record);return record


def main():
    """Generate independent tree candidates; preserve approved trees and keep the installed game intact."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','base','out','comfy-input']:parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--resource',type=int,action='append');parser.add_argument('--url',default='http://127.0.0.1:8188')
    args=parser.parse_args();base=args.base.resolve();out=args.out.resolve();policy=load_policy()
    if out==base or out.is_relative_to(base):parser.error('Use independent candidates')
    resources={r['id']:r for r in json.loads((base/'profile.json').read_text(encoding='utf-8'))['resources']}
    entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    template=json.loads((base/'tree-jobs/01007/workflow.api.json').read_text(encoding='utf-8'))
    if (template['8']['inputs']['tile_width']!=policy['tree_tile_size'] or
        template['8']['inputs']['overlap']!=policy['tree_overlap'] or
        template['14']['inputs']['steps']!=policy['tree_steps']):
        raise ValueError('Policy differs from the approved Tile template; validate a new workflow before switching it')
    prompt_path=Path(__file__).resolve().parents[2]/'workflows/mission-tree-color-preserving.prompt.txt'
    standard=prompt_path.read_text(encoding='utf-8');targets=args.resource or [int(r) for r in policy['trees']]
    out.mkdir(parents=True,exist_ok=True)
    plans=json.loads((out/'rgb-completion.json').read_text(encoding='utf-8')) if (out/'rgb-completion.json').exists() else {}
    for rid in targets:
        if str(rid) not in policy['trees']:parser.error('Non-tree assets default to SeedVR; use their SeedVR tool')
        if rid in policy['preserve_existing_tree_resources'] or str(rid) in policy['geometry_color_variant_reuse']:
            print('Reuse accepted Tile',rid,flush=True);continue
        r=resources[rid];original=original_rgba(args.assets/entries[rid]['editable'])
        layout=tree_layout(original,(r['width'],r['height']));kind=policy['trees'][str(rid)]
        background=[48,80,144] if kind.startswith('snow') else 255
        bg=[background]*3 if isinstance(background,int) else background
        crop=original.crop(layout['source_box']);rgb=Image.new('RGBA',crop.size,(*bg,255));rgb.alpha_composite(crop);rgb=rgb.convert('RGB')
        folder=out/'tree-family-jobs'/f'{rid:05d}';folder.mkdir(parents=True,exist_ok=True)
        atomic_png(original,folder/'original.png');atomic_png(rgb,folder/'input.png')
        digest=hashlib.sha256((folder/'input.png').read_bytes()).hexdigest();reference='h1_tree_family/'+digest+'.png'
        upload=args.comfy_input/reference;upload.parent.mkdir(parents=True,exist_ok=True)
        if not upload.exists():upload.write_bytes((folder/'input.png').read_bytes())
        prompt=standard
        if kind not in ('green','green_palm'):
            prompt=prompt.replace('Preserve the exact green palette shown in the leaves. Do not replace it with muted olive, khaki, autumn gold or pale desaturated yellow.',
                'Preserve exactly the foliage, blossom, snow and wood colours in this reference. Never turn autumn foliage green, snow yellow, or blossoms into green leaves.')
        if background!=255:prompt=prompt.replace('pure white background','uniform flat blue background RGB48,80,144').replace('white gaps','blue background gaps').replace('white background area','blue background area').replace('flat pure white','flat blue RGB48,80,144')
        if kind=='snow_conifer':
            prompt=prompt.replace('crisp clean leaf contours, subtle natural veins and leaf texture','individual thin pine/fir needles and fine needle clusters')
            prompt+=' This is a snow-covered conifer. Preserve its needle-like foliage and original branch tiers. Absolutely no broad leaves, maple leaves or deciduous foliage. Keep snow on the existing needle clusters; do not add or remove snow.'
        if kind in ('snow_broad','snow_deciduous'):
            prompt=prompt.replace('crisp clean leaf contours, subtle natural veins and leaf texture',
                'crisp contours of the existing white snow and frost, fine snow crystals and existing branch texture')
            prompt='This exact game sprite depicts deep winter: thick WHITE POWDER SNOW and WHITE RIME completely cover the original canopy and branches. Snow is the dominant visible surface. Reconstruct fine snow grains and ice crystals, not flowers or exposed green leaves. Preserve the reference snow coverage, branch positions, rocks and any other original objects. '+prompt
            prompt+=' Preserve all existing thick white snow and frost coverage exactly. This is winter, not flowers. Do not expose new green leaves, melt or remove snow, add flowers, or replace snowy bare twigs with conifer foliage. Preserve the original rocks and other objects in this exact sprite.'
        if kind in ('green_palm','dry_palm'):
            prompt=prompt.replace('crisp clean leaf contours, subtle natural veins and leaf texture','thin elongated palm leaflets and existing palm fronds')
            prompt+=' Preserve palm frond anatomy and long narrow leaflets. Do not turn these into round broad leaves.'
        if kind=='blossom':prompt+=' Keep the original small pink blossom clusters, petal scale and blossom colour. Do not replace flowers with green leaves.'
        if kind in ('bare','snow_bare'):
            prompt=prompt.replace('crisp clean leaf contours, subtle natural veins and leaf texture, small twig edges and readable bark grain',
                'sharp bare branch contours, exact existing branch junctions, small twig edges and readable bark grain')
            prompt+=' This is a bare tree or woody shrub. Keep all bare branches; do not add leaves, blossoms or foliage.'
        if rid in (8036,8272):
            prompt+=' This exact original sprite also contains rocks. Keep every rock, its silhouette and relative position; restore fine stone grain and bark without making rocks into branches or adding foliage.'
        if rid==8272:
            prompt=prompt.replace('reference game tree','reference rock-and-twig sprite').replace(
                'This is a bare tree or woody shrub.','This is a cluster of rocks with small existing dry twigs near the bottom-right.')
            prompt='Retouch this exact cluster of rocks and small dry twigs. Preserve the completely empty upper-left background. Do not grow any new tree or upright branches in that empty area. '+prompt
        if rid==8223:
            prompt='Preserve this single continuous horizontally spreading snow-covered canopy above its original pot and rocks. Do not add a separate upright tree in the upper-left opening. '+prompt
        graph=tree_graph(template,reference,layout,prompt,'h1_tree_family/'+str(rid),background)
        if rid in policy['composite_source_latent_resources']:
            graph['34']={'class_type':'SplitSigmasDenoise','inputs':{'sigmas':['14',0],'denoise':policy['composite_source_denoise']}}
            graph['16']['inputs']['sigmas']=['34',1]
            graph['16']['inputs']['latent_image']=['9',0]
        atomic_json(folder/'geometry.json',dict(resource_id=rid,kind=kind,background=background,physical=[r['width'],r['height']],**layout))
        record=run_recorded(graph,folder,args.url);plans[str(rid)]=dict(prompt_id=record['prompt_id'],rgb_sha256=record['output_sha256'],**layout)
        atomic_json(out/'rgb-completion.json',plans);print('Tile RGB ready',rid,flush=True)


if __name__=='__main__':main()
