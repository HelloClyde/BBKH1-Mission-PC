"""Render real monster descriptors and HD poses in an isolated Windows SDL game."""

import argparse
import configparser
import io
import json
import os
from pathlib import Path
import re
import shutil
import struct

from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from merge_surface_profile import copy_immutable
from prepare_tree_fixtures import save_codec
from verify_surface_runtime import run_case


def enemy_section(payload,decode):
    """Locate the native variable-length enemy appendix, checking the complete save layout."""
    state=payload[0x2748:0x27de].translate(decode)
    version=state[0]
    if version not in (1,2):raise ValueError('Unsupported private save version')
    cursor=0x27de+sum([0x50,0x280,0x4b0,800,0x78,400,200,0x28,0x730,0x38e,100,0x50,0x4e])
    bitmap=payload[cursor+2:cursor+102].translate(decode)
    extras=sum((bitmap[i//8]>>(i%8))&1 for i in range(1,800))
    cursor+=102+extras*(0x40 if version==1 else 0x4c)
    count=struct.unpack('<H',payload[cursor:cursor+2].translate(decode))[0]
    if cursor+2+count*0x1a8!=len(payload):raise ValueError('Private save appendix length mismatch')
    return cursor


def pose_fixture(payload,assets,entries,layout,definition,direction,pose,offset_x=96):
    """Set legal private entity inputs; execute the unchanged game's load and render paths."""
    decode,encode=save_codec();end=enemy_section(payload,decode)
    state=bytearray(payload[0x2748:0x27de].translate(decode))
    map_id=struct.unpack_from('<H',state,5)[0];raw=(assets/entries[map_id]['editable']).read_bytes()
    columns,rows=struct.unpack_from('<HH',raw,6)
    actors=payload[16:0x2748].translate(decode);active=state[0x35]
    px,py=struct.unpack_from('<hh',actors,active*0x7d8+0xae)
    centering=struct.unpack_from('<hh',state,0x3e)
    choices=[]
    for row in range(rows):
        for column in range(columns):
            value=struct.unpack_from('<I',raw,36+(row*columns+column)*4)[0]
            if value&0xb8008000:continue
            x=column*32+((row+1)%2)*16+16;y=row*8+8
            if x<centering[0] or y<centering[1] or x+480-centering[0]>columns*32 or y+272-centering[1]>rows*8:continue
            choices.append((abs(x-px-offset_x)+abs(y-py),x,y))
    if not choices:raise ValueError('No legal visible private monster tile')
    _,x,y=min(choices)
    camera=(x-centering[0],y-centering[1]);struct.pack_into('<hhhh',state,0x36,*camera,*camera)
    original=(assets/entries[definition]['editable']).read_bytes()
    enemy=bytearray(0x1a8);struct.pack_into('<H',enemy,0,definition);enemy[2]=2
    enemy[8:0x20]=original[0x10:0x28]
    # Match enemy_spawn's copied definition and native descriptor binding.
    struct.pack_into('<H',enemy,0x20,struct.unpack_from('<H',enemy,0x18)[0])
    enemy[0x2c]=direction;enemy[0x2d]=pose;enemy[0x2f]=1;enemy[0x30]=1
    enemy[0x31]=0;enemy[0x32]=0;enemy[0x35]=1;enemy[0x37]=original[0x10]
    struct.pack_into('<H',enemy,0x3c,struct.unpack_from('<H',original,0x28)[0])
    struct.pack_into('<hhH',enemy,0x40,x,y,layout['descriptor'])
    struct.pack_into('<HH',enemy,0x4c,layout['frame_width'],layout['frame_height'])
    body=bytearray(payload[:end]);body[0x2748:0x27de]=state.translate(encode)
    original_descriptor=struct.unpack_from('<H',original,0x26)[0]
    return bytes(body)+struct.pack('<H',1).translate(encode)+enemy.translate(encode),dict(map_id=map_id,world=[x,y],camera=camera,definition=definition,requested_offset_x=offset_x,
        original_definition_descriptor=original_descriptor,appearance_descriptor=layout['descriptor'],
        private_appearance_variant=original_descriptor!=layout['descriptor'])


def definition_for_layout(layout,definitions,assets,entries):
    """Render unused palette variants with a compatible original monster's legal stats."""
    if layout['descriptor'] in definitions:return definitions[layout['descriptor']]
    compatible=[]
    for descriptor,definition in definitions.items():
        entry=entries.get(descriptor)
        if not entry or entry['type']!=4:continue
        raw=(assets/entry['editable']).read_bytes()
        if len(raw)<12:continue
        width,height,image_id=struct.unpack_from('<3H',raw,4)
        if not 3000<=image_id<4000:continue
        metadata=entries[image_id]['image']
        if metadata['width']//width!=layout['columns'] or metadata['height']//height!=layout['rows']:continue
        # Geometry comes from the explicitly selected appearance descriptor. Stats
        # require the same animation format, not the same artwork pixel dimensions.
        different_size=(width,height)!=(layout['frame_width'],layout['frame_height'])
        compatible.append((different_size,abs(descriptor-layout['descriptor']),definition))
    if not compatible:raise ValueError('No compatible original monster definition for palette variant')
    return min(compatible)[2]


def main():
    """Bind screenshots and loaded tile traces to exact accepted native texture versions."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('game','pack','save','assets','work','review','out'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--cases',nargs='+',required=True,help='resource:direction:pose')
    parser.add_argument('--resume',action='store_true',help='Reuse only exact saved fixtures, native versions, executable and input scripts')
    parser.add_argument('--offset-x',type=int,default=96,help='Preferred monster displacement from the player;use 32 to keep wide paws clear of the HUD')
    args=parser.parse_args();game,pack,source,assets,work,out=[p.resolve() for p in (args.game,args.pack,args.save,args.assets,args.work,args.out)]
    if (out.exists() and not args.resume) or out.is_relative_to(game) or out.is_relative_to(pack):parser.error('Use a new independent runtime,or explicitly resume verified inputs')
    cases=[tuple(map(int,c.split(':'))) for c in args.cases];selected=sorted({c[0] for c in cases})
    review=json.loads(args.review.read_text());records={r['id']:r for r in json.loads((work/'plan.json').read_text())['resources']}
    entries={e['id']:e for e in json.loads((assets/'manifest.json').read_text())['entries']};definitions={}
    for entry in entries.values():
        if entry['type']!=5:continue
        raw=(assets/entry['editable']).read_bytes()
        if len(raw)>=0x2a:definitions[struct.unpack_from('<H',raw,0x26)[0]]=entry['id']
    payload=source.read_bytes();source_hash=digest(source)
    previous=None
    if args.resume:
        previous=json.loads((out/'results.json').read_text())
        if previous['source_save_sha256']!=source_hash or previous['executable_sha256']!=digest(game/'h1_mission.exe'):
            raise ValueError('Native resume source/executable changed')
        for name in ('h1_mission.exe','SDL2.dll'):
            if digest(game/name)!=digest(out/name):raise ValueError('Native resume executable/DLL changed')
    else:
        (out/'data/textures').mkdir(parents=True)
        for name in ('h1_mission.exe','SDL2.dll','mission-pc.ini'):shutil.copy2(game/name,out/name)
        for path in (game/'data').iterdir():
            if not path.is_file():continue
            if path.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(path,out/'data'/path.name)
            else:copy_immutable(path,out/'data'/path.name)
        for name in ('textures','terrain','fonts','ui'):shutil.copytree(game/'data'/name,out/'data'/name,dirs_exist_ok=True,copy_function=copy_immutable)
    config=configparser.ConfigParser();config.read(game/'mission-pc.ini',encoding='utf-8-sig')
    if not config.has_section('gameplay'):config.add_section('gameplay')
    config['gameplay']['map_view_percent']='100'
    if args.resume:
        stream=io.StringIO();config.write(stream)
        if (out/'mission-pc.ini').read_text()!=stream.getvalue():raise ValueError('Native resume configuration changed')
    else:
        with (out/'mission-pc.ini').open('w') as stream:config.write(stream)
    versions={}
    for rid in selected:
        record=json.loads((pack/f'{rid:05d}.h1tx.json').read_text());decision=review['resources'][str(rid)]
        if not decision['accepted'] or decision['receipt_sha256']!=record['receipt_sha256']:raise ValueError('Artwork not accepted')
        path=pack/record['file']
        if path.stat().st_size!=record['bytes'] or path.stat().st_mtime_ns!=record['mtime_ns']:raise ValueError('Frozen native changed')
        if args.resume:
            if previous['native_versions'][str(rid)]['sha256']!=record['sha256'] or not path.samefile(out/'data/textures'/path.name):
                raise ValueError('Native resume staged texture changed')
        else:copy_immutable(path,out/'data/textures'/path.name)
        versions[str(rid)]=dict(sha256=record['sha256'],bytes=record['bytes'])
    script=(Path(__file__).resolve().parents[1]/'tests/load.txt').read_text()
    environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy');results=[]
    for rid,direction,pose in cases:
        layout=records[rid]['virtual']
        if not 0<=direction<layout['rows'] or not 0<=pose<layout['columns']:raise ValueError('Invalid original pose')
        fixture,placement=pose_fixture(payload,assets,entries,layout,definition_for_layout(layout,definitions,assets,entries),direction,pose,args.offset_x)
        (out/'data/lyxz1.lysav').write_bytes(fixture)
        name=f'actor-{rid}-d{direction}-p{pose}'
        if previous:
            old=next((c for c in previous['cases'] if c['case']==name),None)
            if old and old['fixture_sha256']!=digest(out/'data/lyxz1.lysav'):raise ValueError('Regenerated fixture changed')
        result=run_case(out,name,script,3200,[rid],environment,reuse=args.resume)
        trace=(out/(name+'.trace')).read_text();index=direction*layout['columns']+pose
        tile_indices=sorted(set(map(int,re.findall(rf'^TEXTURE_TILE {rid} (\d+)',trace,re.M))))
        same_grid=(records[rid]['columns'],records[rid]['rows'])==(layout['columns'],layout['rows'])
        if same_grid and tile_indices!=[index]:raise ValueError('Actual rendered pose changed from the fixture input')
        # Compression atlases may differ from animation grids; actual loaded ID and
        # render success are mandatory, while the trace retains exact tile indices.
        result.update(resource=rid,direction=direction,pose=pose,logical_pose_index=index,placement=placement,
            loaded_native_tile_indices=tile_indices,exact_pose_trace_verified=same_grid,
            fixture_sha256=digest(out/'data/lyxz1.lysav'),private_fixture_inputs_only=True)
        results.append(result)
        atomic_json(out/'results.json',dict(cases=results,native_versions=versions,source_save_sha256=source_hash,
            executable_sha256=digest(out/'h1_mission.exe'),scope='Actual Windows SDL monster rendering with legal private save pose/placement inputs;not a combat or quest progression test'))
    if source.read_bytes()!=payload:raise ValueError('Source save changed')


if __name__=='__main__':main()
