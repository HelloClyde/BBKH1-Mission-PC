"""Separate fixed UI lettering from restored artwork and infer its new white-background matte."""
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageFont


def label_regions(definitions, resource_id):
    """Resolve shared inventory labels without changing the original art coordinates."""
    labels = definitions.get(str(resource_id), [])
    while isinstance(labels, str):
        labels = definitions[labels]
    return labels


def label_mask(image, labels):
    """Select the original text colors only inside its explicit logical label boxes."""
    rgb = np.asarray(image.convert('RGB'))
    mask = np.zeros(rgb.shape[:2], np.uint8)
    for text, box, *style in labels:
        x0,y0,x1,y1 = box
        pixels = rgb[y0:y1,x0:x1].astype(np.int16)
        kind = style[0] if style else 'gold'
        if kind in ('dark','traced','muted'):
            selected = pixels.max(axis=2) < (115 if kind != 'muted' else 140)
        elif kind == 'white':
            selected = pixels.min(axis=2) > 175
        else:
            selected = (pixels[:,:,0]>140) & (pixels[:,:,1]>100) & (pixels[:,:,2]<110)
        mask[y0:y1,x0:x1] |= selected.astype(np.uint8)*255
    return cv2.dilate(mask,np.ones((3,3),np.uint8))


def prepare_ui_input(original, labels):
    """Remove static lettering before AI refinement; it is redrawn from explicit source text."""
    rgba = np.asarray(original.convert('RGBA'))
    rgb = np.asarray(original.convert('RGB'))
    mask = label_mask(original,labels)
    cleaned = cv2.inpaint(rgb,mask,3,cv2.INPAINT_TELEA)
    result = Image.fromarray(np.dstack((cleaned,rgba[:,:,3])))
    white = Image.new('RGBA',original.size,'white')
    white.alpha_composite(result)
    return white.convert('RGB')


def erase_label_residue(restored, original, labels):
    """Remove old glyph-edge remnants before deterministic text, including ink beyond its nominal box."""
    expanded=[]
    for text,box,*style in labels:
        x0,y0,x1,y1=box
        expanded.append([text,[max(0,x0-3),max(0,y0-1),min(original.width,x1+3),min(original.height,y1+1)],*style])
    mask=label_mask(original,expanded)
    mask=cv2.resize(mask,restored.size,interpolation=cv2.INTER_NEAREST)
    mask=cv2.dilate(mask,np.ones((3,3),np.uint8))
    rgb=np.asarray(restored.convert('RGB'))
    cleaned=cv2.inpaint(rgb,mask,5,cv2.INPAINT_TELEA)
    # Black labels require their original bright brass plate, not a darkened generated patch.
    lab=cv2.cvtColor(cleaned.astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    source_rgb=np.asarray(original.convert('RGB'))
    source_lab=cv2.cvtColor(source_rgb.astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    sx,sy=restored.width/original.width,restored.height/original.height
    for text,box,*style in labels:
        if not style or style[0]!='dark':continue
        x0,y0,x1,y1=box
        native=source_rgb[y0:y1,x0:x1].astype(np.float32)
        brass=(native[:,:,0]>100)&(native[:,:,1]>70)&(native[:,:,1]>native[:,:,2]*1.2)
        if brass.sum()<16:continue
        target=np.median(source_lab[y0:y1,x0:x1][brass],axis=0)
        left,top,right,bottom=[round(v*(sx if i%2==0 else sy)) for i,v in enumerate(box)]
        region=lab[top:bottom,left:right]
        delta=np.clip(target-np.median(region.reshape(-1,3),axis=0),[-24,-20,-20],[24,20,20])
        yy,xx=np.mgrid[:bottom-top,:right-left]
        weight=np.clip(np.minimum.reduce([xx+1,right-left-xx,yy+1,bottom-top-yy])/3,0,1)
        region+=delta*weight[:,:,None]
    lab[:,:,0]=np.clip(lab[:,:,0],0,100)
    return Image.fromarray(np.clip(np.rint(cv2.cvtColor(lab,cv2.COLOR_LAB2RGB)*255),0,255).astype(np.uint8))


def ui_matte(restored, original, size):
    """Find connected new white regions using interior layout seeds, not an enlarged old alpha."""
    rgb = np.asarray(restored.convert('RGB').resize(size,Image.Resampling.LANCZOS))
    source_alpha = np.asarray(original.getchannel('A'))
    seeds = cv2.erode((source_alpha<8).astype(np.uint8),np.ones((3,3),np.uint8))
    seeds = cv2.resize(seeds,size,interpolation=cv2.INTER_NEAREST)>0
    distance = (255-rgb.astype(np.int16)).max(axis=2)
    white = (distance<42).astype(np.uint8)
    _,components = cv2.connectedComponents(white,connectivity=8)
    ids = np.unique(components[seeds & (white>0)])
    background = np.isin(components,ids[ids>0])
    # Subpixel edges are inferred from the new RGB around those connected white regions.
    near = cv2.dilate(background.astype(np.uint8),np.ones((3,3),np.uint8))>0
    alpha = np.full(distance.shape,255,np.uint8)
    alpha[background]=0
    alpha[near & ~background]=np.clip(distance[near & ~background]*255/100,0,255).astype(np.uint8)
    result = np.dstack((rgb,alpha))
    partial = (alpha>0)&(alpha<255)
    if partial.any():
        a=alpha[partial,None]/255
        result[partial,:3]=np.clip(np.rint((rgb[partial].astype(np.float32)-255*(1-a))/a),0,255).astype(np.uint8)
    result[alpha==0]=0
    return Image.fromarray(result)


def fitted_text(text, size, font_path, style='gold'):
    """Rasterize outlined text directly at the target pixel size with deterministic content."""
    width,height=size
    colors={'gold':((238,207,25,255),(74,47,10,255)),
            'white':((250,247,230,255),(70,49,20,255)),
            'dark':((30,21,8,255),(30,21,8,255)),
            'muted':((55,57,55,255),(30,30,24,255))}
    fill,stroke=colors[style]
    font=ImageFont.truetype(str(font_path),max(8,height))
    outline=max(0,round(height*.025))
    bbox=font.getbbox(text,stroke_width=outline)
    layer=Image.new('RGBA',(max(1,bbox[2]-bbox[0]),max(1,bbox[3]-bbox[1])))
    ImageDraw.Draw(layer).text((-bbox[0],-bbox[1]),text,font=font,fill=fill,stroke_width=outline,stroke_fill=stroke)
    return layer.resize((width,height),Image.Resampling.LANCZOS)


def traced_lettering(original, box, size):
    """Reconstruct the original handwriting with a smooth distance field, including thin strokes."""
    pixels=np.asarray(original.convert('RGB').crop(box))
    mask=(pixels.max(axis=2)<115).astype(np.uint8)*255
    # A one-pixel stroke has a degenerate contour; polygon filling would drop it.
    padded=np.pad(mask,1)
    signed=(cv2.distanceTransform(padded,cv2.DIST_L2,cv2.DIST_MASK_PRECISE)-
            cv2.distanceTransform(255-padded,cv2.DIST_L2,cv2.DIST_MASK_PRECISE))[1:-1,1:-1]
    field=cv2.resize(signed,size,interpolation=cv2.INTER_CUBIC)
    scale=min(size[0]/mask.shape[1],size[1]/mask.shape[0])
    coverage=Image.fromarray(np.rint(np.clip(field*scale+.5,0,1)*255).astype(np.uint8))
    layer=Image.new('RGBA',size,(35,25,12,255));layer.putalpha(coverage)
    return layer


def draw_labels(image, original, labels, font_path):
    """Restore fixed labels within their original rectangles after artwork and alpha are ready."""
    result=image.convert('RGBA')
    sx,sy=result.width/original.width,result.height/original.height
    for text,box,*style in labels:
        if len(style)>1 and style[1]=='dynamic':continue
        left,top,right,bottom=[round(v*(sx if i%2==0 else sy)) for i,v in enumerate(box)]
        kind=style[0] if style else 'gold'
        layer=(traced_lettering(original,box,(right-left,bottom-top)) if kind=='traced' else
               fitted_text(text,(right-left,bottom-top),font_path,kind))
        result.alpha_composite(layer,(left,top))
    return result


def match_ui_palette(candidate, original):
    """Correct foreground gold and other colors separately, leaving alpha and texture untouched."""
    pixels=np.array(candidate.convert('RGBA'))
    reference=np.array(original.convert('RGBA'))
    a=cv2.cvtColor(pixels[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    b=cv2.cvtColor(reference[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    def gold(rgb):
        c=rgb.astype(np.float32)
        return (c[:,:,0]>c[:,:,1]*1.03)&(c[:,:,1]>c[:,:,2]*1.25)&(c[:,:,1]>45)
    foreground=pixels[:,:,3]>200; source_foreground=reference[:,:,3]>200
    ag,bg=gold(pixels),gold(reference)
    result=a.copy()
    for is_gold in [True,False]:
        mask=foreground&(ag if is_gold else ~ag)&(a[:,:,0]>5)
        target=source_foreground&(bg if is_gold else ~bg)&(b[:,:,0]>5)
        if mask.sum()<16 or target.sum()<16:continue
        delta=b[target].mean(axis=0)-a[mask].mean(axis=0)
        delta=np.clip(delta,[-6,-18,-18],[6,18,18])
        selection=foreground&(ag if is_gold else ~ag)
        result[selection]+=delta
    result[:,:,0]=np.clip(result[:,:,0],0,100)
    pixels[:,:,:3]=np.clip(np.rint(cv2.cvtColor(result,cv2.COLOR_LAB2RGB)*255),0,255).astype(np.uint8)
    pixels[pixels[:,:,3]==0]=0
    return Image.fromarray(pixels)


def ending_lettering(original, size, font_path, lines):
    """Re-typeset the exact original ending lines in their detected original ink rectangles."""
    alpha=np.asarray(original.getchannel('A'))
    occupied=alpha.max(axis=1)>0
    runs=[];start=None
    for row,value in enumerate([*occupied,False]):
        if value and start is None:start=row
        elif not value and start is not None:
            xs=np.nonzero(alpha[start:row]>0)[1]
            runs.append((int(xs.min()),start,int(xs.max())+1,row));start=None
    if len(runs)!=len(lines):raise ValueError(f'Ending line count: {len(runs)} != {len(lines)}')
    output=Image.new('RGBA',size)
    sx,sy=size[0]/original.width,size[1]/original.height
    for text,(x0,y0,x1,y1) in zip(lines,runs):
        box=(round(x0*sx),round(y0*sy),round(x1*sx),round(y1*sy))
        output.alpha_composite(fitted_text(text,(box[2]-box[0],box[3]-box[1]),font_path,'white'),(box[0],box[1]))
    return output


def vector_slot_frame(original, size):
    """Rebuild the original 30x30 three-band chamfered slot frame at actual pixel density."""
    if original.size!=(30,30):raise ValueError('Unexpected logical slot-frame geometry')
    supersample=4
    canvas=Image.new('RGBA',(size[0]*supersample,size[1]*supersample))
    draw=ImageDraw.Draw(canvas)
    sx,sy=canvas.width/30,canvas.height/30
    for band in range(3):
        start,end,corner=band,30-band,3-band
        points=[(start+corner,start),(end-corner,start),(end,start+corner),(end,end-corner),
                (end-corner,end),(start+corner,end),(start,end-corner),(start,start+corner)]
        color=original.convert('RGB').getpixel((15,band))
        draw.polygon([(x*sx,y*sy) for x,y in points],fill=(*color,255))
    draw.rectangle((round(3*sx),round(3*sy),round(27*sx)-1,round(27*sy)-1),fill=(0,0,0,0))
    result=np.array(canvas.resize(size,Image.Resampling.LANCZOS))
    result[result[:,:,3]==0]=0
    return Image.fromarray(result)
