"""Configure/build the native C game and stage its data next to the executable."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser()
resources=p.add_mutually_exclusive_group()
resources.add_argument('--data',type=Path,help='Use an existing runtime data directory')
resources.add_argument('--assets',type=Path,help='Editable assets; defaults to repository assets/mission')
p.add_argument('--build',type=Path,default=ROOT.parent/'build/h1-mission-pc')
p.add_argument('--cmake',default=shutil.which('cmake'))
p.add_argument('--cc',default=shutil.which('gcc'))
p.add_argument('--sdl2-dir')
p.add_argument('--ninja',default=shutil.which('ninja'))
p.add_argument('--jobs',default='8')
a=p.parse_args()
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
if a.data:
    for name in ['DataLib.dat','DataLibIndex.dat','LyxzConfigInf.txt','HZK_LIB.BIN','ascii.bin','cjk16.bin']:
        source=a.data/name
        if source.resolve()!=(target/name).resolve():shutil.copy2(source,target/name)
else:
    asset_source=a.assets or ROOT.parent/'assets/mission'
    subprocess.run([sys.executable,str(ROOT/'tools/asset_tool.py'),'pack',
                    '--assets',str(asset_source),'--out',str(target)],check=True)
display_config=a.build/'mission-pc.ini'
if not display_config.exists():shutil.copy2(ROOT/'mission-pc.ini',display_config)
print(f'Ready: {a.build}')
