"""Prepare portable runtime data from accepted repository masters, without model inference."""
import argparse
import json
from pathlib import Path
import shutil
import tempfile
import zipfile

from mission_assets.archive import pack
from pack_actor_animations import pack_profile
from mission_assets.compression import compress_generated_asset, RUNTIME_SUFFIXES, FORMAT

ROOT = Path(__file__).resolve().parents[2]


def prepare(destination, quality, texture_sink=None, animation_sink=None, compressed=True):
    """Stage a fresh distribution tree; never replace a player's runtime or saves."""
    destination = Path(destination).resolve()
    if destination.exists():
        raise ValueError('Use a fresh output directory for CI game data')
    data = destination / 'data'
    profile = ROOT / 'assets/mission-hd-scene/profile.json' if quality == '2k' else None
    report = pack(ROOT / 'assets/mission', data, profile_path=profile,
                  texture_sink=texture_sink, compressed=compressed)
    shutil.copytree(ROOT / 'assets/fonts', data / 'fonts', dirs_exist_ok=True)
    ui = data / 'ui'
    ui.mkdir(exist_ok=True)
    shutil.copy2(ROOT / 'assets/mission-ui/map-view/15000.h1tx', ui / 'map-view.h1tx')
    minimaps = ROOT / 'assets/mission-ui/minimap'
    shutil.copy2(minimaps / 'minimap-frame.h1tx', ui / 'minimap-frame.h1tx')
    shutil.copytree(minimaps / 'runtime', data / 'minimaps', dirs_exist_ok=True)
    animation_count = 0
    if quality == '2k':
        animations = pack_profile(ROOT / 'assets/mission-animations/profile.json',
                                  data / 'textures/animations', resource_sink=animation_sink, compressed=compressed)
        if animations['pending']:
            raise ValueError('Actor animation masters are incomplete')
        animation_count = len(animations['resources'])
        if not report.get('world_ground'):
            raise ValueError('Accepted world ground was not packed')
        config = ('[display]\nwindow_width=1280\nwindow_height=720\n'
                  'render_width=2560\nrender_height=1440\nfilter=linear\n'
                  '[assets]\ntexture_directory=data/textures\ncache_mb=512\n')
    else:
        config = (ROOT / 'h1-mission-pc/mission-pc.ini').read_text(encoding='utf-8')
    storage = dict(report.get('texture_storage', dict(files=0, raw_bytes=0, stored_bytes=0)))
    if compressed:
        if quality == '2k':
            for item in animations['resources']:
                if 'storage' in item:
                    storage['files'] += 1
                    storage['raw_bytes'] += item['storage']['raw_bytes']
                    storage['stored_bytes'] += item['storage']['stored_bytes']
        for path in sorted(data.rglob('*')):
            if path.is_file() and path.suffix in RUNTIME_SUFFIXES:
                with path.open('rb') as source:
                    already_compressed = source.read(4) == b'H1CZ'
                if not already_compressed:
                    item = compress_generated_asset(path)
                    storage['files'] += 1
                    storage['raw_bytes'] += item['raw_bytes']
                    storage['stored_bytes'] += item['stored_bytes']
    (destination / 'mission-pc.ini').write_text(config, encoding='utf-8')
    identity = dict(
        quality=quality, original_data_matches=report['original_data_matches'],
        original_index_matches=report['original_index_matches'],
        texture_count=len(report['native_texture_resource_ids']),
        animation_count=animation_count, runtime_storage=storage,
        runtime_format=FORMAT if compressed else 'legacy-raw')
    (destination / 'data-build.json').write_text(json.dumps(identity, indent=2) + '\n', encoding='utf-8')
    print(f'Ready: {destination} ({quality})')
    return identity


def prepare_archive(destination, quality, archive, compressed=True):
    """Compress complete textures immediately, keeping the 38 GiB raw set off the CI disk."""
    destination, archive = destination.resolve(), archive.resolve()
    report_path = archive.with_suffix('.json')
    if archive.is_relative_to(destination) or archive.exists() or report_path.exists():
        raise ValueError('Use a fresh archive path outside its staging directory')
    archive.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=archive.parent, suffix='.zip.tmp', delete=False) as temporary:
        temporary_path = Path(temporary.name)
    try:
        with zipfile.ZipFile(temporary_path, 'w', compression=zipfile.ZIP_STORED if compressed else zipfile.ZIP_DEFLATED,
                             compresslevel=1, allowZip64=True) as output:
            identity = prepare(destination, quality,
                texture_sink=lambda path, resource: output.write(path, f'data/textures/{resource:05d}.h1tx'),
                animation_sink=lambda path: output.write(path, 'data/textures/animations/' + path.name), compressed=compressed)
            for path in sorted(destination.rglob('*')):
                if path.is_file():
                    relative = path.relative_to(destination).as_posix()
                    if path.suffix in ('.lysav', '.tmp'):
                        raise ValueError('Player saves or partial files must never ship')
                    output.write(path, relative)
            identity.update(files=len(output.infolist()),
                            uncompressed_bytes=sum(item.file_size for item in output.infolist()))
        temporary_path.replace(archive)
        identity['archive_bytes'] = archive.stat().st_size
        report_path.write_text(json.dumps(identity, indent=2) + '\n', encoding='utf-8')
        print(json.dumps(identity, indent=2))
    finally:
        temporary_path.unlink(missing_ok=True)


def main():
    """Build original or full 2K data for all platform packages from the same masters."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--quality', choices=('original', '2k'), default='original')
    parser.add_argument('--archive', type=Path, help='Stream a complete ZIP instead of keeping decoded atlases on disk')
    parser.add_argument('--raw', action='store_true', help='Build legacy uncompressed resources for comparisons only')
    args = parser.parse_args()
    if args.archive:
        prepare_archive(args.out, args.quality, args.archive, compressed=not args.raw)
    else:
        prepare(args.out, args.quality, compressed=not args.raw)


if __name__ == '__main__':
    main()
