"""Render synchronized original/2x/4x animation comparisons,retaining each action's duration."""
import argparse
import json
import math
from pathlib import Path

import imageio_ffmpeg
import numpy as np
from PIL import Image, ImageDraw, ImageFont


def checker(size, light=False):
    """Use a fixed comparison background to expose transparent edge artifacts."""
    image = Image.new('RGB', size, (224, 224, 224) if light else (42, 44, 48))
    draw = ImageDraw.Draw(image)
    for y in range(0, size[1], 16):
        for x in range(0, size[0], 16):
            if (x // 16 + y // 16) % 2:
                draw.rectangle((x,y,x+15,y+15),fill=(240,240,240) if light else (59,61,65))
    return image


def action_images(root, profile_root, result, compare_with=None):
    """Keep a shared crop,anchor and scale across source and all interpolation levels."""
    original = [Image.open(profile_root / path).convert('RGBA') for path in result['source_files']]
    variants = {1: original}
    for multiplier in (2, 4):
        model_root = compare_with if compare_with and multiplier == 4 else root
        factor = 2 if compare_with and multiplier == 4 else multiplier
        folder = model_root / f'{result["resource"]:05d}-d{result["direction"]}-{result["action"]}-x{factor}'
        candidate = json.loads((folder / 'result.json').read_text())
        variants[multiplier] = [Image.open(folder / frame['file']).convert('RGBA') for frame in candidate['frames']]
    boxes = [image.getchannel('A').point(lambda p:255 if p>4 else 0).getbbox()
             for images in variants.values() for image in images]
    boxes = [box for box in boxes if box]
    crop = (max(0,min(box[0] for box in boxes)-10),max(0,min(box[1] for box in boxes)-10),
            min(original[0].width,max(box[2] for box in boxes)+10),min(original[0].height,max(box[3] for box in boxes)+10))
    scale = min(360/(crop[2]-crop[0]),270/(crop[3]-crop[1]))
    rendered = {}
    for multiplier, images in variants.items():
        rendered[multiplier] = [image.crop(crop).resize((round((crop[2]-crop[0])*scale),round((crop[3]-crop[1])*scale)),Image.Resampling.LANCZOS)
                                for image in images]
    return rendered, crop


def main():
    """Save independent review media; do not change accepted atlases or run models."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--trials',type=Path,required=True)
    parser.add_argument('--profile-root',type=Path,required=True)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--compare-with',type=Path,help='Compare source/Lite2x/another model2x instead of source/2x/4x')
    args=parser.parse_args();args.out.mkdir(parents=True,exist_ok=True)
    results=json.loads(args.trials.read_text())['results'];root=args.trials.parent
    font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',18)
    names={3001:'Male hero',3100:'Female hero',3311:'Frog enemy',3316:'Spear enemy'}
    reports=[]
    for resource in sorted({r['resource'] for r in results}):
        source={action:next(r for r in results if r['resource']==resource and r['action']==action) for action in ('walk','attack')}
        primary_label=Path(source['walk']['model']).stem.replace('rife_v','RIFE ').replace('_',' ')
        secondary_label=primary_label
        if args.compare_with:
            sample=args.compare_with/f'{resource:05d}-d{source["walk"]["direction"]}-walk-x2/result.json'
            secondary_label=Path(json.loads(sample.read_text())['model']).stem.replace('rife_v','RIFE ').replace('_',' ')
        sequences={};crops={}
        for action,result in source.items():sequences[action],crops[action]=action_images(root,args.profile_root,result,args.compare_with)
        steps=math.lcm(*(len(sequences[action][1])*4 for action in sequences))
        frames=[]
        for step in range(steps):
            board=Image.new('RGB',(1200,640),(24,26,29));draw=ImageDraw.Draw(board)
            draw.text((16,8),f'{names.get(resource,str(resource))} {resource} | SAME duration | original key poses preserved',font=font,fill='white')
            for row,action in enumerate(('walk','attack')):
                for column,multiplier in enumerate((1,2,4)):
                    cell=checker((398,280),light=row==1)
                    sequence=sequences[action][multiplier]
                    local=step%(len(sequences[action][1])*4)
                    factor = 2 if args.compare_with and multiplier == 4 else multiplier
                    index=local*factor//4
                    index=index%len(sequence) if source[action]['loop'] else min(index,len(sequence)-1)
                    image=sequence[index]
                    cell.paste(image,((398-image.width)//2,(280-image.height)//2),image)
                    x=column*400;y=60+row*290
                    label = 'Original' if multiplier == 1 else (secondary_label+' 2x' if args.compare_with and multiplier == 4 else primary_label+f' {multiplier}x')
                    board.paste(cell,(x,y));draw.text((x+12,y-24),f'{action.title()} | '+label,font=font,fill=(240,206,130))
            frames.append(board)
        stem=f'{resource:05d}-'+('models-comparison' if args.compare_with else 'comparison')
        writer=imageio_ffmpeg.write_frames(str(args.out/(stem+'.mp4')),frames[0].size,fps=50,codec='libx264',
            output_params=['-crf','16','-pix_fmt','yuv420p'],macro_block_size=1,ffmpeg_log_level='error')
        writer.send(None)
        for frame in frames:writer.send(np.asarray(frame))
        writer.close()
        sample=Image.new('RGB',(600,320*8))
        for index in range(8):sample.paste(frames[index*(len(frames)-1)//7].resize((600,320)),(0,index*320))
        palette=sample.quantize(colors=256)
        gifs=[frame.quantize(palette=palette,dither=Image.Dither.NONE) for frame in frames]
        gifs[0].save(args.out/(stem+'.gif'),save_all=True,append_images=gifs[1:],duration=20,loop=0,optimize=False,disposal=2)
        frames[min(7,len(frames)-1)].save(args.out/(stem+'.jpg'),quality=95)
        report=dict(resource=resource,preview_frames=len(frames),fps=50,duration_ms=steps*20,
                    original_pose_ms=80,walk_crop=crops['walk'],attack_crop=crops['attack'],same_action_durations=True,
                    column_rates=[1,2,2] if args.compare_with else [1,2,4])
        reports.append(report)
        print('Rendered '+stem+': '+str(steps)+' synchronized frames',flush=True)
    (args.out/'review.json').write_text(json.dumps(reports,indent=2)+'\n')


if __name__=='__main__':
    main()
