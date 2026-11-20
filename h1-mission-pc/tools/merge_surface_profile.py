"""Assemble validated terrain and UI candidates while retaining existing actors, trees and menus."""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import shutil
import uuid

from mission_assets.comfy_batch import atomic_json


def digest(path):
    """Fingerprint only the explicit changed or protected artifact."""
    h=hashlib.sha256()
    with Path(path).open('rb') as stream:
        while block:=stream.read(1024*1024):h.update(block)
    return h.hexdigest()


def copy_immutable(source,destination):
    """Use same-volume immutable hardlinks or a checked copy; replace rather than mutate old links."""
    source,destination=Path(source),Path(destination)
    destination.parent.mkdir(parents=True,exist_ok=True)
    if destination.exists() and source.samefile(destination):return str(destination)
    temp=destination.with_name(destination.name+'.'+uuid.uuid4().hex+'.tmp')
    try:
        try:os.link(source,temp)
        except OSError:
            shutil.copy2(source,temp)
            if digest(temp)!=digest(source):raise ValueError('Copy digest mismatch')
        if temp.stat().st_size!=source.stat().st_size:raise ValueError('Copy length mismatch')
        temp.replace(destination)
    finally:
        temp.unlink(missing_ok=True)
    return str(destination)


def main():
    """Require complete families and retain all original resource grids and unrelated artwork."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base',type=Path,required=True)
    parser.add_argument('--ground',type=Path,required=True)
    parser.add_argument('--ui',type=Path,required=True)
    parser.add_argument('--ground-jobs',type=Path,required=True)
    parser.add_argument('--initializers',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    base,ground,ui,output=[p.resolve() for p in [args.base,args.ground,args.ui,args.out]]
    if output in [base,ground,ui] or output.is_relative_to(base):parser.error('Use an independent output directory')
    ground_report=json.loads((ground/'ground-family-completion.json').read_text(encoding='utf-8'))
    ui_report=json.loads((ui/'ui-art-completion.json').read_text(encoding='utf-8'))
    if not ground_report['complete'] or ground_report['unique_frames']!=450 or len(ui_report)!=21:
        raise ValueError('Expected all450 city terrain frames and all21 UI frames')
    if not (output/'profile.json').exists():shutil.copytree(ground,output,copy_function=copy_immutable)
    profile=json.loads((ground/'profile.json').read_text(encoding='utf-8'))
    original_profile=json.loads((base/'profile.json').read_text(encoding='utf-8'))
    state=json.loads((ground/'sources.json').read_text(encoding='utf-8'))
    ui_state=json.loads((ui/'sources.json').read_text(encoding='utf-8'))
    for key,record in ui_report.items():
        path=ui/'tiles'/(key+'.png')
        if digest(path)!=record['output_sha256']:raise ValueError('UI candidate changed: '+key)
        copy_immutable(path,output/'tiles'/(key+'.png'));state[key]=ui_state[key]
    for key,record in ground_report['frames'].items():
        if digest(output/'tiles'/(key+'.png'))!=record['output_sha256']:raise ValueError('Ground candidate changed: '+key)
    for name,source in [('ground-context-jobs',args.ground_jobs/'ground-context-jobs'),
                        ('ground-init-jobs',args.initializers),('ui-art-jobs',ui/'ui-art-jobs')]:
        shutil.copytree(source,output/name,dirs_exist_ok=True,copy_function=copy_immutable,
                        ignore=shutil.ignore_patterns('*.tmp','*.log','*.bmp','__pycache__','ui-00061'))
    for name,source in [('ground-context-plan.json',args.ground_jobs/'ground-context-plan.json'),
                        ('ground-family-completion.json',ground/'ground-family-completion.json'),
                        ('ui-art-completion.json',ui/'ui-art-completion.json')]:copy_immutable(source,output/name)
    if (ui/'ui-rejected-trials.json').exists():copy_immutable(ui/'ui-rejected-trials.json',output/'ui-rejected-trials.json')
    changed=set(ground_report['frames'])|ui_report.keys()
    affected=[];aliases=0
    for resource in profile['resources']:
        used=[t for t in resource['tiles'] if isinstance(t,str) and Path(t).stem in changed]
        if used:affected.append(resource['id']);aliases+=len(used)
    original_resources={r['id']:r for r in original_profile['resources']}
    for resource in profile['resources']:
        if resource!=original_resources[resource['id']]:raise ValueError('Logical/physical resource grid changed')
    protected={}
    for rid in [28,29,1007,1036]:
        path=Path(original_resources[rid]['tiles'][0]);expected=digest(base/path)
        if digest(output/path)!=expected:raise ValueError('Previously accepted artwork changed')
        protected[str(rid)]=dict(path=path.as_posix(),sha256=expected)
    water_key='37df89fd6058008faf4ff03619d2cf84f9019d760324ad56d67ae0f8ff4c59ba'
    path=Path('tiles')/(water_key+'.png');expected=digest(base/path)
    if digest(output/path)!=expected:raise ValueError('Accepted water changed')
    protected['water']=dict(path=path.as_posix(),sha256=expected)
    profile['complete']=True
    profile['counts']['methods']=dict(Counter(v['method'] for v in state.values()))
    profile['counts']['ground_context_unique_frames']=450
    profile['counts']['ui_refined_unique_frames']=21
    profile['provenance'].update(ground_context_restoration='ground-family-completion.json',
                                 ui_art_restoration='ui-art-completion.json',surface_completion='surface-completion.json')
    completion=dict(format='h1-surface-completion',complete=True,ground_unique_frames=450,ui_unique_frames=21,
                    changed_unique_frames=len(changed),affected_resource_ids=sorted(affected),resource_slot_aliases=aliases,
                    baseline_profile_sha256=digest(base/'profile.json'),protected_masters=protected,
                    source_grids_unchanged=True,scope='Complete city741 terrain family and previously resampled21 UI frames; source-sharing aliases included')
    atomic_json(output/'sources.json',state);atomic_json(output/'profile.json',profile)
    atomic_json(output/'surface-completion.json',completion)
    print(json.dumps(completion),flush=True)


if __name__=='__main__':main()
