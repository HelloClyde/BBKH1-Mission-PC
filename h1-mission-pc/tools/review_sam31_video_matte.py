"""Compare recorded SAM 3.1 masks with earlier sprite alpha without changing assets."""
import argparse
import json
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from mission_assets.comfy_batch import atomic_json
from review_actor_interpolation import checker


def alpha_statistics(reference, candidate):
    """Measure mask agreement; previous masks are comparisons, not labeled truth."""
    old = np.asarray(reference.getchannel('A')) >= 128
    new = np.asarray(candidate.getchannel('A')) >= 128
    intersection = int((old & new).sum())
    return {
        'iou_vs_previous': intersection / max(1, int((old | new).sum())),
        'previous_foreground_retained': intersection / max(1, int(old.sum())),
        'previous_area': int(old.sum()),
        'sam_area': int(new.sum()),
        'sam_bbox': candidate.getchannel('A').getbbox(),
    }


def shared_crop(sequences):
    """Use one union crop for all frames and methods, preserving the animation anchor."""
    boxes = [image.getchannel('A').point(lambda value: 255 if value > 8 else 0).getbbox()
             for sequence in sequences for image in sequence]
    boxes = [box for box in boxes if box]
    width, height = sequences[0][0].size
    return (max(0, min(box[0] for box in boxes) - 12),
            max(0, min(box[1] for box in boxes) - 12),
            min(width, max(box[2] for box in boxes) + 12),
            min(height, max(box[3] for box in boxes) + 12))


def render_frame(case, index, sequences, crop, font):
    """Show RGB, previous alpha, and tracked SAM alpha at exactly the same scale."""
    cell_width, cell_height = 360, 370
    board = Image.new('RGB', (cell_width * 3, cell_height + 64), (28, 30, 34))
    draw = ImageDraw.Draw(board)
    draw.text((12, 8), f'{case["name"]} | frame {index} | same RGB, different mask',
              font=font, fill='white')
    for column, (label, sequence) in enumerate(zip(
            ('RGB before masking', 'Previous alpha', 'SAM 3.1 video tracking'), sequences)):
        panel = checker((cell_width - 2, cell_height), light=True).convert('RGBA')
        image = sequence[index].crop(crop)
        image.thumbnail((cell_width - 12, cell_height - 12), Image.Resampling.LANCZOS)
        panel.alpha_composite(image, ((panel.width - image.width) // 2,
                                     (panel.height - image.height) // 2))
        board.paste(panel.convert('RGB'), (column * cell_width, 64))
        draw.text((column * cell_width + 10, 38), label, font=font, fill=(242, 210, 140))
    return board


def review_case(case_file, candidate_root, output, font):
    """Write numerical comparisons and synchronized visual evidence for one real run."""
    case = json.loads(case_file.read_text())
    folder = candidate_root / case_file.stem
    result = json.loads((folder / 'result.json').read_text())
    rgb = [Image.open(path).convert('RGBA') for path in case['rgb_files']]
    previous = [Image.open(path).convert('RGBA') for path in case['reference_rgba']]
    sam = [Image.open(folder / frame['rgba']).convert('RGBA') for frame in result['frames']]
    assert len(rgb) == len(previous) == len(sam)
    statistics = [dict(frame=index, **alpha_statistics(old, new))
                  for index, (old, new) in enumerate(zip(previous, sam))]
    # Frame zero is omitted consistently, since mask-seeded runs use it as guidance.
    propagated = [v for v in statistics if v['frame'] > 0]
    crop = shared_crop([previous, sam])
    frames = [render_frame(case, index, [rgb, previous, sam], crop, font)
              for index in range(len(rgb))]
    path = output / (case['name'] + '.gif')
    frames[0].save(path, save_all=True, append_images=frames[1:], duration=120,
                   loop=0, optimize=False)
    selected = sorted(set([0, 1, len(frames) // 2, len(frames) - 1]))
    board = Image.new('RGB', (frames[0].width, len(selected) * frames[0].height))
    for row, index in enumerate(selected):
        board.paste(frames[index], (0, row * frames[0].height))
    board.save(output / (case['name'] + '.jpg'), quality=95)
    report = dict(case=case['name'], source_kind=case['source_kind'],
                  prompt_id=result['prompt_id'], frame_count=len(rgb), crop=crop,
                  note='Agreement with previous alpha is not ground-truth accuracy.',
                  seed_method=result['seed_method'],
                  mean_propagated_iou=float(np.mean([v['iou_vs_previous'] for v in propagated])),
                  mean_propagated_retention=float(np.mean([v['previous_foreground_retained'] for v in propagated])),
                  statistics=statistics)
    atomic_json(output / (case['name'] + '.json'), report)
    print(f'{case["name"]}: {len(rgb)} frames, propagated mask agreement {report["mean_propagated_iou"]:.3f}')
    return report


def main():
    """Review existing trials only; no model execution or game asset installation."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--inputs', type=Path, required=True)
    parser.add_argument('--candidates', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--case', nargs='+', help='Review only these case names; retain other recorded reports')
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    font = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 17)
    case_files = sorted(args.inputs.glob('*.json'))
    for path in case_files:
        if not args.case or path.stem in args.case:
            review_case(path, args.candidates, args.out, font)
    reports = [json.loads((args.out / path.name).read_text()) for path in case_files
               if (args.out / path.name).exists()]
    atomic_json(args.out / 'review.json', dict(cases=reports))


if __name__ == '__main__':
    main()
