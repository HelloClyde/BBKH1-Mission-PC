"""Install SHA-bound accepted native textures without changing saves or game configuration."""

import argparse
import json
from pathlib import Path
import uuid

from merge_surface_profile import copy_immutable
from mission_assets.comfy_batch import atomic_json
from mission_assets.omission_pack import digest
from mission_assets.textures import TEXTURE_HEADER


def protected_inputs(game):
    """Fingerprint the executable, configuration and saves rather than unrelated asset caches."""
    paths = [game / name for name in ('h1_mission.exe', 'SDL2.dll', 'mission-pc.ini')]
    paths += list((game / 'data').glob('*.lysav')) + list((game / 'data').glob('*.txt'))
    return {str(path.relative_to(game)): digest(path) for path in paths if path.is_file()}


def texture_versions(folder, excluded):
    """Track untouched texture identities without reading every previously accepted byte again."""
    return {path.name: (path.stat().st_size, path.stat().st_mtime_ns)
        for path in folder.glob('*.h1tx') if int(path.stem) not in excluded}


def validate_native(candidate, pack, rid, decision):
    """Require current artwork acceptance, the frozen producer identity and its exact native header."""
    receipt_path = candidate / f'completion/{rid:05d}/resource.json'
    receipt_sha = digest(receipt_path)
    if not decision['accepted'] or decision['receipt_sha256'] != receipt_sha:
        raise ValueError('No current artwork acceptance: ' + str(rid))
    receipt = json.loads(receipt_path.read_text(encoding='utf-8'))
    record = receipt['record']
    native = json.loads((pack / f'{rid:05d}.h1tx.json').read_text(encoding='utf-8'))
    source = pack / native['file']
    if native['id'] != rid or native['file'] != f'{rid:05d}.h1tx' or native['receipt_sha256'] != receipt_sha:
        raise ValueError('Native producer identity differs from reviewed artwork')
    expected = TEXTURE_HEADER.pack(b'H1TX', 1, *record['logical'], *record['size'], record['columns'], record['rows'])
    stat = source.stat()
    if stat.st_size != native['bytes'] or stat.st_mtime_ns != native['mtime_ns']:
        raise ValueError('Frozen native producer changed')
    if stat.st_size != TEXTURE_HEADER.size + 4 * record['size'][0] * record['size'][1] * record['columns'] * record['rows']:
        raise ValueError('Native texture length differs from geometry')
    with source.open('rb') as stream:
        if stream.read(TEXTURE_HEADER.size) != expected:
            raise ValueError('Native texture header changed')
    return source, native


def main():
    """Validate every selected file before the first atomic texture replacement; retain replaced versions."""
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('game', 'candidate', 'pack', 'review', 'backup', 'out'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--resources', type=int, nargs='+')
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    game, candidate, pack, backup, out = [path.resolve() for path in (args.game, args.candidate, args.pack, args.backup, args.out)]
    if any(path.is_relative_to(game) for path in (candidate, pack, backup, out)) or game.is_relative_to(pack):
        parser.error('Use separate game, producer, backup and evidence directories')
    review = json.loads(args.review.read_text(encoding='utf-8'))
    if not args.resources:
        index=json.loads((candidate/'candidate-index.json').read_text(encoding='utf-8'))
        if not review.get('complete') or review.get('cohort_only') or not index['all_planned_resources']:
            parser.error('Incomplete review or candidate: select explicitly accepted resource IDs')
        if set(map(int,review['resources']))!={item['id'] for item in index['resources']}:
            parser.error('Full review and candidate coverage differ')
    selected = sorted(set(args.resources or map(int, review['resources'])))
    if not selected or any(str(rid) not in review['resources'] for rid in selected):
        parser.error('Select reviewed resources only')
    before = protected_inputs(game)
    untouched = texture_versions(game / 'data/textures', set(selected))
    versions = [(rid, *validate_native(candidate, pack, rid, review['resources'][str(rid)])) for rid in selected]
    installed = []
    for rid, source, native in versions:
        target = game / 'data/textures' / source.name
        assert target.resolve().is_relative_to((game / 'data/textures').resolve())
        previous_sha = digest(target) if target.exists() else None
        reused = previous_sha == native['sha256']
        if args.apply and not reused:
            if target.exists():
                copy_immutable(target, backup / previous_sha / target.name)
            temporary = target.with_name(target.name + '.' + uuid.uuid4().hex + '.tmp')
            try:
                copy_immutable(source, temporary)
                temporary.replace(target)
            finally:
                temporary.unlink(missing_ok=True)
            if not source.samefile(target) and digest(target) != native['sha256']:
                raise ValueError('Installed texture changed during staging')
        installed.append(dict(id=rid, sha256=native['sha256'], bytes=native['bytes'],
            receipt_sha256=native['receipt_sha256'], previous_sha256=previous_sha, reused=reused))
    if before != protected_inputs(game) or untouched != texture_versions(game / 'data/textures', set(selected)):
        raise ValueError('Unrelated game input or texture changed during install')
    report = dict(applied=args.apply, complete_review=review.get('complete', False), resources=installed,
        preserved_game_inputs=before, preserved_unselected_texture_count=len(untouched),
        installed_native_texture_count=len(list((game / 'data/textures').glob('*.h1tx'))),
        processes_stopped=False, user_saves_unchanged=True, models_used=False)
    atomic_json(out, report)
    print(json.dumps(dict(applied=args.apply, resources=len(installed), reused=sum(item['reused'] for item in installed),
        native_textures=report['installed_native_texture_count'], user_saves_unchanged=True)))


if __name__ == '__main__':
    main()
