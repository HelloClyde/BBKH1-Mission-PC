"""Join large Release download parts and verify every part and the complete original archive."""
import argparse
import hashlib
import json
from pathlib import Path
import tempfile


def join(manifest, destination):
    """Publish a verified archive atomically, preserving existing downloads on any error."""
    manifest, destination = Path(manifest), Path(destination)
    if destination.exists():
        raise ValueError('Output already exists; choose a fresh destination')
    identity = json.loads(manifest.read_text(encoding='utf-8'))
    if not identity['parts']:
        raise ValueError('Empty archive parts')
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as output:
        temporary = Path(output.name)
        whole, total = hashlib.sha256(), 0
        try:
            for item in identity['parts']:
                name = item['file']
                if Path(name).name != name or name in ('.', '..') or '\\' in name:
                    raise ValueError('Invalid part name')
                digest, size = hashlib.sha256(), 0
                with (manifest.parent/name).open('rb') as source:
                    while chunk := source.read(1048576):
                        output.write(chunk)
                        whole.update(chunk)
                        digest.update(chunk)
                        size += len(chunk)
                if size != item['bytes'] or digest.hexdigest() != item['sha256']:
                    raise ValueError('Damaged or missing part: '+name)
                total += size
            if total != identity['bytes'] or whole.hexdigest() != identity['sha256']:
                raise ValueError('Complete archive checksum mismatch')
            output.close()
            temporary.replace(destination)
        finally:
            output.close()
            temporary.unlink(missing_ok=True)
    return total


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    print('Verified archive bytes:', join(args.manifest, args.out))
