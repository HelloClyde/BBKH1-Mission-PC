"""Store large manual runtime builds in a draft Release instead of Actions artifact storage."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess

MAX_ASSET_BYTES = 1_900_000_000


def stage_assets(archive, report, destination, chunk_bytes=MAX_ASSET_BYTES):
    """Split only oversized archives, include checksums and retain the original archive and report."""
    archive, report, destination = Path(archive), Path(report), Path(destination)
    if not archive.is_file() or not report.is_file() or destination.exists() or chunk_bytes < 1 or chunk_bytes > MAX_ASSET_BYTES:
        raise ValueError('Use existing inputs, a fresh staging directory and a valid part size')
    destination.mkdir(parents=True)
    size, digest, parts, assets = archive.stat().st_size, hashlib.sha256(), [], []
    if not size:
        raise ValueError('Archive is empty')
    with archive.open('rb') as source:
        if size <= chunk_bytes:
            while chunk := source.read(1048576):
                digest.update(chunk)
            parts.append(dict(file=archive.name, bytes=size, sha256=digest.hexdigest()))
            assets.append(archive)
        else:
            remaining, number = size, 1
            while remaining:
                path = destination/f'{archive.name}.{number:03d}'
                part_bytes, part_hash = min(remaining, chunk_bytes), hashlib.sha256()
                with path.open('wb') as output:
                    written = 0
                    while written < part_bytes:
                        chunk = source.read(min(1048576, part_bytes-written))
                        if not chunk:
                            raise ValueError('Archive changed during staging')
                        output.write(chunk)
                        part_hash.update(chunk)
                        digest.update(chunk)
                        written += len(chunk)
                parts.append(dict(file=path.name, bytes=part_bytes, sha256=part_hash.hexdigest()))
                assets.append(path)
                remaining -= part_bytes
                number += 1
            helper = destination/'join_release_archive.py'
            shutil.copy2(Path(__file__).with_name(helper.name), helper)
            assets.append(helper)
            license_path = destination/'join_release_archive.LICENSE.txt'
            shutil.copy2(Path(__file__).resolve().parents[2]/'LICENSE', license_path)
            assets.append(license_path)
    manifest = destination/'download-manifest.json'
    manifest.write_text(json.dumps(dict(archive=archive.name, bytes=size, sha256=digest.hexdigest(), parts=parts), indent=2)+'\n', encoding='utf-8')
    assets.extend((manifest, report))
    return assets


def publish(assets, repository, tag, commit, quality, notes_directory):
    """Create or resume this run's draft; never replace assets in a published release."""
    base = ['gh', 'release']
    result = subprocess.run(base+['view', tag, '--repo', repository, '--json', 'isDraft'], capture_output=True, text=True)
    if result.returncode == 0:
        if not json.loads(result.stdout)['isDraft']:
            raise ValueError('Refusing to modify an already published release')
    elif 'release not found' in result.stderr.lower():
        notes = Path(notes_directory)/'release-notes.md'
        notes.write_text('完整 2K 运行数据，保留源素材与所有动画帧。\n\n'
                         '下载数据 ZIP 和相邻 JSON。若有 `.zip.001` 等分片，请下载全部分片、'
                         '`download-manifest.json` 和 `join_release_archive.py`，再运行：\n\n'
                         '`python join_release_archive.py download-manifest.json --out H1-Mission-2K-runtime-data.zip`\n\n'
                         '合并工具会校验各分片及完整 ZIP 的 SHA256。草稿由维护者审核后发布。\n', encoding='utf-8')
        subprocess.run(base+['create', tag, '--repo', repository, '--draft', '--target', commit,
                            '--title', f'H1 Mission runtime data ({quality})', '--notes-file', str(notes)], check=True)
    else:
        raise RuntimeError('Cannot inspect draft Release: '+result.stderr.strip())
    subprocess.run(base+['upload', tag, '--repo', repository, '--clobber']+[str(path) for path in assets], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for field in ('archive', 'report', 'out'):
        parser.add_argument('--'+field, type=Path, required=True)
    for field in ('repo', 'tag', 'commit'):
        parser.add_argument('--'+field, required=True)
    parser.add_argument('--quality', choices=('2k', '2k-compact'), required=True)
    args = parser.parse_args()
    files = stage_assets(args.archive, args.report, args.out)
    publish(files, args.repo, args.tag, args.commit, args.quality, args.out)
