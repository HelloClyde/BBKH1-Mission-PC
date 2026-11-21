"""Recover disconnected colored foreground that semantic matting can omit from actor poses."""

import numpy as np
from PIL import Image
from scipy import ndimage


def retain_white_background_foreground(rgb, semantic_alpha, minimum_contrast=80):
    """Retain dark feet/weapons omitted on a recorded white input, using only new RGB.

    Recover substantial missing high-contrast cores and their four-pixel optical
    border. A complete semantic matte remains byte-identical; near-white background
    variation and isolated noise cannot initiate recovery.
    """
    if not 0 < minimum_contrast < 255:raise ValueError('Use a foreground contrast between 0 and 255')
    pixels=np.asarray(rgb.convert('RGB'),dtype=np.float32)
    matte=np.asarray(semantic_alpha.convert('L'),dtype=np.uint8)
    if pixels.shape[:2]!=matte.shape:raise ValueError('RGB/matte dimensions differ')
    contrast=255-pixels.min(axis=2)
    strong=ndimage.binary_erosion(contrast>minimum_contrast,iterations=1)
    missing=strong&(matte<128)
    labels,count=ndimage.label(missing)
    counts=np.bincount(labels.ravel(),minlength=count+1);counts[0]=0
    seeds=missing&(counts[labels]>=16)
    if not seeds.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    distance,nearest=ndimage.distance_transform_edt(~seeds,return_indices=True)
    foreground=pixels[tuple(nearest)]-255
    opacity=np.sum((pixels-255)*foreground,axis=2)/np.maximum(np.sum(foreground**2,axis=2),1)
    projected=255+opacity[:,:,None]*foreground
    residual=np.max(np.abs(projected-pixels),axis=2)
    edge=(distance<=4)&(contrast>3)&(residual<20)&(opacity>0)
    supplement=np.zeros(matte.shape,dtype=np.uint8)
    supplement[edge]=np.rint(np.clip(opacity[edge],0,1)*255).astype(np.uint8)
    supplement[seeds]=255
    result=np.maximum(matte,supplement)
    return Image.fromarray(result),dict(added_core_pixels=int(seeds.sum()),
        added_pixels=int((result>matte).sum()),method='Restored RGB white-background contrast plus local optical edge',
        original_mask_used=False,background_rgb=[255,255,255],minimum_contrast=minimum_contrast)


def retain_chromatic_foreground(rgb, semantic_alpha, background=127):
    """Infer missing blood alpha from restored RGB, without consulting any original mask.

    A neutral model-input background has negligible chroma. Large confident colored
    components are foreground even when BiRefNet considers them separate ground.
    Only their four-pixel antialiased border uses a local foreground/background
    projection; neutral background and the remaining semantic matte stay unchanged.
    """
    pixels=np.asarray(rgb.convert('RGB'),dtype=np.float32)
    matte=np.asarray(semantic_alpha.convert('L'),dtype=np.uint8)
    if pixels.shape[:2]!=matte.shape:raise ValueError('RGB/matte dimensions differ')
    chroma=pixels.max(axis=2)-pixels.min(axis=2)
    seeds=(chroma>35)&(pixels.max(axis=2)>40)&(pixels.min(axis=2)<100)
    labels,count=ndimage.label(seeds)
    if not count:return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    counts=np.bincount(labels.ravel());counts[0]=0
    seeds=counts[labels]>=16
    # A one-pixel erosion excludes antialias samples from the opaque color core.
    seeds=ndimage.binary_erosion(seeds,iterations=1)
    if not seeds.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    missing=seeds&(matte<128)
    if not missing.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    # Supplement only components that actually lost foreground. A merely soft
    # semantic edge is not evidence that an otherwise complete actor needs repainting.
    lost_counts=np.bincount(labels[missing],minlength=count+1);lost_counts[0]=0
    seeds &= lost_counts[labels]>=16
    missing=seeds&(matte<128)
    if not missing.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    distance,nearest=ndimage.distance_transform_edt(~seeds,return_indices=True)
    foreground=pixels[tuple(nearest)]-background
    observed=pixels-background
    opacity=np.sum(observed*foreground,axis=2)/np.maximum(np.sum(foreground**2,axis=2),1)
    projected=background+opacity[:,:,None]*foreground
    residual=np.max(np.abs(projected-pixels),axis=2)
    edge=(distance<=4)&(chroma>3)&(residual<20)&(opacity>0)
    supplement=np.zeros(matte.shape,dtype=np.uint8)
    supplement[edge]=np.rint(np.clip(opacity[edge],0,1)*255).astype(np.uint8)
    supplement[seeds]=255
    result=np.maximum(matte,supplement)
    return Image.fromarray(result),dict(added_core_pixels=int(missing.sum()),
        added_pixels=int((result>matte).sum()),method='restored-RGB chroma plus local optical edge',
        original_mask_used=False)


def retain_contrast_background_foreground(rgb, semantic_alpha, background_rgb, minimum_contrast):
    """Recover missing cores and optical borders against an explicitly recorded RGB background.

    Contrast is measured against the new model input background, never an old
    silhouette. Erosion and substantial connected cores reject isolated noise;
    the unchanged semantic matte supplies the rest of the actor.
    """
    background=np.asarray(background_rgb,dtype=np.float32)
    if background.shape!=(3,) or np.any(background<0) or np.any(background>255):
        raise ValueError('Use three valid background color channels')
    if not 0<minimum_contrast<255:raise ValueError('Use a foreground contrast between 0 and 255')
    pixels=np.asarray(rgb.convert('RGB'),dtype=np.float32)
    matte=np.asarray(semantic_alpha.convert('L'),dtype=np.uint8)
    if pixels.shape[:2]!=matte.shape:raise ValueError('RGB/matte dimensions differ')
    contrast=np.max(np.abs(pixels-background),axis=2)
    strong=ndimage.binary_erosion(contrast>minimum_contrast,iterations=1)
    missing=strong&(matte<128)
    labels,count=ndimage.label(missing)
    counts=np.bincount(labels.ravel(),minlength=count+1);counts[0]=0
    seeds=missing&(counts[labels]>=16)
    if not seeds.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    distance,nearest=ndimage.distance_transform_edt(~seeds,return_indices=True)
    foreground=pixels[tuple(nearest)]-background
    opacity=np.sum((pixels-background)*foreground,axis=2)/np.maximum(np.sum(foreground**2,axis=2),1)
    projected=background+opacity[:,:,None]*foreground
    residual=np.max(np.abs(projected-pixels),axis=2)
    edge=(distance<=4)&(contrast>3)&(residual<20)&(opacity>0)
    supplement=np.zeros(matte.shape,dtype=np.uint8)
    supplement[edge]=np.rint(np.clip(opacity[edge],0,1)*255).astype(np.uint8)
    supplement[seeds]=255
    result=np.maximum(matte,supplement)
    return Image.fromarray(result),dict(added_core_pixels=int(seeds.sum()),added_pixels=int((result>matte).sum()),
        method='Restored RGB recorded-background contrast plus local optical edge',original_mask_used=False,
        background_rgb=list(map(int,background_rgb)),minimum_contrast=minimum_contrast)
