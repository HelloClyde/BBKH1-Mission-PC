"""Render genuine source/intermediate/source action edges for visual acceptance."""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

from review_actor_interpolation import checker


def main():
    """Generate bounded per-direction review boards without changing any bake result."""
    repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baked', type=Path, required=True)
    parser.add_argument('--profile', type=Path, default=repo / 'assets/mission-hd-scene/profile.json')
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--resources', nargs='+', type=int, required=True)
    parser.add_argument('--directions', nargs='+', type=int, default=[6])
    parser.add_argument('--actions', nargs='+', default=['attack', 'cast'])
    args = parser.parse_args(); args.out.mkdir(parents=True, exist_ok=True)
    font = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 15)
    for resource in args.resources:
        for direction in args.directions:
            folder = args.baked / f'{resource:05d}-d{direction}'
            path = folder / 'result.json'
            if not path.exists(): continue
            result = json.loads(path.read_text()); columns = result['layout']['columns']
            edges = [edge for edge in result['edges'] if edge['action'] in args.actions]
            if not edges: continue
            board = Image.new('RGB', (1100, len(edges) * 240), '#202226')
            draw = ImageDraw.Draw(board)
            for row, edge in enumerate(edges):
                poses = [Image.open(args.profile.parent / result['source_files'][index % columns]).convert('RGBA')
                         for index in [edge['before'], edge['after']]]
                intermediates = [Image.open(folder / frame['file']).convert('RGBA') for frame in edge['frames']]
                images = [poses[0], *intermediates, poses[1]]
                boxes = [image.getchannel('A').getbbox() for image in images]
                boxes = [box for box in boxes if box]
                crop = (min(b[0] for b in boxes)-8, min(b[1] for b in boxes)-8,
                        max(b[2] for b in boxes)+8, max(b[3] for b in boxes)+8)
                for column, image in enumerate(images):
                    panel = checker((218, 210), light=True).convert('RGBA')
                    image = image.crop(crop); image.thumbnail((212, 204), Image.Resampling.LANCZOS)
                    panel.alpha_composite(image, ((panel.width-image.width)//2, (panel.height-image.height)//2))
                    board.paste(panel.convert('RGB'), (column*220, row*240+28))
                status = 'AUTO PASS' if edge['accepted'] else 'FLAG '+','.join(edge['review_reasons'])
                draw.text((8,row*240+5),f'{resource} d{direction} {edge["action"]} {edge["before"]%columns}->{edge["after"]%columns} | {status}',font=font,fill='white')
            board.save(args.out/f'{resource:05d}-d{direction}.jpg',quality=94)
            print(f'Review {resource} d{direction}: {len(edges)} edges')


if __name__ == '__main__': main()
