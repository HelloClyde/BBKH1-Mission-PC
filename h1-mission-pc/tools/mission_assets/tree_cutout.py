"""Fresh whole/Tile BiRefNet alpha and material-aware palette restoration for a full tree family."""
import io
import hashlib
import json
from pathlib import Path
import cv2
import numpy as np
from PIL import Image
from scipy.ndimage import binary_erosion,distance_transform_edt
from .comfy_batch import atomic_json
from .temporal import inferred_cutout
from .tree_palette import match_tree_colors,smoothstep,weighted_stats,chroma_match


def tile_starts(length,tile=1024,stride=768):
    """Cover every pixel with overlapping native-scale mask crops, including small dimensions."""
    positions=[0]
    while positions[-1]+tile<length:
        value=min(positions[-1]+stride,length-tile)
        if value==positions[-1]:break
        positions.append(value)
    return positions


def merge_tile_alpha(alphas,boxes,size):
    """Normalize overlap weights so cropping boundaries cannot introduce transparent cracks."""
    total=np.zeros((size[1],size[0]),np.float32);weights=np.zeros_like(total)
    for alpha,box in zip(alphas,boxes):
        x0,y0,x1,y1=box;w=x1-x0;h=y1-y0
        window=np.maximum(.001,np.sin(np.linspace(0,np.pi,h,dtype=np.float32)))[:,None]*np.maximum(.001,np.sin(np.linspace(0,np.pi,w,dtype=np.float32)))[None,:]
        total[y0:y1,x0:x1]+=np.asarray(alpha,np.float32)*window;weights[y0:y1,x0:x1]+=window
    if not np.all(weights>0):raise ValueError('Alpha tiles do not cover the model canvas')
    return np.clip(np.rint(total/weights),0,255).astype(np.uint8)


def refine_new_alpha(rgb,whole,tiled,background):
    """Use only generated RGB and two fresh predictions; never accept an enlarged source alpha."""
    colors=np.asarray(rgb,np.float32);whole=np.asarray(whole,np.float32)/255;tiled=np.asarray(tiled,np.float32)/255
    distance=np.abs(colors-background).max(axis=2);strong=distance>=64
    alpha=np.maximum(tiled,whole*strong);alpha[distance<(12 if isinstance(background,list) else 5)]=0
    if isinstance(background,list):
        # Snow has no saturated blue backdrop material. Fresh BiRefNet can
        # otherwise retain a blue gap, which palette transfer would turn gray.
        backdrop=(colors[:,:,2]-colors[:,:,1]>20)&(colors[:,:,2]-colors[:,:,0]>30)
        alpha[backdrop]=0
    seeds=binary_erosion((distance>64)&(alpha>.98),iterations=1)
    if seeds.any():
        distances,indices=distance_transform_edt(~seeds,return_indices=True);foreground=colors[indices[0],indices[1]]
        direction=foreground-background
        projection=np.clip(((colors-background)*direction).sum(axis=2)/np.maximum(1,(direction**2).sum(axis=2)),0,1)
        prediction=background+projection[:,:,None]*direction
        error=np.sqrt(((prediction-colors)**2).mean(axis=2))
        uncertain=(distance<64)&(np.minimum(whole,tiled)<.98)&(distances<=12)&(error<8)
        alpha[uncertain]=np.minimum(alpha[uncertain],projection[uncertain])
    return Image.fromarray(np.clip(np.rint(alpha*255),0,255).astype(np.uint8))


def infer_tree_alpha(rgb,folder,client,background):
    """Infer and record one whole mask plus native 1024 masks; cached predictions replay offline."""
    folder=Path(folder);whole_path=folder/'whole-alpha.png';tiled_path=folder/'tiled-alpha.png'
    settings_path=folder/'matte-settings.json';fingerprint=hashlib.sha256(rgb.tobytes()).hexdigest()
    settings=json.loads(settings_path.read_text(encoding='utf-8')) if settings_path.exists() else {}
    cached=(whole_path.exists() and tiled_path.exists() and settings.get('input_rgb_pixels_sha256')==fingerprint)
    if cached:
        if hashlib.sha256(whole_path.read_bytes()).hexdigest()!=settings['whole_alpha_sha256'] or hashlib.sha256(tiled_path.read_bytes()).hexdigest()!=settings['tiled_alpha_sha256']:
            raise ValueError('Recorded tree alpha changed')
        whole=Image.open(whole_path).copy();tiled=Image.open(tiled_path).copy()
    else:
        payloads,whole_job=client.run('birefnet',[rgb],rgb.size,folder/'birefnet-job.json')
        with Image.open(io.BytesIO(payloads[0])) as image:whole=image.getchannel('A').copy()
        whole.save(whole_path)
        boxes=[(x,y,x+1024,y+1024) for y in tile_starts(rgb.height) for x in tile_starts(rgb.width)]
        payloads,tile_job=client.run('birefnet',[rgb.crop(b) for b in boxes],(1024,1024),folder/'tiled-birefnet-job.json')
        masks=[]
        for index,payload in enumerate(payloads):
            with Image.open(io.BytesIO(payload)) as image:mask=image.getchannel('A').copy()
            mask.save(folder/f'patch-alpha-{index:02d}.png');masks.append(mask)
        tiled=Image.fromarray(merge_tile_alpha(masks,boxes,rgb.size));tiled.save(tiled_path)
        atomic_json(folder/'matte-settings.json',dict(background=background,patch_boxes=boxes,source_mask_reapplied=False,
            whole_prompt_id=whole_job['prompt_id'],tile_prompt_id=tile_job['prompt_id'],method='Fresh whole+native Tile BiRefNet; new RGB edge unmix',
            input_rgb_pixels_sha256=fingerprint,whole_alpha_sha256=hashlib.sha256(whole_path.read_bytes()).hexdigest(),
            tiled_alpha_sha256=hashlib.sha256(tiled_path.read_bytes()).hexdigest()))
    alpha=refine_new_alpha(rgb,whole,tiled,background);alpha.save(folder/'refined-new-alpha.png')
    return inferred_cutout(rgb,alpha,background)


def variant_weights(rgba,kind):
    """Separate snow, blossoms and dry canopies without forcing the green-tree palette onto them."""
    rgb=rgba[:,:,:3].astype(np.float32)/255;hsv=cv2.cvtColor(rgb,cv2.COLOR_RGB2HSV)
    rows=np.nonzero(rgba[:,:,3]>16)[0]
    if not len(rows):raise ValueError('Empty tree')
    vertical=(np.arange(len(rgba),dtype=np.float32)[:,None]-rows.min())/max(1,rows.max()+1-rows.min())
    lower=smoothstep((vertical-.6)/.14)
    if kind in ('bare','snow_bare'):leaf=np.zeros(rgba.shape[:2],np.float32)
    elif kind=='snow':leaf=smoothstep((hsv[:,:,2]-.40)/.25)*(1-smoothstep((hsv[:,:,1]-.20)/.35))
    elif kind=='blossom':leaf=smoothstep((rgb[:,:,0]-rgb[:,:,1]+.01)/.20)*smoothstep((hsv[:,:,2]-.25)/.30)*(1-lower)
    else:leaf=(np.ones(rgba.shape[:2],np.float32)*(1-lower))
    return dict(foliage=leaf,lower_trunk=(1-leaf)*lower,upper_branches=(1-leaf)*(1-lower))


def match_tree_variant_colors(reference,target,kind):
    """Preserve all new alpha bytes and high-frequency structure while restoring each tree's palette."""
    if kind in ('green','green_palm'):
        try:return match_tree_colors(reference,target)
        except ValueError:
            # Some original colour variants tint even the bare trunk green.
            # Use canopy/trunk position instead of a nonexistent bark hue group.
            kind='green_spatial_fallback'
    if kind.startswith('snow') and kind!='snow_bare':kind='snow'
    src=np.asarray(reference.convert('RGBA'));dst=np.asarray(target.convert('RGBA'))
    a=cv2.cvtColor(dst[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    b=cv2.cvtColor(src[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    wa=variant_weights(dst,kind);wb=variant_weights(src,kind);aa=(dst[:,:,3]/255)**2;ab=(src[:,:,3]/255)**2
    output=np.zeros_like(a);stats=[]
    global_a=weighted_stats(a,aa);global_b=weighted_stats(b,ab)
    for name,weight in wa.items():
        if not np.any(weight>0):continue
        fallback=False
        try:mean,covariance,mass=weighted_stats(a,weight*aa);ref_mean,ref_covariance,ref_mass=weighted_stats(b,wb[name]*ab)
        except ValueError:mean,covariance,mass=global_a;ref_mean,ref_covariance,ref_mass=global_b;fallback=True
        transform=chroma_match(covariance,ref_covariance);change=a.copy()
        change[:,:,0]+=np.clip(ref_mean[0]-mean[0],-8,8)
        change[:,:,1:]=(a[:,:,1:]-mean[1:])@transform.T+ref_mean[1:]
        output+=change*weight[:,:,None]
        stats.append(dict(material=name,before_lab=mean.tolist(),reference_lab=ref_mean.tolist(),global_fallback=fallback))
    output[:,:,0]=np.clip(output[:,:,0],0,100);pixels=np.array(dst)
    pixels[:,:,:3]=np.clip(np.rint(cv2.cvtColor(output,cv2.COLOR_LAB2RGB)*255),0,255).astype(np.uint8);pixels[pixels[:,:,3]==0,:3]=0
    assert np.array_equal(pixels[:,:,3],dst[:,:,3])
    return Image.fromarray(pixels),dict(method='Material-masked Lab chroma transfer; L mean offset only',kind=kind,
        alpha_bit_identical=True,geometry_changed=False,material_stats=stats)


def fuse_tree_microdetail(structure,detail):
    """Transfer bounded Tile luminance texture within compatible materials and the new matte only."""
    if structure.size!=detail.size:raise ValueError('Composite detail geometry differs')
    a=np.asarray(structure.convert('RGBA'));b=np.asarray(detail.convert('RGBA'))
    source=cv2.cvtColor(a[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    donor=cv2.cvtColor(b[:,:,:3].astype(np.float32)/255,cv2.COLOR_RGB2LAB)
    inside=(a[:,:,3]>250)&(b[:,:,3]>250)
    margin=distance_transform_edt(a[:,:,3]>250)
    edge=smoothstep((margin-4)/8)*inside
    compatibility=np.exp(-np.sum((source[:,:,1:]-donor[:,:,1:])**2,axis=2)/196-
                         (source[:,:,0]-donor[:,:,0])**2/576)
    high=donor[:,:,0]-cv2.GaussianBlur(donor[:,:,0],(0,0),1.4)
    sharp=source[:,:,0]-cv2.GaussianBlur(source[:,:,0],(0,0),1.0)
    delta=edge*(.85*compatibility*np.clip(high,-10,10)+.6*np.clip(sharp,-4,4))
    result=source.copy();result[:,:,0]=np.clip(source[:,:,0]+delta,0,100)
    pixels=np.array(a);rgb=np.clip(np.rint(cv2.cvtColor(result,cv2.COLOR_LAB2RGB)*255),0,255).astype(np.uint8)
    # Avoid conversion drift at edges and anywhere the postprocess is inactive.
    active=np.abs(delta)>.001;pixels[active,:3]=rgb[active]
    assert np.array_equal(pixels[:,:,3],a[:,:,3])
    return Image.fromarray(pixels),dict(method='Bounded compatible-material Tile high-frequency luminance + mild local sharpening',
        source_mask_reapplied=False,alpha_bit_identical=True,edge_rgb_unchanged=True,
        changed_pixels=int(active.sum()),luminance_delta_bound=10.9,
        rms_luminance_change=float(np.sqrt(np.mean(delta[active]**2))) if active.any() else 0.)
