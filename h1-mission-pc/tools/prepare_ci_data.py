"""Prepare portable runtime data from accepted repository masters, without model inference."""
import argparse
import json
from pathlib import Path
import shutil

from mission_assets.archive import pack
from pack_actor_animations import pack_profile

ROOT = Path(__file__).resolve().parents[2]


def prepare(destination, quality):
    """Stage a fresh distribution tree; never replace a player's runtime or saves."""
    destination = Path(destination).resolve()
    if destination.exists():
        raise ValueError('Use a fresh output directory for CI game data')
    data = destination / 'data'
    profile = ROOT / 'assets/mission-hd-scene/profile.json' if quality == '2k' else None
    report = pack(ROOT / 'assets/mission', data, profile_path=profile)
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
                                  data / 'textures/animations')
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
    (destination / 'mission-pc.ini').write_text(config, encoding='utf-8')
    (destination / 'data-build.json').write_text(json.dumps(dict(
        quality=quality, original_data_matches=report['original_data_matches'],
        original_index_matches=report['original_index_matches'],
        texture_count=len(report['native_texture_resource_ids']),
        animation_count=animation_count), indent=2) + '\n', encoding='utf-8')
    print(f'Ready: {destination} ({quality})')


def main():
    """Build original or full 2K data for all platform packages from the same masters."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--quality', choices=('original', '2k'), default='original')
    args = parser.parse_args()
    prepare(args.out, args.quality)


if __name__ == '__main__':
    main()
