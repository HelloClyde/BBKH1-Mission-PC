"""Fit the generated hero portraits into accepted HUD6/37 without changing their layout."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil

from PIL import Image, ImageChops, ImageDraw, ImageFilter
from mission_assets.textures import write_profile_texture

SOURCES = {
    6: ('hero', '096111af6e2da1c860884e3abe6266e8a7cfd3853f9730f05f428ae6d0bba1b9'),
    37: ('heroine', 'dc542455e485e545f6993d05cec9d94324c987eb450af844cbbadac6e36b8ea1'),
}
PORTRAIT_BOX = (20, 20, 238, 274)
# The small inward curl on the right belongs to the original gold frame.
APERTURE = [(24, 24), (232, 24), (232, 86), (220, 94), (219, 113),
            (232, 124), (232, 258), (218, 268), (32, 268), (24, 258)]


def sha(path):
    """Hash only an explicit source or output, never the entire asset collection."""
    return hashlib.sha256(path.read_bytes()).hexdigest()


def write_json(path, value):
    """Commit metadata atomically so repacking cannot read half-written JSON."""
    temporary = path.with_suffix('.tmp')
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    temporary.replace(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True, help='Accepted mission-hd-scene directory')
    parser.add_argument('--assets', type=Path, required=True, help='Unmodified original mission directory')
    parser.add_argument('--out', type=Path, required=True, help='New native texture output directory')
    args = parser.parse_args()
    root = args.root.resolve()
    folder = root / 'portraits-20261204'
    args.out.mkdir(parents=True, exist_ok=True)
    profile_path = root / 'profile.json'
    backup = root / 'profile-before-hud-portraits-20261204.json'
    if not backup.exists():
        shutil.copy2(profile_path, backup)
    original_profile = json.loads(backup.read_text(encoding='utf-8'))
    profile = json.loads(profile_path.read_text(encoding='utf-8'))
    entries = {r['id']: r for r in json.loads((args.assets / 'manifest.json').read_text(encoding='utf-8'))['entries']}
    results = []
    for resource_id, (tag, source_key) in SOURCES.items():
        source_path = root / 'tiles' / (source_key + '.png')
        generated_path = folder / (tag + '-generated.png')
        original = Image.open(source_path).convert('RGBA')
        assert original.size == (448, 1022)
        generated = Image.open(generated_path).convert('RGB')
        box = PORTRAIT_BOX
        portrait = generated.resize((box[2] - box[0], box[3] - box[1]), Image.Resampling.LANCZOS)
        layer = original.copy()
        layer.paste(portrait, box[:2])
        mask = Image.new('L', original.size)
        ImageDraw.Draw(mask).polygon(APERTURE, fill=255)
        mask = mask.filter(ImageFilter.GaussianBlur(1.25))
        guard = Image.new('L', original.size)
        ImageDraw.Draw(guard).rectangle((box[0], box[1], box[2]-1, box[3]-1), fill=255)
        mask = ImageChops.multiply(mask, guard)
        mask.save(folder / (tag + '-aperture.png'))
        candidate = Image.composite(layer, original, mask)
        candidate.putalpha(original.getchannel('A'))
        assert candidate.getchannel('A').tobytes() == original.getchannel('A').tobytes()
        difference = ImageChops.difference(candidate.convert('RGB'), original.convert('RGB'))
        changed = difference.getbbox()
        assert changed and changed[0] >= box[0] and changed[1] >= box[1] and changed[2] <= box[2] and changed[3] <= box[3]
        assert not ImageChops.difference(candidate.convert('RGB'), original.convert('RGB')).crop((0, box[3], *original.size)).getbbox()
        output_png = folder / (tag + '-hud.png')
        candidate.save(output_png)
        resource = next(r for r in profile['resources'] if r['id'] == resource_id)
        previous_resource = next(r for r in original_profile['resources'] if r['id'] == resource_id)
        assert (resource['width'], resource['height'], resource['columns'], resource['rows']) == (448, 1022, 1, 1)
        resource['tiles'] = [output_png.relative_to(root).as_posix()]
        output_native = args.out / f'{resource_id:05d}.h1tx'
        with output_native.open('wb') as stream:
            geometry = write_profile_texture(stream, resource, entries[resource_id]['image'], root)
        assert output_native.read_bytes()[32:] == candidate.tobytes('raw', 'BGRA')
        results.append(dict(resource_id=resource_id, character=tag, source=source_key,
                            previous_resource=previous_resource, png=output_png.relative_to(root).as_posix(),
                            source_sha256=sha(source_path), generated_sha256=sha(generated_path),
                            output_sha256=sha(output_png), packed_sha256=sha(output_native),
                            packed_bytes=output_native.stat().st_size, changed_box=changed,
                            alpha_byte_exact=True, outside_portrait_byte_exact=True, geometry=geometry))
    assert all(r == next(v for v in original_profile['resources'] if v['id'] == r['id'])
               for r in profile['resources'] if r['id'] not in SOURCES)
    profile['provenance']['hud_portraits'] = 'portraits-20261204/completion.json'
    write_json(profile_path, profile)
    # Preserve prior source history; only the two HUD recipes gain a new final composition.
    sources_path = root / 'sources.json'
    sources = json.loads(sources_path.read_text(encoding='utf-8'))
    for record in results:
        key = record['source']
        previous = sources[key]
        if previous.get('method') != 'Generated portrait inserted into accepted HUD':
            sources[key] = dict(resource_id=record['resource_id'], slot=0,
                method='Generated portrait inserted into accepted HUD', previous=previous)
        sources[key].update(output_sha256=record['output_sha256'], output_png=record['png'],
                            hud_alpha_preserved=True, portrait_is_opaque=True,
                            generation='portraits-20261204/generation.json')
    write_json(sources_path, sources)
    report = dict(complete=True, method='Built-in image_gen portraits + bounded HUD aperture integration',
                  resources=results, original_assets_modified=False, geometry_changed=False,
                  prompt_record='generation.json', installed=False)
    write_json(folder / 'completion.json', report)
    print(json.dumps(dict(complete=True, resource_ids=list(SOURCES), alpha_preserved=True)))


if __name__ == '__main__':
    main()
