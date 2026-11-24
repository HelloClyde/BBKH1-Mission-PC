"""Stage a complete Windows compact game and enforce the decimal 1 GB product budget."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import zipfile
from mission_assets.compression import RUNTIME_SUFFIXES

ROOT = Path(__file__).resolve().parents[2]
BUILD_ONLY = {'data/asset-build.json', 'data/textures/manifest.json', 'data/textures/animations/manifest.json'}


def package(runtime, binaries, destination, archive, strip=None, validation=None):
    """Copy only runtime inputs into a fresh product; retain build manifests beside their source build."""
    runtime, binaries, destination, archive = (Path(p).resolve() for p in (runtime, binaries, destination, archive))
    if destination.exists() or archive.exists() or destination.is_relative_to(runtime) or archive.is_relative_to(destination):
        raise ValueError('Use fresh product/archive paths outside the runtime build')
    identity = json.loads((runtime/'data-build.json').read_text())
    if identity['runtime_format'] != 'h1ip-v1' or identity['quality'] != '2k' or identity['animation_count'] != 105:
        raise ValueError('Expected the complete compact 2K runtime')
    destination.mkdir(parents=True)
    for source in sorted((runtime/'data').rglob('*')):
        relative = source.relative_to(runtime)
        if not source.is_file() or relative.as_posix() in BUILD_ONLY or source.suffix in ('.tmp', '.lysav', '.log', '.bmp'):
            continue
        target = destination/relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    for name in ('mission-pc.ini', 'data-build.json'):
        shutil.copy2(runtime/name, destination/name)
    for name in ('h1_mission.exe', 'SDL2.dll'):
        shutil.copy2(binaries/name, destination/name)
    if strip:
        subprocess.run([str(strip), '--strip-unneeded', str(destination/'h1_mission.exe')], check=True)
    shutil.copytree(ROOT/'third_party/licenses', destination/'licenses')
    shutil.copy2(ROOT/'DATA_NOTICE.md', destination/'DATA_NOTICE.md')
    shutil.copy2(ROOT/'docs/runtime-compression.md', destination/'runtime-compression.md')
    if validation:
        shutil.copy2(validation, destination/'compact-validation.json')
    (destination/'启动使命.cmd').write_bytes(b'@echo off\r\ncd /d "%~dp0"\r\npowershell.exe -NoProfile -Command "Start-Process -FilePath \'./h1_mission.exe\' -WorkingDirectory (Get-Location).Path -WindowStyle Normal"\r\n')
    installed = sum(p.stat().st_size for p in destination.rglob('*') if p.is_file())
    if installed > 1_000_000_000:
        raise ValueError(f'Product exceeds the 1 GB installed budget: {installed:,} bytes')
    archive.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED, compresslevel=9, allowZip64=True) as output:
        for source in sorted(destination.rglob('*')):
            if source.is_file():
                with source.open('rb') as stream:
                    indexed = stream.read(4) in (b'H1CZ', b'H1IP')
                output.write(source, source.relative_to(destination), compress_type=zipfile.ZIP_STORED if indexed else zipfile.ZIP_DEFLATED)
    if archive.stat().st_size > 1_000_000_000:
        raise ValueError('ZIP exceeds the 1 GB download budget')
    result = dict(installed_bytes=installed, archive_bytes=archive.stat().st_size, max_bytes=1_000_000_000)
    archive.with_suffix('.json').write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(result, indent=2))
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--runtime', type=Path, required=True)
    parser.add_argument('--binaries', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--archive', type=Path, required=True)
    parser.add_argument('--strip', type=Path)
    parser.add_argument('--validation', type=Path)
    args = parser.parse_args()
    package(args.runtime, args.binaries, args.out, args.archive, args.strip, args.validation)
