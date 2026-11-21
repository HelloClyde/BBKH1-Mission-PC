"""Compare old/new actual Windows map frames using legal private camera fixtures."""
import argparse
import configparser
import json
import os
from pathlib import Path
import re
import shutil
import struct
import numpy as np
from prepare_tree_fixtures import save_codec
from verify_surface_runtime import run_case,file_hash
from mission_assets.comfy_batch import atomic_json
from merge_surface_profile import copy_immutable


def private_view(payload, raw, goal):
    """Move only the private active actor and camera to a nearby legal original-map tile."""
    decode,encode=save_codec();offset=16+0x2738
    actors=bytearray(payload[16:offset].translate(decode))
    state=bytearray(payload[offset:offset+0x96].translate(decode))
    if struct.unpack_from('<H',state,5)[0]!=742:raise ValueError('Use an original city save')
    active=state[0x35];centering=struct.unpack_from('<hh',state,0x3e)
    if active>=5:raise ValueError('Invalid active actor')
    cols,rows=struct.unpack_from('<HH',raw,6);choices=[]
    for row in range(rows):
        for col in range(cols):
            cell=struct.unpack_from('<I',raw,36+(row*cols+col)*4)[0]
            if cell&0xb8008000 or (cell&0x7fff) in (0,12):continue
            px=col*32+((row+1)%2)*16+16;py=row*8+8
            camera=[px-centering[0],py-centering[1]]
            if min(camera)<0 or camera[0]+480>cols*32 or camera[1]+272>rows*8:continue
            choices.append((abs(camera[0]-goal[0])+abs(camera[1]-goal[1]),[px,py],camera,[col,row]))
    if not choices:raise ValueError('No legal source tile for camera fixture')
    _,position,camera,tile=min(choices)
    struct.pack_into('<hh',actors,active*0x7d8+0xae,*position)
    struct.pack_into('<hhhh',state,0x36,*camera,*camera)
    result=bytearray(payload);result[16:offset]=actors.translate(encode)
    result[offset:offset+0x96]=state.translate(encode)
    return result,dict(player=position,camera=camera,original_tile=tile)


def main():
    """Replay ordinary load/movement input in an isolated directory and preserve all source files."""
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['game','executable','world','save','assets','out']:
        parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--phase',choices=['before','after','all'],default='all')
    args=parser.parse_args();game=args.game.resolve();out=args.out.resolve()
    if out==game or out.is_relative_to(game):parser.error('Use a separate test runtime')
    if not out.exists():
        (out/'data/textures').mkdir(parents=True)
        shutil.copy2(game/'SDL2.dll',out/'SDL2.dll')
        for source in (game/'data').iterdir():
            if source.is_file():
                if source.suffix.lower() in ('.lysav','.txt','.json'):shutil.copy2(source,out/'data'/source.name)
                else:os.link(source,out/'data'/source.name)
        for source in (game/'data/textures').glob('*.h1tx'):os.link(source,out/'data/textures'/source.name)
        for name in ['fonts','ui','terrain']:shutil.copytree(game/'data'/name,out/'data'/name)
    payload=args.save.read_bytes();raw=(args.assets/'maps/00742.map').read_bytes()
    cells=np.frombuffer(raw,dtype='<u4',count=100*250,offset=36).reshape(250,100)
    water=[(col*32+32,row*8+16) for row in range(0,250,2)
           for col in range((row//2)%2,100,2) if (int(cells[row,col])&0x7fff)==12]
    if not water:raise ValueError('No original water fixture')
    wx,wy=min(water,key=lambda p:abs(p[0]-1500)+abs(p[1]-1000))
    goals={'grass':(2306,1121),'road':(1296,598),'context-boundary':(2320,1144),'water':(wx-240,wy-136)}
    fixtures={};fixture_dir=out/'fixtures';fixture_dir.mkdir(exist_ok=True)
    for name,goal in goals.items():
        data,record=private_view(payload,raw,goal);path=fixture_dir/(name+'.lysav');path.write_bytes(data)
        fixtures[name]=dict(record,path=str(path),sha256=file_hash(path))
    atomic_json(out/'fixtures.json',dict(source_sha256=file_hash(args.save),original_map_sha256=file_hash(args.assets/'maps/00742.map'),fixtures=fixtures,
        changes='Private actor position and camera only; map,plot,scripts and user save preserved'))
    config_text=(game/'mission-pc.ini').read_text(encoding='utf-8-sig')
    load='700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n'
    walk=load+'4000 79 1\n5800 79 0\n6500 82 1\n8100 82 0\n8800 80 1\n10400 80 0\n11100 81 1\n12700 81 0\n'
    report_path=out/'results.json';report=json.loads(report_path.read_text()) if report_path.exists() else {'cases':[]}
    environment=dict(os.environ,SDL_VIDEODRIVER='windows',SDL_AUDIODRIVER='dummy')
    for phase in ['before','after']:
        if args.phase!='all' and args.phase!=phase:continue
        executable=game/'h1_mission.exe' if phase=='before' else args.executable
        shutil.copy2(executable,out/'h1_mission.exe')
        target=out/'data/terrain/world-00741.h1wg';target.unlink(missing_ok=True)
        if phase=='after':copy_immutable(args.world,target)
        cases=[(n,n,100,load,6000) for n in goals]
        if phase=='after':cases += [('walk','grass',100,walk,14500),('wide300','grass',300,load,8500)]
        for name,view,percent,script,duration in cases:
            config=configparser.ConfigParser();config.read_string(config_text)
            if not config.has_section('gameplay'):config.add_section('gameplay')
            config['gameplay']['map_view_percent']=str(percent)
            with (out/'mission-pc.ini').open('w') as stream:config.write(stream)
            shutil.copy2(fixtures[view]['path'],out/'data/lyxz1.lysav')
            shutil.copy2(game/'data/LyxzConfigInf.txt',out/'data/LyxzConfigInf.txt')
            case=phase+'-'+name;result=run_case(out,case,script,duration,[],environment)
            trace=(out/(case+'.trace')).read_text()
            restored=list(map(int,re.findall(r'^TERRAIN_BUILD .* world=(\d+)$',trace,re.M)))
            if phase=='after' and ('TERRAIN_WORLD ready resource=741' not in trace or not restored or max(restored)==0):
                raise RuntimeError('New world surface was not actually drawn: '+case)
            if phase=='before' and 'TERRAIN_WORLD ready' in trace:raise RuntimeError('Baseline used new surface')
            events=[dict(re.findall(r'(\w+)=([^ ]+)',s)) for s in trace.splitlines() if s.startswith('TERRAIN_BUILD ')]
            if max(int(e['bytes']) for e in events)>64*1024*1024:raise RuntimeError('Cache bound exceeded')
            if name=='walk':
                cameras=set(re.findall(r'^TERRAIN_BUILD .* camera=(-?\d+,-?\d+)',trace,re.M))
                if len(cameras)<4:raise RuntimeError('Walking did not move camera')
                result['distinct_camera_positions']=len(cameras)
            result.update(phase=phase,view=percent,executable_sha256=file_hash(executable),
                fixture=fixtures[view],restored_visible_chunks=max(restored,default=0),
                maximum_cache_bytes=max(int(e['bytes']) for e in events),
                terrain_frame_ms=[float(e['wall_ms']) for e in events],private_save_unchanged=True)
            report['cases']=[c for c in report['cases'] if c['case']!=case]+[result]
            atomic_json(report_path,report)
    if args.save.read_bytes()!=payload:raise RuntimeError('Source fixture changed')


if __name__=='__main__':main()
