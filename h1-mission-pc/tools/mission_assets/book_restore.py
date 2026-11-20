"""Restore parchment UI with SeedVR and deterministic text, without tracing old glyph pixels."""
import cv2
import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt

from .seedvr import neutral_rgb
from .temporal import inferred_cutout
from .ui_restore import draw_labels, match_ui_palette


def prepare_book_input(original, labels):
    """Remove complete lettering rectangles before inference, including faint stroke edges."""
    rgba=np.asarray(original.convert('RGBA')).copy()
    mask=np.zeros(rgba.shape[:2],np.uint8)
    for text,box,*style in labels:
        x0,y0,x1,y1=box
        mask[max(0,y0-1):min(original.height,y1+1),max(0,x0-1):min(original.width,x1+1)]=255
    # Supply paper colors beyond the silhouette while inpainting. Zero RGB under
    # transparent footer pixels would otherwise bleed a black block into the page.
    valid=(rgba[:,:,3]>=128)&(mask==0)
    if not valid.any():raise ValueError('Book has no unlettered paper')
    _,nearest=distance_transform_edt(~valid,return_indices=True)
    context=rgba[:,:,:3].copy()
    context[rgba[:,:,3]<128]=context[nearest[0],nearest[1]][rgba[:,:,3]<128]
    rgba[:,:,:3]=cv2.inpaint(context,mask,3,cv2.INPAINT_TELEA)
    clean=Image.fromarray(rgba)
    return clean,neutral_rgb(clean)


def book_cutout(rgb):
    """Infer the new paper contour against neutral gray, with decontaminated antialiased edges."""
    pixels=np.asarray(rgb.convert('RGB'),dtype=np.float32)
    distance=np.abs(pixels-127).max(axis=2)
    chroma=pixels.max(axis=2)-pixels.min(axis=2)
    neutral=(distance<32)&(chroma<28)
    # Gray holes in torn paper need not touch the outer frame. Unlike the metal
    # menu, this parchment contains no intentional neutral-gray interior objects.
    background=neutral
    magenta=(pixels[:,:,0]>170)&(pixels[:,:,2]>170)&(pixels[:,:,1]<110)
    background|=magenta
    opaque=~background
    # A book is one connected object. Disconnected colored specks in the neutral
    # padding are inference residue, not paper fragments to carry into the game.
    count,components,stats,_=cv2.connectedComponentsWithStats(opaque.astype(np.uint8),8)
    if count<2:raise ValueError('SeedVR book has no paper component')
    retained=components==(1+int(np.argmax(stats[1:,cv2.CC_STAT_AREA])))
    discarded=opaque & ~retained
    opaque=retained
    background=~opaque
    core=cv2.erode(opaque.astype(np.uint8),np.ones((5,5),np.uint8))>0
    if not background.any() or not core.any():raise ValueError('SeedVR book has no distinguishable background/paper')
    _,nearest=distance_transform_edt(~core,return_indices=True)
    foreground=pixels[nearest[0],nearest[1]]
    delta=foreground-127
    coverage=np.clip(((pixels-127)*delta).sum(axis=2)/np.maximum((delta*delta).sum(axis=2),1),0,1)
    band=(cv2.dilate(opaque.astype(np.uint8),np.ones((5,5),np.uint8))>0)&~core
    alpha=opaque.astype(np.float32)
    alpha[band]=coverage[band]
    alpha[background & ~band]=0
    alpha[discarded]=0
    alpha[neutral|magenta]=0
    alpha=np.rint(alpha*255).astype(np.uint8)
    return inferred_cutout(rgb,Image.fromarray(alpha),127)


def finish_book(rgb, original, clean, labels, font_path):
    """Color-match restored paper and typeset the exact original words at target density."""
    if any(style and style[0]=='traced' for text,box,*style in labels):
        raise ValueError('Book lettering must use a real font, never a traced low-resolution mask')
    paper=match_ui_palette(book_cutout(rgb),clean)
    return draw_labels(paper,original,labels,font_path)
