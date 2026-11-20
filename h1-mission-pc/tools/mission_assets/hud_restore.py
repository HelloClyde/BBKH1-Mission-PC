"""Preserve original HUD lettering and infer exterior transparency from padded new RGB."""
import cv2
import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt
from .temporal import inferred_cutout


def direct_ui_input(original,padding=16):
    """Composite the complete original, including its inscription, with white context padding."""
    original=original.convert('RGBA')
    padded=Image.new('RGBA',(original.width+padding*2,original.height+padding*2),'white')
    padded.alpha_composite(original,(padding,padding))
    return padded.convert('RGB')


def padded_ui_cutout(restored):
    """Flood only exterior white; retain black panel fill and enclosed white dotted separators."""
    pixels=np.asarray(restored.convert('RGB'),dtype=np.float32)
    white=(255-pixels).max(axis=2)<30
    _,components=cv2.connectedComponents(white.astype(np.uint8),connectivity=8)
    border=np.concatenate((components[0],components[-1],components[:,0],components[:,-1]))
    ids=np.unique(border[border>0]);background=np.isin(components,ids)
    if not background.any():raise ValueError('Padded UI has no exterior white background')
    foreground=~background
    core=cv2.erode(foreground.astype(np.uint8),np.ones((5,5),np.uint8))>0
    if not core.any():raise ValueError('Padded UI has no foreground core')
    _,nearest=distance_transform_edt(~core,return_indices=True)
    interior=pixels[nearest[0],nearest[1]];direction=interior-255
    coverage=np.clip(((pixels-255)*direction).sum(axis=2)/np.maximum((direction**2).sum(axis=2),1),0,1)
    edge=(cv2.dilate(background.astype(np.uint8),np.ones((5,5),np.uint8))>0)&foreground
    alpha=foreground.astype(np.float32);alpha[edge]=coverage[edge]
    return inferred_cutout(restored,Image.fromarray(np.rint(alpha*255).astype(np.uint8)),255)
