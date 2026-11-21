"""Recover disconnected red foreground that semantic matting can omit from actor poses."""

import numpy as np
from PIL import Image
from scipy import ndimage


def retain_red_foreground(rgb, semantic_alpha, background=127):
    """Infer missing blood alpha from restored RGB, without consulting any original mask.

    A neutral model-input background has negligible red chroma. Large confident red
    components are foreground even when BiRefNet considers them separate ground.
    Only their four-pixel antialiased border uses a local foreground/background
    projection; neutral background and the remaining semantic matte stay unchanged.
    """
    pixels=np.asarray(rgb.convert('RGB'),dtype=np.float32)
    matte=np.asarray(semantic_alpha.convert('L'),dtype=np.uint8)
    if pixels.shape[:2]!=matte.shape:raise ValueError('RGB/matte dimensions differ')
    red=pixels[:,:,0]-np.maximum(pixels[:,:,1],pixels[:,:,2])
    seeds=(red>45)&(pixels[:,:,0]>55)&(np.maximum(pixels[:,:,1],pixels[:,:,2])<100)
    labels,count=ndimage.label(seeds)
    if not count:return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    counts=np.bincount(labels.ravel());counts[0]=0
    seeds=counts[labels]>=16
    # A one-pixel erosion excludes antialias samples from the opaque color core.
    seeds=ndimage.binary_erosion(seeds,iterations=1)
    if not seeds.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    missing=seeds&(matte<250)
    if not missing.any():return semantic_alpha.copy(),dict(added_core_pixels=0,added_pixels=0)
    distance,nearest=ndimage.distance_transform_edt(~seeds,return_indices=True)
    foreground=pixels[tuple(nearest)]-background
    observed=pixels-background
    opacity=np.sum(observed*foreground,axis=2)/np.maximum(np.sum(foreground**2,axis=2),1)
    projected=background+opacity[:,:,None]*foreground
    residual=np.max(np.abs(projected-pixels),axis=2)
    edge=(distance<=4)&(red>3)&(residual<20)&(opacity>0)
    supplement=np.zeros(matte.shape,dtype=np.uint8)
    supplement[edge]=np.rint(np.clip(opacity[edge],0,1)*255).astype(np.uint8)
    supplement[seeds]=255
    result=np.maximum(matte,supplement)
    return Image.fromarray(result),dict(added_core_pixels=int(missing.sum()),
        added_pixels=int((result>matte).sum()),method='restored-RGB red chroma plus local optical edge',
        original_mask_used=False)
