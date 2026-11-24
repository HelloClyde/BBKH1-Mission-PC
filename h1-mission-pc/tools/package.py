"""Stage a clean Windows game package and a self-contained C source archive."""
from pathlib import Path
import argparse
import hashlib
import json
import shutil
import zipfile
from mission_assets.compression import compress_generated_asset, RUNTIME_SUFFIXES

ROOT=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--build',type=Path,default=ROOT.parent/'build/h1-mission-pc');p.add_argument('--out',type=Path,default=ROOT.parent/'dist');a=p.parse_args()
package=a.out/'H1-Mission-PC-Native';package.mkdir(parents=True,exist_ok=True);(package/'data').mkdir(exist_ok=True)
if list((package/'data').glob('*.lysav')):raise SystemExit('Refusing to alter a package directory containing player saves')
for name in ['h1_mission.exe','SDL2.dll']:shutil.copy2(a.build/name,package/name)
for name in ['DataLib.dat','DataLibIndex.dat','LyxzConfigInf.txt','HZK_LIB.BIN','ascii.bin','cjk16.bin']:shutil.copy2(a.build/'data'/name,package/'data'/name)
if not (a.build/'data/ui/map-view.h1tx').is_file():raise SystemExit('Build the current program and its map-view UI skin before packaging')
shutil.copytree(a.build/'data/ui',package/'data/ui',dirs_exist_ok=True)
for folder in ['textures','terrain','minimaps','fonts']:
    if (a.build/'data'/folder).is_dir():
        shutil.copytree(a.build/'data'/folder,package/'data'/folder,dirs_exist_ok=True)
# Only generated distribution copies are changed; editable masters stay in the repository.
for resource in (package/'data').rglob('*'):
    if resource.is_file() and resource.suffix in RUNTIME_SUFFIXES:
        with resource.open('rb') as stream:compressed=stream.read(4) in (b'H1CZ', b'H1IP')
        if not compressed:compress_generated_asset(resource)
if (a.build/'mission-pc.ini').exists():shutil.copy2(a.build/'mission-pc.ini',package/'mission-pc.ini')
# Hidden also suppresses SDL's first game window, even while its audio is playing.
(package/'启动使命.cmd').write_bytes(b'@echo off\r\ncd /d "%~dp0"\r\npowershell.exe -NoProfile -Command "Start-Process -FilePath \'./h1_mission.exe\' -WorkingDirectory (Get-Location).Path -WindowStyle Normal"\r\n')
shutil.copy2(ROOT.parent/'README.md',package/'说明.md')
for name in ['native-acceptance.json','native-checks.txt','native-build.json']:shutil.copy2(ROOT/'evidence'/name,package/name)
shutil.copy2(ROOT.parent/'docs/screenshots/city.png',package/'pc-loaded.png')
shutil.copytree(ROOT.parent/'third_party/licenses',package/'licenses',dirs_exist_ok=True)
shutil.copy2(ROOT.parent/'DATA_NOTICE.md',package/'DATA_NOTICE.md')
manifest={str(f.relative_to(package)).replace('\\','/'):hashlib.file_digest(f.open('rb'),'sha256').hexdigest() for f in package.rglob('*') if f.is_file() and f.name!='SHA256.json'}
(package/'SHA256.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
game_zip=a.out/'H1-Mission-PC-Native-Windows-x86.zip'
with zipfile.ZipFile(game_zip,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
    for f in sorted(package.rglob('*')):
        if f.is_file():z.write(f,Path(package.name)/f.relative_to(package),
            compress_type=zipfile.ZIP_STORED if f.suffix in RUNTIME_SUFFIXES else zipfile.ZIP_DEFLATED)
source_zip=a.out/'H1-Mission-PC-C-source.zip'
with zipfile.ZipFile(source_zip,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
    for folder in [ROOT,ROOT.parent/'h1-sdl-runtime']:
        for f in sorted(folder.rglob('*')):
            rel=f.relative_to(folder)
            if (f.is_file() and f.suffix.lower() not in ('.bin','.dat','.bda','.exe','.dll','.lysav')
                    and not any(part in ('__pycache__','data','assets','build') for part in rel.parts)):
                z.write(f,Path(folder.name)/rel)
    for name in ['README.md','LICENSE','DATA_NOTICE.md','.gitignore','.gitattributes']:
        z.write(ROOT.parent/name,name)
    for name in ['docs','third_party/licenses','third_party/zstd','third_party/libwebp']:
        for f in sorted((ROOT.parent/name).rglob('*')):
            if f.is_file():z.write(f,f.relative_to(ROOT.parent))
    for f in sorted((ROOT.parent/'assets/mission-ui').rglob('*')):
        if f.is_file():z.write(f,f.relative_to(ROOT.parent))
for archive in [game_zip,source_zip]:
    with archive.open('rb') as stream:digest=hashlib.file_digest(stream,'sha256').hexdigest()
    archive.with_suffix(archive.suffix+'.sha256').write_text(digest+'  '+archive.name+'\n')
    print(f'{archive}: {archive.stat().st_size:,} bytes SHA256 {digest}')
print(f'Launch: {package / "启动使命.cmd"}')
