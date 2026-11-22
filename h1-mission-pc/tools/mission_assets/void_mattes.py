"""Recover a known background opening mistakenly retained by semantic matting."""
import numpy as np
from PIL import Image
from scipy import ndimage


def recover_background_void(rgb, rgba, seed, region, background=(127,127,127), threshold=12, edge_radius=3):
    """Infer one seeded RGB background component and its optical edge; never read an old sprite mask.

    The explicit loose region protects unrelated gray stone/paint. Existing foreground
    outside it stays byte-identical, and the original semantic alpha is only reduced.
    """
    if rgb.size!=rgba.size:raise ValueError('Register the new model RGB to the current sprite first')
    width,height=rgb.size;x,y=map(int,seed);left,top,right,bottom=map(int,region)
    if not (0<=left<=x<right<=width and 0<=top<=y<bottom<=height):raise ValueError('Seed must lie inside a valid loose region')
    if not 0<threshold<255 or not 1<=edge_radius<=16:raise ValueError('Invalid optical edge settings')
    values=np.asarray(rgb.convert('RGB'),dtype=np.float32);old=np.asarray(rgba.convert('RGBA'))
    bg=np.asarray(background,dtype=np.float32)
    if bg.shape!=(3,) or (bg<0).any() or (bg>255).any():raise ValueError('Use a valid RGB background')
    contrast=np.max(np.abs(values-bg),axis=2)
    labels,_=ndimage.label(contrast<=threshold);label=int(labels[y,x])
    if not label:raise ValueError('Selected seed is foreground, not the recorded background')
    component=labels==label;scope=np.zeros(component.shape,dtype=bool);scope[top:bottom,left:right]=True
    core=component&scope
    anchors=(~component)&(contrast>threshold+10)&(old[:,:,3]>=128)
    anchors=ndimage.binary_erosion(anchors,iterations=1)
    if not anchors.any():raise ValueError('No reliable local foreground to solve the optical edge')
    distance,nearest=ndimage.distance_transform_edt(~anchors,return_indices=True)
    foreground=values[tuple(nearest)]-bg
    opacity=np.sum((values-bg)*foreground,axis=2)/np.maximum(np.sum(foreground**2,axis=2),1)
    residual=np.max(np.abs(bg+opacity[:,:,None]*foreground-values),axis=2)
    band=ndimage.binary_dilation(core,iterations=edge_radius)&scope
    edge=band&(distance<=edge_radius*2+1)&(residual<20)
    alpha=old[:,:,3].copy();alpha[core]=0
    alpha[edge]=np.minimum(old[:,:,3][edge],np.rint(np.clip(opacity[edge],0,1)*255).astype(np.uint8))
    changed=alpha!=old[:,:,3]
    result=old.copy();result[:,:,3]=alpha
    # New RGB and reduced alpha supply foreground color only where the matte changed.
    opacity_alpha=alpha.astype(np.float32)/255
    unmixed=(values-(1-opacity_alpha[:,:,None])*bg)/np.maximum(opacity_alpha[:,:,None],1/255)
    result[:,:,:3][changed]=np.rint(np.clip(unmixed[changed],0,255)).astype(np.uint8)
    result[changed&(alpha==0),:3]=0
    assert np.array_equal(result[~scope],old[~scope]) and np.all(alpha<=old[:,:,3])
    return Image.fromarray(result),dict(seed=[x,y],region=[left,top,right,bottom],background_rgb=list(map(int,bg)),
        threshold=threshold,edge_radius=edge_radius,changed_alpha_pixels=int(changed.sum()),
        removed_opaque_pixels=int(((old[:,:,3]==255)&(alpha==0)).sum()),
        outside_region_byte_exact=True,original_mask_used=False,model_rgb_regenerated=False)
