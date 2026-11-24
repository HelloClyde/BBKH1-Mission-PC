"""Build a fresh compressed game distribution from an existing generated runtime tree."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import tempfile
from mission_assets.compression import compress_asset, decompress_asset, RUNTIME_SUFFIXES, HEADER, FORMAT


def convert(source, destination):
    """Copy configs and base data, compress generated materials, and never copy player saves."""
    source, destination = source.resolve(), destination.resolve()
    if destination.exists() or destination.is_relative_to(source):
        raise ValueError('Use a fresh output directory outside the source distribution')
    if not (source / 'data/DataLib.dat').is_file():
        raise ValueError('Input must be a generated runtime distribution, not editable masters')
    destination.mkdir(parents=True)
    resources = {}
    files = sorted(path for path in (source / 'data').rglob('*') if path.is_file())
    files += [p for p in [source / 'mission-pc.ini', source / 'data-build.json'] if p.is_file()]
    raw_total = stored_total = written = 0
    for path in files:
        if path.suffix.lower() in ('.lysav', '.sav', '.tmp', '.log', '.bmp'):
            continue
        relative = path.relative_to(source)
        target = destination / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        if path.suffix in RUNTIME_SUFFIXES:
            with path.open('rb') as stream:
                header = stream.read(HEADER.size)
            if header[:4] == b'H1CZ' and HEADER.unpack(header)[1] == 2:
                shutil.copy2(path, target)
                info = dict(raw_bytes=HEADER.unpack(header)[4], stored_bytes=target.stat().st_size,
                            format=FORMAT, copied=True)
            elif header[:4] == b'H1CZ':
                with tempfile.NamedTemporaryFile(dir=target.parent, suffix=path.suffix, delete=False) as temporary:
                    raw_path = Path(temporary.name)
                try:
                    decompress_asset(path, raw_path)
                    info = compress_asset(raw_path, target)
                finally:
                    raw_path.unlink(missing_ok=True)
            else:
                info = compress_asset(path, target)
            resources[relative.as_posix()] = info
            raw_total += info['raw_bytes']
        else:
            shutil.copy2(path, target)
            raw_total += path.stat().st_size
        stored_total += target.stat().st_size
        written += 1
    # Runtime lookup uses the inner headers. These manifests also describe physical files accurately.
    for manifest in [destination / 'data/textures/manifest.json', destination / 'data/textures/animations/manifest.json']:
        if not manifest.is_file():
            continue
        content = json.loads(manifest.read_text(encoding='utf-8'))
        for item in content.get('textures', content.get('resources', [])):
            name = item.get('file', f'{item.get("id",0):05d}.h1tx')
            path = manifest.parent / name
            info = resources.get(path.relative_to(destination).as_posix())
            if info:
                item['storage'] = info
                if 'bytes' in item:
                    item['bytes'] = path.stat().st_size
                    item['sha256'] = hashlib.file_digest(path.open('rb'), 'sha256').hexdigest()
        manifest.write_text(json.dumps(content, indent=2) + '\n', encoding='utf-8')
    identity_path = destination / 'data-build.json'
    if identity_path.is_file():
        identity = json.loads(identity_path.read_text(encoding='utf-8'))
        identity.update(runtime_format=FORMAT, runtime_storage=dict(files=len(resources),
            raw_bytes=sum(item['raw_bytes'] for item in resources.values()),
            stored_bytes=sum(item['stored_bytes'] for item in resources.values())))
        identity_path.write_text(json.dumps(identity, indent=2) + '\n', encoding='utf-8')
    stored_total = sum(p.stat().st_size for p in destination.rglob('*') if p.is_file())
    report = dict(format='h1-runtime-compressed-v1', files=written, compressed_resources=len(resources),
                  raw_bytes=raw_total, installed_bytes=stored_total, lossless=True,
                  resources=resources)
    (destination / 'compression-build.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k!='resources'}, indent=2))
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    convert(args.source, args.out)
