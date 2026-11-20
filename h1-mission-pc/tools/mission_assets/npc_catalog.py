"""Audit every NPC idle/walk family and its script references against editable and runtime assets."""

import hashlib
import json
from pathlib import Path
import struct

from PIL import Image

from .actor_sequences import actor_layouts


NPC_OPERANDS = struct.Struct('<HBhhBBHHHBBH')
TEXTURE_HEADER = struct.Struct('<4s7I')


def script_npc_references(assets, manifest, layouts):
    """Conservatively identify opcode 10 name/descriptor operands, validating the complete record.

    This is a static reference scan, not a claim that every storyline has executed.
    NPC idle/walk families are also included independently so unused visual variants
    cannot disappear from coverage merely because their descriptor is chosen indirectly.
    """
    descriptors = {layout['descriptor']:layout for layout in layouts}
    references = []
    for entry in manifest['entries']:
        if entry['type'] != 2:
            continue
        data = (assets / entry['editable']).read_bytes()
        for offset in range(len(data)):
            if data[offset] != 10:
                continue
            end = data.find(b'\0',offset+1,min(len(data),offset+14))
            if end < 0 or end+1+NPC_OPERANDS.size > len(data):
                continue
            try:
                name = data[offset+1:end].decode('gbk')
                values = NPC_OPERANDS.unpack_from(data,end+1)
            except (UnicodeError,struct.error):
                continue
            descriptor,action,x,y,direction = values[:5]
            if descriptor not in descriptors or action > 8 or direction > 7 or not 0<=x<1000 or not 0<=y<1000:
                continue
            references.append(dict(script_id=entry['id'],offset=offset,name=name,
                descriptor=descriptor,image_id=descriptors[descriptor]['image_id'],
                action=action,column=x,row=y,direction=direction))
    return references


def inventory(assets):
    """Include all 3/11-pose NPC families plus any other actor referenced by NPC spawn commands."""
    assets = Path(assets)
    raw = (assets/'manifest.json').read_bytes()
    manifest = json.loads(raw)
    layouts = actor_layouts(assets)
    references = script_npc_references(assets,manifest,layouts)
    referenced = {reference['image_id'] for reference in references}
    selected = [layout for layout in layouts if layout['columns'] in (3,11) or layout['image_id'] in referenced]
    return dict(format='h1-npc-inventory',version=1,source_manifest_sha256=hashlib.sha256(raw).hexdigest(),
                all_actor_atlases=len(layouts),npc_layouts=selected,references=references,
                npc_atlases=len(selected),npc_directions=sum(x['rows'] for x in selected),
                npc_pose_slots=sum(x['rows']*x['columns'] for x in selected),
                indirect_or_unused_variants=sorted(x['image_id'] for x in selected if x['image_id'] not in referenced))


def coverage(catalog, profile_path, runtime=None):
    """Require every original direction/slot, actual RGBA files and optional complete native textures."""
    profile_path = Path(profile_path)
    root = profile_path.resolve().parent
    profile = json.loads(profile_path.read_text(encoding='utf-8'))
    resources = {resource['id']:resource for resource in profile['resources']}
    report_path = root / profile.get('provenance',{}).get('actor_completion','actor-completion.json')
    generation = json.loads(report_path.read_text(encoding='utf-8')) if report_path.exists() else {}
    reported = {(report['resource_id'],report['direction']):report['poses'] for report in generation.get('reports',[])}
    results = []
    for layout in catalog['npc_layouts']:
        resource_id = layout['image_id']
        resource = resources.get(resource_id)
        errors = []
        size = (round(layout['frame_width']*profile['render'][0]/480),round(layout['frame_height']*profile['render'][1]/272))
        if resource is None:
            errors.append('missing-profile-resource')
        else:
            if (resource['columns'],resource['rows'],resource['width'],resource['height']) != (layout['columns'],layout['rows'],*size):
                errors.append('incompatible-grid-or-density')
            if len(resource['tiles']) != layout['columns']*layout['rows']:
                errors.append('missing-pose-slots')
            for index,tile in enumerate(resource['tiles']):
                if not isinstance(tile,str):
                    errors.append(f'original-or-placeholder-slot:{index}')
                    continue
                path=(root/tile).resolve()
                if not path.is_relative_to(root) or not path.exists():
                    errors.append(f'missing-png:{index}')
                    continue
                with Image.open(path) as image:
                    if image.size != size or image.mode != 'RGBA':
                        errors.append(f'wrong-png-geometry-or-alpha:{index}')
            for direction in range(layout['rows']):
                if reported.get((resource_id,direction)) != layout['columns']:
                    errors.append(f'incomplete-direction-record:{direction}')
            if runtime is not None:
                path=Path(runtime)/'textures'/f'{resource_id:05d}.h1tx'
                if not path.exists():
                    errors.append('missing-runtime-texture')
                else:
                    with path.open('rb') as stream:
                        header=stream.read(TEXTURE_HEADER.size)
                    expected=(b'H1TX',1,layout['frame_width'],layout['frame_height'],*size,layout['columns'],layout['rows'])
                    if len(header)!=TEXTURE_HEADER.size or TEXTURE_HEADER.unpack(header)!=expected:
                        errors.append('wrong-runtime-header')
                    elif path.stat().st_size != TEXTURE_HEADER.size+size[0]*size[1]*layout['columns']*layout['rows']*4:
                        errors.append('truncated-runtime-texture')
        results.append(dict(image_id=resource_id,descriptor=layout['descriptor'],directions=layout['rows'],
                            pose_slots=layout['rows']*layout['columns'],ready=not errors,errors=errors))
    return dict(format='h1-npc-coverage',version=1,render=profile['render'],npc_atlases=len(results),
                ready=sum(result['ready'] for result in results),missing_or_invalid=[r['image_id'] for r in results if not r['ready']],
                runtime_checked=runtime is not None,results=results)
