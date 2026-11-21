"""Remove enlarged atlas-gutter contamination without regenerating accepted UI artwork."""
import argparse
import hashlib
import json
from pathlib import Path

import numpy as np
from PIL import Image
from scipy.ndimage import binary_propagation


def digest(path):
    """Fingerprint the exact accepted input or repaired PNG."""
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def physical_region(rectangle, logical_size, physical_size):
    """Select pixel centers inside the original logical sprite rectangle."""
    x, y, width, height = rectangle
    def edge(value, axis):
        return (2 * value * physical_size[axis] + logical_size[axis] - 1) // (2 * logical_size[axis])
    return edge(x, 0), edge(y, 1), edge(x + width, 0), edge(y + height, 1)


def extend_past_gutter(pixels, band, gutter_edges=()):
    """Extend the nearest clean row/column across a straight pale separator at a crop edge.

    Only a one-original-pixel strip is searched. Interior glyphs, highlights, alpha,
    dimensions and sprite anchors are preserved; this is not whole-image denoising.
    """
    output = pixels.copy()
    changes = []
    for name, axis, reverse in [('top', 0, False), ('bottom', 0, True),
                                ('left', 1, False), ('right', 1, True)]:
        view = np.swapaxes(output, 0, axis)
        if reverse:
            view = view[::-1]
        depth = min(band[axis], view.shape[0] - 1)
        rgb = view[:depth, :, :3].astype(np.int16)
        pale = (rgb.min(2) > 165) & ((rgb.max(2) - rgb.min(2)) < 55)
        lines = np.flatnonzero(pale.mean(1) > .6)
        # The generated halo can be brown/grey rather than white. For an actual
        # source separator, extend two physical pixels regardless of its new hue.
        last = min(2, depth) if name in gutter_edges else 0
        if len(lines):last = max(last, int(lines[-1]) + 1)
        if last:
            view[:last] = view[last:last + 1]
            changes.append(dict(edge=name, physical_pixels=last))
    return output, changes


def original_gutter_edges(original, rectangle):
    """Identify only long white separators immediately outside the source crop."""
    x, y, width, height = rectangle
    neighbours = {}
    if y:neighbours['top'] = original[y-1,x:x+width,:3]
    if y+height < len(original):neighbours['bottom'] = original[y+height,x:x+width,:3]
    if x:neighbours['left'] = original[y:y+height,x-1,:3]
    if x+width < original.shape[1]:neighbours['right'] = original[y:y+height,x+width,:3]
    return [name for name, stripe in neighbours.items() if (stripe.min(1) > 240).mean() > .6]


def match_exterior_background(pixels, background):
    """Match generated brown exterior pixels to the actual settings page beneath them.

    The mask is inferred from the new RGB, seeded only at this opaque crop's perimeter.
    Dark frame interiors and gold/white lettering remain outside the brown component.
    """
    rgb = pixels[:, :, :3].astype(np.int16)
    border = np.concatenate([rgb[0], rgb[-1], rgb[:, 0], rgb[:, -1]])
    brown = (border[:, 0] > border[:, 1] * 1.5) & (border[:, 2] < 8) & (border[:, 0] < 85)
    if not brown.any():
        raise ValueError('No generated exterior background samples')
    reference = np.median(border[brown], axis=0)
    eligible = np.abs(rgb - reference).max(2) <= 14
    seeds = np.zeros(eligible.shape, bool)
    seeds[0] = eligible[0]; seeds[-1] = eligible[-1]
    seeds[:, 0] = eligible[:, 0]; seeds[:, -1] = eligible[:, -1]
    mask = binary_propagation(seeds, mask=eligible)
    output = pixels.copy()
    output[mask, :3] = background[mask, :3]
    return output, int(mask.sum())


def main():
    """Write small independent PNG candidates and reproducible input/output records."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--assets', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--inputs', type=Path, help='Retained accepted PNGs before the edge correction')
    parser.add_argument('--regions', type=Path, default=Path(__file__).resolve().parents[2] /
                        'workflows/mission-ui-atlas-regions.json')
    args = parser.parse_args()
    base, out = args.base.resolve(), args.out.resolve()
    if out == base or out.is_relative_to(base):
        parser.error('Use a separate output candidate')
    definitions = json.loads(args.regions.read_text(encoding='utf-8'))
    profile = json.loads((base / 'profile.json').read_text(encoding='utf-8'))
    resources = {item['id']: item for item in profile['resources']}
    def master(rid):
        if args.inputs and (args.inputs/f'{rid:05d}.png').is_file():
            return args.inputs/f'{rid:05d}.png'
        return base / resources[rid]['tiles'][0]
    report = {'method': 'Accepted RGB atlas edge extension and generated exterior background match',
              'new_model_jobs': 0, 'resources': {}}
    for key, rectangles in definitions['resources'].items():
        rid = int(key)
        original = Image.open(args.assets / 'images' / f'{rid:05d}.png').convert('RGBA')
        original_size = original.size
        image = Image.open(master(rid)).convert('RGBA')
        pixels = np.array(image); before = pixels.copy(); records = []
        for index, rectangle in enumerate(rectangles):
            x0, y0, x1, y1 = physical_region(rectangle, original_size, image.size)
            band = [int(np.ceil(image.height / original_size[1])),
                    int(np.ceil(image.width / original_size[0]))]
            gutter_edges = original_gutter_edges(np.array(original), rectangle)
            crop, edges = extend_past_gutter(pixels[y0:y1, x0:x1], band, gutter_edges)
            background_pixels = 0
            for match in definitions['background_matches']:
                if match['resource'] != rid or match['region'] != index:
                    continue
                background = np.array(Image.open(master(match['background_resource'])).convert('RGBA'))
                dx, dy = match['destination']
                xs = ((np.arange(x0, x1) + .5) * original_size[0] / image.width - rectangle[0] + dx)
                ys = ((np.arange(y0, y1) + .5) * original_size[1] / image.height - rectangle[1] + dy)
                xs = (xs * background.shape[1] / 480).astype(int)
                ys = (ys * background.shape[0] / 272).astype(int)
                crop, background_pixels = match_exterior_background(crop, background[ys[:, None], xs])
            pixels[y0:y1, x0:x1] = crop
            records.append(dict(logical_rectangle=rectangle, physical_rectangle=[x0,y0,x1,y1],
                                original_gutter_edges=gutter_edges, repaired_edges=edges,
                                background_matched_pixels=background_pixels))
        assert np.array_equal(before[:, :, 3], pixels[:, :, 3])
        changed = int(np.any(before != pixels, axis=2).sum())
        destination = out / f'{rid:05d}.png'; destination.parent.mkdir(parents=True, exist_ok=True)
        Image.fromarray(pixels).save(destination)
        report['resources'][key] = dict(input=str(master(rid)), input_sha256=digest(master(rid)),
            output_sha256=digest(destination), size=list(image.size), changed_pixels=changed,
            original_logical_size=list(original_size), alpha_unchanged=True, regions=records)
    (out / 'repair.json').write_text(json.dumps(report, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print(json.dumps({key: value['changed_pixels'] for key, value in report['resources'].items()}))


if __name__ == '__main__':
    main()
