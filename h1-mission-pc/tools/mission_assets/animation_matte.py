"""Refine only SAM boundary coverage against a known flat compositing background."""
import numpy as np
from PIL import Image
from scipy import ndimage


def refine_boundary(image, background):
    """Recover soft edge coverage from nearby opaque color; leave uncertain interiors intact.

    SAM provides the video-consistent silhouette. A short boundary band estimates
    coverage only when observed RGB lies close to a foreground/background color line.
    Thin parts without a nearby opaque core are left alone rather than eroded away.
    """
    image = image.convert('RGBA')
    box = image.getchannel('A').getbbox()
    if not box:
        return image
    box = (max(0, box[0]-8), max(0, box[1]-8), min(image.width, box[2]+8), min(image.height, box[3]+8))
    pixels = np.asarray(image.crop(box)).copy()
    alpha = pixels[..., 3].astype(np.float32) / 255
    background = np.asarray(background, dtype=np.float32)
    observed = pixels[..., :3] * alpha[..., None] + background * (1-alpha[..., None])
    core = ndimage.binary_erosion(alpha > .995, iterations=3)
    if not core.any():
        return image
    distance, nearest = ndimage.distance_transform_edt(~core, return_indices=True)
    foreground = pixels[nearest[0], nearest[1], :3].astype(np.float32)
    line = foreground - background
    denominator = np.maximum((line * line).sum(axis=2), 1)
    coverage = ((observed - background) * line).sum(axis=2) / denominator
    residual = np.sqrt(((observed - background - coverage[..., None]*line)**2).sum(axis=2) / denominator)
    estimate = np.minimum(alpha, np.clip(coverage, 0, 1))
    recovered = (observed - (1-estimate[..., None])*background) / np.maximum(estimate[..., None], 1/255)
    apply = (alpha > 0) & (distance > 0) & (distance <= 6) & (residual < .05) & (estimate >= 1/255)
    apply &= (recovered >= -.5).all(axis=2) & (recovered <= 255.5).all(axis=2)
    quantized = np.rint(estimate * 255).astype(np.uint8)
    new_alpha = quantized.astype(np.float32) / 255
    recovered = (observed - (1-new_alpha[..., None])*background) / np.maximum(new_alpha[..., None], 1/255)
    apply &= (recovered >= -.5).all(axis=2) & (recovered <= 255.5).all(axis=2)
    pixels[..., 3][apply] = quantized[apply]
    pixels[..., :3][apply] = np.clip(np.rint(recovered[apply]), 0, 255).astype(np.uint8)
    pixels[pixels[..., 3] == 0] = 0
    output = image.copy(); output.paste(Image.fromarray(pixels), box[:2])
    return output
