"""Prepare private render-only saves near actual tree placements in unmodified original maps."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
from mission_assets.comfy_batch import atomic_json
from mission_assets.restoration_policy import load_policy


def save_codec():
    """Reproduce the native savegame byte mapping; this is an encoding, not a user key."""
    ranges=[(1,22,0x84),(23,46,-0x30),(47,112,0x76),(113,125,0x98),(126,213,0xaf),
            (214,221,0x2b),(222,244,0x38),(245,254,0xa6)]
    encoded=bytearray(range(256))
    for start,end,delta in ranges:
        for value in range(start,end+1):encoded[value]=(value+delta)&255
    if sorted(encoded)!=list(range(256)):raise ValueError('Save mapping not bijective')
    decoded=bytearray(256)
    for value,code in enumerate(encoded):decoded[code]=value
    return bytes(decoded),bytes(encoded)


def map_objects(assets,entries,tree_ids):
    """Read the native 36-byte map header and 8-byte static object records without changing them."""
    found={rid:[] for rid in tree_ids};maps={}
    for entry in entries.values():
        if entry['type']!=3:continue
        raw=(assets/entry['editable']).read_bytes()
        if len(raw)<36:raise ValueError('Truncated map')
        columns,rows=struct.unpack_from('<HH',raw,6);count=struct.unpack_from('<H',raw,14)[0];offset=struct.unpack_from('<I',raw,20)[0]
        if 36+columns*rows*4>len(raw) or offset+count*8>len(raw):raise ValueError('Map sections exceed file')
        maps[entry['id']]=(raw,columns,rows)
        for index in range(count):
            column,row,descriptor,frame,flags=struct.unpack_from('<3H2B',raw,offset+index*8)
            record=entries.get(descriptor)
            if not record or record['type']!=4:continue
            data=(assets/record['editable']).read_bytes()
            if len(data)<20:continue
            anchor_x,anchor_y,width,height,body=struct.unpack_from('<hh3H',data)
            if body not in found:continue
            world_x=column*32+((row+1)%2)*16+16;world_y=row*8+8
            found[body].append(dict(map_id=entry['id'],object_index=index,descriptor_id=descriptor,
                tile=[column,row],world=[world_x,world_y],anchor=[anchor_x,anchor_y],logical=[width,height]))
    return found,maps


def select_view(placements,maps,centering):
    """Choose a nearby unblocked source tile and keep the original tree rectangle visible."""
    choices=[]
    for item in placements:
        raw,columns,rows=maps[item['map_id']];wx,wy=item['world'];ax,ay=item['anchor'];w,h=item['logical']
        left,top=wx-ax-16,wy-ay-8;goal_x,goal_y=left+w/2,top+h/2
        row_center=round((goal_y-8)/8);col_center=round((goal_x-24)/32)
        for row in range(max(0,row_center-14),min(rows,row_center+15)):
            for col in range(max(0,col_center-7),min(columns,col_center+8)):
                cell=struct.unpack_from('<I',raw,36+(row*columns+col)*4)[0]
                if cell & 0xb8008000:continue # blocked/occupied/trigger source cells
                px=col*32+((row+1)%2)*16+16;py=row*8+8;camera=[px-centering[0],py-centering[1]]
                if camera[0]<0 or camera[1]<0 or camera[0]+480>columns*32 or camera[1]+272>rows*8:continue
                visible=max(0,min(left+w,camera[0]+480)-max(left,camera[0]))*max(0,min(top+h,camera[1]+272)-max(top,camera[1]))
                fraction=visible/max(1,min(w,480)*min(h,272))
                if fraction<.65:continue
                score=(abs(px-goal_x)+abs(py-goal_y))*1.0+(1-fraction)*1000+(0 if item['map_id']==742 else 20)
                choices.append((score,item,[px,py],camera,[col,row]))
    if not choices:raise ValueError('No legal visible source-ground position near tree')
    return min(choices,key=lambda row:row[0])


def main():
    """Modify only private map/player/camera inputs; never rewrite original maps, scripts or user saves."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['assets','save','out']:parser.add_argument('--'+name,type=Path,required=True)
    args=parser.parse_args();source=args.save.resolve();out=args.out.resolve()
    if out.is_relative_to(source.parent):parser.error('Fixture output must be outside the source save directory')
    out.mkdir(parents=True,exist_ok=True);payload=source.read_bytes();decode,encode=save_codec()
    if len(payload)<16+0x2738+0x96:raise ValueError('Unsupported save length')
    actors=bytearray(payload[16:16+0x2738].translate(decode));state_offset=16+0x2738
    state=bytearray(payload[state_offset:state_offset+0x96].translate(decode));active=state[0x35]
    if active>=5:raise ValueError('Invalid active actor')
    centering=struct.unpack_from('<hh',state,0x3e)
    if not (0<centering[0]<480 and 0<centering[1]<272):raise ValueError('Invalid viewport centering')
    policy=load_policy();entries={e['id']:e for e in json.loads((args.assets/'manifest.json').read_text(encoding='utf-8'))['entries']}
    placements,maps=map_objects(args.assets,entries,[int(r) for r in policy['trees']]);fixtures=[];unused=[]
    for rid,locations in placements.items():
        if not locations:unused.append(rid);continue
        score,location,position,camera,tile=select_view(locations,maps,centering)
        body=bytearray(payload);actor_copy=actors.copy();state_copy=state.copy()
        struct.pack_into('<hh',actor_copy,active*0x7d8+0xae,*position)
        struct.pack_into('<H',state_copy,5,location['map_id']);struct.pack_into('<hhhh',state_copy,0x36,*camera,*camera)
        body[16:16+0x2738]=actor_copy.translate(encode);body[state_offset:state_offset+0x96]=state_copy.translate(encode)
        dest=out/f'tree-{rid}.lysav';dest.write_bytes(body)
        fixtures.append(dict(resource_id=rid,fixture=dest.name,sha256=hashlib.sha256(body).hexdigest(),
            selected=location,player_world=position,player_source_tile=tile,camera=camera,
            changes='Private map/player/camera only; original scenario/plot/NPC data and resource files preserved',
            scope='Original-map static rendering smoke check, not progression or quest completion'))
    if source.read_bytes()!=payload:raise ValueError('Source save changed')
    atomic_json(out/'fixtures.json',dict(source_sha256=hashlib.sha256(payload).hexdigest(),fixtures=fixtures,
        no_static_map_reference=unused,total_tree_resources=len(placements),source_save_unchanged=True))
    atomic_json(out/'map-placements.json',placements);print('Prepared',len(fixtures),'original-map views;',len(unused),'source variants offline only')


if __name__=='__main__':main()
