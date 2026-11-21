"""Audit and restore every omitted original image while preserving accepted game artwork."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import struct
import time
from collections import Counter,defaultdict
import numpy as np
from PIL import Image
from mission_assets.actor_sequences import actor_layouts,restore_direction
from mission_assets.comfy_batch import IndependentBatchClient,atomic_json
from mission_assets.hybrid_plan import atomic_png
from mission_assets.omission_mattes import restore_shadow_clip,restore_dual_frame,matte_quality
from mission_assets.omission_stills import restore_still
from mission_assets.shadow_atlas import restore_shadow_atlas
from mission_assets.omission_portraits import restore_portrait
from mission_assets.omission_edges import border_streaks

BAD_METHODS={'original-shape-resampling','original-glow-preserved',
             'original-RGBA-fallback-rejected-matte','reviewed-native-RGBA-cache','accepted-rgba-candidate'}
NATIVE_EXEMPT={17:'Existing verified native C white/gold digits,not bitmap interpolation'}


def sha(path):
    """Fingerprint explicit source/metadata files, never traverse unrelated directories."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def plan_assets(assets,base,out):
    """Distinguish real model omissions from accepted Tile art and empty/native primitives."""
    manifest=json.loads((assets/'manifest.json').read_text());profile=json.loads((base/'profile.json').read_text())
    images={e['id']:e for e in manifest['entries'] if e['type']==1}
    resources={r['id']:r for r in profile['resources']};sources=json.loads((base/'sources.json').read_text())
    layouts=actor_layouts(assets);actors={r['image_id']:r for r in layouts};dimensions=defaultdict(list)
    for layout in layouts:
        dimensions[(layout['frame_width']*layout['columns'],layout['frame_height']*layout['rows'])].append(layout)
    shadows=defaultdict(list)
    for e in manifest['entries']:
        if e['type']==4:
            raw=(assets/e['editable']).read_bytes()
            if len(raw)>=12:
                body,shadow=struct.unpack_from('<2H',raw,8)
                if shadow in images:shadows[shadow].append(body)
    todo=[];kept=[];exempt=[]
    for rid,entry in images.items():
        if rid in NATIVE_EXEMPT:
            exempt.append(dict(id=rid,reason=NATIVE_EXEMPT[rid]));continue
        old=resources.get(rid);missing=old is None
        if old and rid in shadows and any(isinstance(t,str) and t.startswith('shadows/') for t in old['tiles']):
            needs=True
        else:
            needs=missing or any(isinstance(t,str) and sources.get(Path(t).stem,{}).get('method') in BAD_METHODS for t in (old or {}).get('tiles',[]))
        if not needs:
            kept.append(rid);continue
        meta=entry['image'];cc=meta['width']//meta['tile_width'];cr=meta['height']//meta['tile_height']
        size=[old['width'],old['height']] if old else [round(meta['tile_width']*2560/480),round(meta['tile_height']*1440/272)]
        with Image.open(assets/entry['editable']) as original:
            rgba=original.convert('RGBA');alpha=rgba.getchannel('A');box=alpha.getbbox()
            extrema=rgba.getextrema();solid=all(low==high for low,high in extrema)
            if not box or solid:
                kind='primitive';pigment=list(rgba.getpixel((0,0))) if solid else [0,0,0,0]
            else:
                values=np.asarray(rgba);visible=values[:,:,:3][values[:,:,3]>0]
                flat=bool(np.array_equal(visible.min(axis=0),visible.max(axis=0)))
                kind='actor' if rid in actors else 'shadow' if rid in shadows else 'matte' if flat else 'misc'
                pigment=None
        virtual=actors.get(rid)
        if virtual is None and (kind in ('shadow','matte') or 3000<=rid<4000):
            options=dimensions.get((meta['width'],meta['height']),[])
            if options:
                template=options[0]
                virtual=dict(template,image_id=rid,editable=entry['editable'],descriptor=None,
                             image_sha256=entry['editable_sha256'],shadow_id=0)
                if kind=='misc':kind='actor-alt'
        if virtual is None:
            virtual=dict(image_id=rid,editable=entry['editable'],frame_width=meta['tile_width'],
                frame_height=meta['tile_height'],columns=cc,rows=cr)
        record=dict(id=rid,kind=kind,missing_before=missing,source=entry['editable'],source_sha256=entry['editable_sha256'],
            logical=[meta['tile_width'],meta['tile_height']],columns=cc,rows=cr,size=size,virtual=virtual,
            full_target=[size[0]*cc,size[1]*cr],pigment=pigment,shadow_of=shadows.get(rid,[]))
        todo.append(record)
    result=dict(format='h1-full-asset-omission-plan',version=1,source_manifest_sha256=sha(assets/'manifest.json'),
        base_profile_sha256=sha(base/'profile.json'),original_images=len(images),profile_before=len(resources),
        render=[2560,1440],kept=kept,exempt=exempt,counts=dict(Counter(r['kind'] for r in todo)),resources=todo,
        note='Model completion is not acceptance; original assets and approved art remain untouched')
    atomic_json(out/'plan.json',result);return result


def original_direction(assets,record,direction):
    """Extract the runtime action grid, independently of original compression tile layout."""
    layout=record['virtual'];w,h=layout['frame_width'],layout['frame_height']
    if sha(assets/record['source'])!=record['source_sha256']:
        raise ValueError(f"Original PNG changed: {record['id']}")
    with Image.open(assets/record['source']) as atlas:
        return [atlas.crop((pose*w,direction*h,(pose+1)*w,(direction+1)*h)).convert('RGBA') for pose in range(layout['columns'])]


def frame_target(record):
    """Use uniform logical action dimensions; final compression grids are assembled separately."""
    layout=record['virtual'];return (round(record['full_target'][0]/layout['columns']),round(record['full_target'][1]/layout['rows']))


def shadow_resources(plan,assets,out,client,pilot,route='video'):
    """Process every omitted shadow direction, checkpointing after each accepted model job."""
    targets=[r for r in plan['resources'] if r['kind'] in ('shadow','matte')]
    priority={3002:0,3101:1,3782:2,1053:3,1008:4}
    targets.sort(key=lambda r:(priority.get(r['id'],5),r['virtual']['rows'],r['id']))
    reports=[]
    for n,record in enumerate(targets):
        resource=out/'shadow-results'/f"{record['id']:05d}";resource.mkdir(parents=True,exist_ok=True)
        directions=[]
        for direction in range(record['virtual']['rows']):
            folder=resource/f'direction-{direction}';result_path=folder/'result.json'
            if result_path.exists():
                previous=json.loads(result_path.read_text())
                if all((folder/p).exists() for p in previous['rgba']):
                    directions.append(previous);continue
                raise ValueError('Completed shadow candidate files disappeared')
            frames=original_direction(assets,record,direction)
            trial=None
            if route=='atlas':
                candidate,report=restore_shadow_atlas(frames,frame_target(record),out/'shadow-cache',client)
                acceptable=all(not q['source_nonempty'] or (q['candidate_nonempty'] and
                    q['iou']>=.90 and .90<=q['area_ratio']<=1.10) for q in report.get('quality',[]))
                if not acceptable:trial=report
            if route=='video' or trial is not None:
                candidate,report=restore_shadow_clip(frames,frame_target(record),out/'shadow-cache',client,
                    pilot if record['id']==3002 and direction==0 else None)
                if trial is not None:
                    report['rejected_atlas_trial']=trial
                    report['fallback_reason']='Atlas contour QA below IoU0.90 or area0.90..1.10;use temporal SeedVR'
            paths=[];folder.mkdir(exist_ok=True)
            for pose,image in enumerate(candidate):
                name=f'rgba/{pose:03d}.png';atomic_png(image,folder/name);paths.append(name)
            report.update(id=record['id'],direction=direction,rgba=paths,source_mask_reapplied=False,review_required=True)
            atomic_json(result_path,report);directions.append(report)
            print(f"SHADOW {n+1}/{len(targets)} id={record['id']} direction={direction+1}/{record['virtual']['rows']} job={report.get('prompt_id','empty')}",flush=True)
            atomic_json(out/'progress.json',dict(stage='shadows',resources_complete=n,directions_complete=sum(len(r['directions']) for r in reports)+len(directions),current=record['id'],total=len(targets),complete=False))
        reports.append(dict(id=record['id'],directions=directions))
        atomic_json(resource/'resource.json',dict(record=record,directions=directions,complete=True,review_required=True))
    expected=plan['counts'].get('shadow',0)+plan['counts'].get('matte',0)
    atomic_json(out/'shadows-completed.json',dict(resources=reports,complete=len(reports)==expected,
        selected_complete=True,expected_resources=expected,review_required=True))


def actor_resources(plan,assets,out,client):
    """Retain the established held-frame SeedVR/BiRefNet workflow for all missing actor sheets."""
    targets=[r for r in plan['resources'] if r['kind'] in ('actor','actor-alt')]
    from mission_assets.restoration_policy import load_policy
    policy=load_policy();backgrounds=policy.get('actor_background_rgb',{})
    reports=[]
    for n,record in enumerate(targets):
        directions=[]
        background=backgrounds.get(str(record['id']))
        existing=out/'actor-results'/f"{record['id']:05d}/direction-0/identity.json"
        # Resuming a recorded neutral batch must not silently mix input backgrounds.
        if existing.exists():background=json.loads(existing.read_text()).get('background_rgb')
        for direction in range(record['virtual']['rows']):
            selected_background=policy.get('actor_direction_background_rgb',{}).get(str(record['id']),{}).get(str(direction),background)
            recorded=out/'actor-results'/f"{record['id']:05d}/direction-{direction}/identity.json"
            if recorded.exists():selected_background=json.loads(recorded.read_text()).get('background_rgb')
            report=restore_direction(assets,out/'actor-results',record['virtual'],direction,(2560,1440),client,4,
                                     background_rgb=selected_background)
            directions.append(report)
            print(f"ACTOR {n+1}/{len(targets)} id={record['id']} direction={direction+1}/{record['virtual']['rows']} job={report['seed_prompt_id']}",flush=True)
            atomic_json(out/'progress.json',dict(stage='actors',resources_complete=n,current=record['id'],direction=direction+1,total=len(targets),complete=False))
        resource=out/'actor-results'/f"{record['id']:05d}"
        atomic_json(resource/'resource.json',dict(record=record,directions=directions,complete=True,review_required=True));reports.append(record['id'])
    expected=plan['counts'].get('actor',0)+plan['counts'].get('actor-alt',0)
    atomic_json(out/'actors-completed.json',dict(resources=reports,complete=len(reports)==expected,
        selected_complete=True,expected_resources=expected,review_required=True))


def still_resources(plan,assets,out,client):
    """Record every missing effect/text still without replacing its original lettering."""
    targets=[r for r in plan['resources'] if r['kind'] in ('misc','primitive')]
    targets.sort(key=lambda r:(0 if r['id']==64 else 1 if 9000<=r['id']<9700 else 2,r['id']))
    reports=[]
    for n,record in enumerate(targets):
        folder=out/'still-results'/f"{record['id']:05d}"
        result_path=folder/'resource.json'
        if result_path.exists():
            previous=json.loads(result_path.read_text())
            if previous['record']!=record:raise ValueError('Still candidate source identity changed')
            if any(sha(folder/p)!=previous['sha256'][p] for p in previous['rgba']):
                raise ValueError('Completed still candidate changed')
            reports.append(record['id']);continue
        paths=[];restorations=[];folder.mkdir(parents=True,exist_ok=True)
        for direction in range(record['virtual']['rows']):
            for pose,source in enumerate(original_direction(assets,record,direction)):
                if record['kind']=='primitive':
                    candidate=Image.new('RGBA',frame_target(record),tuple(record['pigment']))
                    report=dict(method='exact empty/solid primitive',model=False)
                elif 3000<=record['id']<4000:
                    candidate,report=restore_portrait(source,frame_target(record),out/'still-cache',client)
                else:
                    candidate,report=restore_still(source,frame_target(record),out/'still-cache',client)
                    flags=border_streaks(source,candidate)
                    if flags:
                        rejected=report
                        candidate,report=restore_still(source,frame_target(record),out/'still-cache',client,external_padding=16)
                        report['rejected_border_trial']=rejected;report['previous_border_flags']=flags
                report['border_streaks_after']=border_streaks(source,candidate)
                name=f'rgba/{direction:03d}-{pose:03d}.png'
                atomic_png(candidate,folder/name);paths.append(name);restorations.append(report)
        atomic_json(result_path,dict(record=record,rgba=paths,restorations=restorations,
            sha256={p:sha(folder/p) for p in paths},complete=True,review_required=True))
        reports.append(record['id'])
        atomic_json(out/'progress.json',dict(stage='stills',resources_complete=len(reports),
            current=record['id'],total=len(targets),complete=False))
        print(f"STILL {n+1}/{len(targets)} id={record['id']}",flush=True)
    expected=plan['counts'].get('misc',0)+plan['counts'].get('primitive',0)
    atomic_json(out/'stills-completed.json',dict(resources=reports,complete=len(reports)==expected,
        selected_complete=True,expected_resources=expected,review_required=True))


def main():
    """Keep the full omission ledger and durable model records in one independent work directory."""
    parser=argparse.ArgumentParser(description=__doc__)
    for key in ['assets','base','out']:parser.add_argument('--'+key,type=Path,required=True)
    parser.add_argument('--comfy-input',type=Path);parser.add_argument('--pilot-shadow-job',type=Path)
    parser.add_argument('--phase',choices=['plan','shadows','actors','stills','all'],default='plan')
    parser.add_argument('--shadow-route',choices=['video','atlas'],default='video',
                        help='Flat matte route;validated atlas candidates fall back to video when contour QA fails')
    parser.add_argument('--resources',type=int,nargs='+',help='Run a selected pilot subset without changing the complete plan')
    parser.add_argument('--share-own-queue',action='store_true',help='Queue behind other recorded H1 restoration workers without waiting for the whole queue to empty')
    args=parser.parse_args();assets=args.assets.resolve();base=args.base.resolve();out=args.out.resolve()
    if out.is_relative_to(assets) or out.is_relative_to(base):parser.error('Use an independent work directory')
    out.mkdir(parents=True,exist_ok=True)
    plan=json.loads((out/'plan.json').read_text()) if (out/'plan.json').exists() else plan_assets(assets,base,out)
    if sha(assets/'manifest.json')!=plan['source_manifest_sha256']:raise ValueError('Original source manifest changed')
    if sha(base/'profile.json')!=plan['base_profile_sha256']:raise ValueError('Accepted base profile changed')
    print(json.dumps({'original_images':plan['original_images'],'counts':plan['counts'],'exempt':plan['exempt']}),flush=True)
    if args.phase=='plan':return
    if not args.comfy_input:parser.error('Model phases require --comfy-input')
    if args.resources:
        if set(args.resources)-{r['id'] for r in plan['resources']}:parser.error('Selected resource is not an omission')
        plan=dict(plan,resources=[r for r in plan['resources'] if r['id'] in args.resources])
    client=IndependentBatchClient(args.comfy_input)
    client.allow_own_queue=args.share_own_queue
    if args.phase in ('shadows','all'):shadow_resources(plan,assets,out,client,args.pilot_shadow_job,args.shadow_route)
    if args.phase in ('stills','all'):still_resources(plan,assets,out,client)
    if args.phase in ('actors','all'):actor_resources(plan,assets,out,client)


if __name__=='__main__':main()
