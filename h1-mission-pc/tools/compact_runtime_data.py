"""Convert a lossless runtime into a separately staged compact product, without altering masters."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
from mission_assets.compression import RUNTIME_SUFFIXES, compress_asset
from mission_assets.image_pack import compress_image_asset, is_lossless_ui, FORMAT


def convert(source, destination, decoder, quality=75, actor_quality=80, reuse_lossless=None):
    """Extract one logical resource at a time; resume only identical completed source/profile entries."""
    source, destination = source.resolve(), destination.resolve()
    if destination == source or destination.is_relative_to(source) or source.is_relative_to(destination):
        raise ValueError('Use separate source and destination trees')
    destination.mkdir(parents=True, exist_ok=True)
    progress = destination / 'compact-build.json'
    identity = dict(source=str(source), quality=quality, actor_quality=actor_quality, format=FORMAT)
    results = {}
    base_storage = None
    previous_lossless = json.loads((reuse_lossless/'compact-build.json').read_text())['resources'] if reuse_lossless else {}
    if progress.exists():
        previous = json.loads(progress.read_text())
        if previous['identity'] != identity:
            raise ValueError('Resume profile differs; use a fresh destination')
        results = previous['resources']
    paths = sorted((source/'data').rglob('*'))
    started = time.monotonic()
    for path in paths:
        if not path.is_file() or path.suffix in ('.lysav', '.tmp', '.log', '.bmp'):
            continue
        relative = path.relative_to(source).as_posix()
        output = destination / relative
        output.parent.mkdir(parents=True, exist_ok=True)
        if path.suffix not in RUNTIME_SUFFIXES:
            if path.name == 'DataLib.dat':
                base_storage = compress_asset(path, output, block_size=16*1048576)
            else:
                shutil.copy2(path, output)
            continue
        fingerprint = [path.stat().st_size, path.stat().st_mtime_ns]
        if relative in results:
            item = results[relative]
            if item['source'] == fingerprint and output.exists() and output.stat().st_size == item['stored_bytes']:
                continue
            raise ValueError('Completed source/product changed: '+relative)
        if path.suffix in ('.h1tx', '.h1an', '.h1wg'):
            resource = int(path.stem) if path.stem.isdigit() else 0
            reuse = previous_lossless.get(relative)
            if reuse and path.suffix == '.h1tx' and is_lossless_ui(resource) and reuse.get('lossless') and reuse['source'] == fingerprint:
                shutil.copy2(reuse_lossless/relative, output)
                item = dict(reuse)
            else:
                with tempfile.NamedTemporaryFile(dir=destination, suffix='.raw.tmp', delete=False) as stream:
                    raw = Path(stream.name)
                    try:
                        subprocess.run([str(decoder), '--extract', str(path)], stdout=stream, check=True)
                        stream.close()
                        item = compress_image_asset(raw, output, resource, quality, actor_quality)
                    finally:
                        stream.close()
                        raw.unlink(missing_ok=True)
        else:
            with path.open('rb') as stream:
                import struct
                signature, version, _, _, logical = struct.unpack('<4sIIIQ', stream.read(24))
            if signature != b'H1CZ':
                raise ValueError('Expected lossless indexed source')
            shutil.copy2(path, output)
            item = dict(format='h1cz-v'+str(version), raw_bytes=logical, stored_bytes=output.stat().st_size, lossless=True)
        item['source'] = fingerprint
        results[relative] = item
        temporary_progress = progress.with_suffix('.json.tmp')
        temporary_progress.write_text(json.dumps(dict(identity=identity, resources=results), indent=2)+'\n')
        temporary_progress.replace(progress)
        if len(results)%20 == 0 or path.suffix == '.h1wg':
            print(f'{len(results)} resources, {sum(r["stored_bytes"] for r in results.values())/1e6:.1f} MB, {time.monotonic()-started:.0f}s', flush=True)
    shutil.copy2(source/'mission-pc.ini', destination/'mission-pc.ini')
    build = json.loads((source/'data-build.json').read_text())
    from mission_assets.font_subset import subset_runtime_font
    font_storage = subset_runtime_font(destination/'data/fonts')
    build.update(runtime_format=FORMAT, runtime_storage=dict(files=len(results), base_data=base_storage,
                 font_subset=font_storage,
                 raw_bytes=sum(item['raw_bytes'] for item in results.values()),
                 stored_bytes=sum(item['stored_bytes'] for item in results.values())))
    for manifest in (destination/'data/textures/manifest.json', destination/'data/textures/animations/manifest.json'):
        if not manifest.exists():
            continue
        content = json.loads(manifest.read_text())
        for entry in content.get('textures', content.get('resources', [])):
            path = manifest.parent/entry.get('file', f'{entry.get("id",0):05d}.h1tx')
            item = results.get(path.relative_to(destination).as_posix())
            if item:
                entry['storage'] = item
                if 'bytes' in entry:
                    entry['bytes'] = item['stored_bytes']
                    with path.open('rb') as stream:
                        entry['sha256'] = hashlib.file_digest(stream,'sha256').hexdigest()
        manifest.write_text(json.dumps(content,indent=2)+'\n')
    (destination/'data-build.json').write_text(json.dumps(build, indent=2)+'\n')
    print(json.dumps(build, indent=2), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('destination', type=Path)
    parser.add_argument('--decoder', type=Path, required=True)
    parser.add_argument('--quality', type=int, default=75)
    parser.add_argument('--actor-quality', type=int, default=80)
    parser.add_argument('--reuse-lossless', type=Path, help='Reuse verified unchanged UI from an earlier candidate')
    args = parser.parse_args()
    convert(args.source, args.destination, args.decoder.resolve(), args.quality, args.actor_quality, args.reuse_lossless)
