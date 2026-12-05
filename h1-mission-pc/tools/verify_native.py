"""Exercise the default native C binary through SDL, in isolated test data."""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

ROOT=Path(__file__).resolve().parents[1]

def colors(path,x,y,w,h):
    data=path.read_bytes()
    assert data[:2]==b'BM' and struct.unpack_from('<H',data,28)[0]==24
    start=struct.unpack_from('<I',data,10)[0]
    width,height=struct.unpack_from('<ii',data,18)
    stride=(width*3+3)&~3
    # Test regions are expressed in game units, screenshots use actual render pixels.
    x1,y1=x*width//480,y*height//272
    x2,y2=(x+w)*width//480,(y+h)*height//272
    found=Counter()
    for row in range(y1,y2):
        for col in range(x1,x2):
            pos=start+(height-1-row)*stride+col*3
            b,g,r=data[pos:pos+3];found[r,g,b]+=1
    return found

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--build',type=Path,required=True)
    parser.add_argument('--run-dir',type=Path,required=True)
    parser.add_argument('--desktop',action='store_true')
    parser.add_argument('--config',type=Path,help='PC display config for the isolated run')
    args=parser.parse_args()
    stage=args.run_dir.resolve();stage.mkdir(parents=True,exist_ok=True)
    if (stage/'data').exists():raise SystemExit('Use a fresh run directory to protect existing saves')
    (stage/'data').mkdir()
    for name in ('h1_mission.exe','SDL2.dll'):shutil.copy2(args.build/name,stage/name)
    display_config=args.config or args.build/'mission-pc.ini'
    if display_config.exists():shutil.copy2(display_config,stage/'mission-pc.ini')
    for name in ('DataLib.dat','DataLibIndex.dat','HZK_LIB.BIN','ascii.bin','cjk16.bin'):
        try:os.link(args.build/'data'/name,stage/'data'/name)
        except OSError:shutil.copy2(args.build/'data'/name,stage/'data'/name)
    shutil.copy2(args.build/'data/LyxzConfigInf.txt',stage/'data/LyxzConfigInf.txt')
    # Use the actual native replacements in an isolated run; hard links avoid a
    # second 2K texture set while all mutable saves stay in this fresh directory.
    textures=args.build/'data/textures'
    texture_count=0
    if (textures/'manifest.json').exists():
        texture_manifest=json.loads((textures/'manifest.json').read_text(encoding='utf-8'))
        target=stage/'data/textures';target.mkdir()
        shutil.copy2(textures/'manifest.json',target/'manifest.json')
        for item in texture_manifest['textures']:
            name=f"{item['id']:05d}.h1tx"
            try:os.link(textures/name,target/name)
            except OSError:shutil.copy2(textures/name,target/name)
            texture_count+=1
    env=os.environ.copy()
    env.update(SDL_VIDEODRIVER='windows' if args.desktop else 'dummy',
               SDL_AUDIODRIVER='wasapi' if args.desktop else 'dummy')
    report={'backend':'native C functions','executable_sha256':hashlib.sha256((stage/'h1_mission.exe').read_bytes()).hexdigest(),
            'video':env['SDL_VIDEODRIVER'],'audio':env['SDL_AUDIODRIVER'],
            'native_texture_count':texture_count,'scenarios':[]}
    for name,duration,script in [('title',600,None),('character',900,'new-game'),
                                 ('save',7400,'save'),('load',2800,'load'),('settings',1400,'settings')]:
        cmd=[str(stage/'h1_mission.exe'),str(duration),name+'.bmp']
        if script:cmd.append(str(ROOT/'tests'/(script+'.txt')))
        result=subprocess.run(cmd,cwd=stage,env=env,capture_output=True,text=True,timeout=40)
        (stage/(name+'.log')).write_text(result.stdout+result.stderr,encoding='utf-8')
        trace=(stage/'native-trace.log').read_text()
        (stage/(name+'-trace.log')).write_text(trace,encoding='utf-8')
        assert result.returncode==0,result.stderr
        assert 'failed=0' in result.stderr,result.stderr
        nonzero=int(re.search(r'nonzero=(\d+)',result.stderr)[1]);assert nonzero>0
        entry={'name':name,'exit_code':result.returncode,'nonzero_pcm_samples':nonzero}
        if name=='save':
            saved=(stage/'data/lyxz1.lysav').read_bytes()
            assert saved[:11]==b'VERSION-2.0' and len(saved)==16798
            camera=re.search(r'WORLD save camera=(\d+,\d+)',trace)[1]
            report['save']={'bytes':len(saved),'sha256':hashlib.sha256(saved).hexdigest(),'camera':camera}
        if name=='load':
            # Compare decoded save state, as verify_platform_game does. Entering
            # the map then deliberately recenters the camera on its tile grid.
            restored=re.findall(r'WORLD load camera=(\d+,\d+)',trace)[-1]
            assert restored==camera,(restored,camera)
            entry['camera']=re.search(r'failed=0 camera=(\d+,\d+)',result.stderr)[1]
            entry['restored_camera']=restored
            toast=colors(stage/'load.bmp',222,42,36,12)
            assert toast[252,249,21]>30 and toast[0,0,0]>30
            report['toast_gold_pixels']=toast[252,249,21]
        if name=='character':
            field=colors(stage/'character.bmp',50,70,145,26)
            assert field[252,249,21]>30
            report['character_gold_pixels']=field[252,249,21]
        report['scenarios'].append(entry)
    (stage/'native-acceptance.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(report,indent=2))

if __name__=='__main__':main()
