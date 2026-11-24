"""Configure/build the native C game and stage its data next to the executable."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import json
from mission_assets.compression import compress_generated_asset, RUNTIME_SUFFIXES

ROOT=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser()
resources=p.add_mutually_exclusive_group()
resources.add_argument('--data',type=Path,help='Use an existing runtime data directory')
resources.add_argument('--assets',type=Path,help='Editable assets; defaults to repository assets/mission')
p.add_argument('--profile',type=Path,help='Optional ComfyUI/native-resolution per-frame profile')
p.add_argument('--build',type=Path,default=ROOT.parent/'build/h1-mission-pc')
p.add_argument('--cmake',default=shutil.which('cmake'))
p.add_argument('--cc',default=shutil.which('gcc'))
p.add_argument('--sdl2-dir')
p.add_argument('--ninja',default=shutil.which('ninja'))
p.add_argument('--jobs',default='8')
a=p.parse_args()
if a.data and a.profile:p.error('--profile requires --assets, not --data')
if not a.cmake:raise SystemExit('CMake is required; pass --cmake with its executable path')
args=[a.cmake,'-S',str(ROOT),'-B',str(a.build),'-G','Ninja','-DCMAKE_BUILD_TYPE=Release']
args.append('-DCMAKE_C_FLAGS=-m32')
args.append('-DCMAKE_RUNTIME_OUTPUT_DIRECTORY='+str(a.build.resolve()))
if a.cc:args.append('-DCMAKE_C_COMPILER='+a.cc)
if a.sdl2_dir:args.append('-DSDL2_DIR='+a.sdl2_dir)
if os.name=='nt':
    if a.cc:os.environ['PATH']=str(Path(a.cc).parent)+os.pathsep+os.environ['PATH']
    ninja=a.ninja
    if ninja:args.append('-DCMAKE_MAKE_PROGRAM='+ninja)
subprocess.run(args,check=True)
subprocess.run([a.cmake,'--build',str(a.build),'--target','h1_mission','-j',a.jobs],check=True)
target=a.build/'data';target.mkdir(exist_ok=True)
shutil.copytree(ROOT.parent/'assets/fonts',target/'fonts',dirs_exist_ok=True)
(target/'ui').mkdir(exist_ok=True)
shutil.copy2(ROOT.parent/'assets/mission-ui/map-view/15000.h1tx',target/'ui/map-view.h1tx')
if a.data:
    for name in ['DataLib.dat','DataLibIndex.dat','LyxzConfigInf.txt','HZK_LIB.BIN','ascii.bin','cjk16.bin']:
        source=a.data/name
        if source.resolve()!=(target/name).resolve():shutil.copy2(source,target/name)
else:
    asset_source=a.assets or ROOT.parent/'assets/mission'
    pack_command=[sys.executable,str(ROOT/'tools/asset_tool.py'),'pack',
                  '--assets',str(asset_source),'--out',str(target),'--compressed']
    if a.profile:pack_command+=['--profile',str(a.profile)]
    subprocess.run(pack_command,check=True)
# CMake also stages UI/minimap resources; keep those generated copies compressed.
for resource in target.rglob('*'):
    if resource.is_file() and resource.suffix in RUNTIME_SUFFIXES:
        with resource.open('rb') as stream:
            compressed=stream.read(4) in (b'H1CZ', b'H1IP')
        if not compressed:compress_generated_asset(resource)
shutil.copytree(ROOT.parent/'third_party/licenses',a.build/'licenses',dirs_exist_ok=True)

display_config=a.build/'mission-pc.ini'
if not display_config.exists():
    if a.profile:
        profile=json.loads(a.profile.read_text(encoding='utf-8'))
        render_width,render_height=profile['render']
        display_config.write_text('[display]\nwindow_width=1280\nwindow_height=720\n'
            f'render_width={render_width}\nrender_height={render_height}\nfilter=linear\n'
            '[assets]\ntexture_directory=data/textures\ncache_mb=512\n',encoding='utf-8')
    else:shutil.copy2(ROOT/'mission-pc.ini',display_config)
print(f'Ready: {a.build}')
