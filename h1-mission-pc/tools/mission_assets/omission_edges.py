"""Detect new straight crop-border ink; source alpha is a QA reference, never an output mask."""

import math
import numpy as np
from PIL import Image


def longest_run(values):
    """Measure uninterrupted line length without confusing isolated particles with a border."""
    changes=np.diff(np.concatenate(([0],np.asarray(values,dtype=np.int8),[0])))
    starts=np.flatnonzero(changes==1);ends=np.flatnonzero(changes==-1)
    return int((ends-starts).max()) if len(starts) else 0


def border_streaks(source,candidate):
    """Flag thin generated edge runs absent from the original, allowing one logical pixel of AA.

    The reference only selects suspicious candidates for another model pass. No
    original contour is multiplied into or pasted onto the restored RGBA image.
    """
    original=np.asarray(source.getchannel('A'));restored=np.asarray(candidate.getchannel('A'))
    findings=[]
    for side in ('left','right','top','bottom'):
        before,after=original,restored
        if side in ('top','bottom'):before,after=before.T,after.T
        if side in ('right','bottom'):before,after=before[:,::-1],after[:,::-1]
        length,width=after.shape;scale=length/before.shape[0]
        reference=before[:,:min(2,before.shape[1])].max(axis=1)
        reference=np.asarray(Image.fromarray(reference[:,None]).resize((1,length),Image.Resampling.NEAREST))[:,0]>8
        radius=max(1,math.ceil(scale))
        allowed=np.convolve(np.pad(reference.astype(np.int16),(radius,radius)),np.ones(2*radius+1,dtype=np.int16),'valid')>0
        band=min(width,max(1,round(width/before.shape[1]*.35)))
        edge=after[:,:band].max(axis=1)>8
        inner=after[:,band:min(width,band+max(3,band))]
        interior=inner.max(axis=1)>8 if inner.shape[1] else np.zeros(length,dtype=bool)
        extra=edge & ~interior & ~allowed
        run=longest_run(extra)
        if int(extra.sum())>=max(8,math.ceil(scale*3)) and run>=max(6,math.ceil(scale*2)):
            findings.append(dict(side=side,pixels=int(extra.sum()),longest_run=run,
                                 logical_run=run/scale,source_mask_reapplied=False))
    return findings
