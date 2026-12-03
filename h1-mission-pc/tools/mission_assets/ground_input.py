"""Fit contextual RGB before RGBA inference; alpha remains a model input, not an output mask."""
import cv2
import numpy as np
from PIL import Image

from .ground_edges import extended_rgb, magenta_chroma

INPUT_POLICY = 'neighbor-harmonic-rgb-with-independent-alpha-v2'


def fit_context_rgb(image):
    """Remove key-colored fringes and harmonically extend neighboring material RGB.

    The RGB of transparent pixels deliberately remains populated. The native
    four-channel encoder sees the fitted colors together with the input alpha.
    Generated output alpha is still inferred by the model.
    """
    pixels = np.array(image.convert('RGBA'))
    alpha = pixels[..., 3].copy()
    holes = alpha == 0
    p = pixels[..., :3].astype(np.int16)
    if holes.any():
        to_hole = cv2.distanceTransform((~holes).astype(np.uint8), cv2.DIST_L2,
                                       cv2.DIST_MASK_PRECISE)
        # Include the mixed key rim; preserve ordinary warm soil and blue water.
        pink_rim = (((p[..., 0] > p[..., 1] + 10) & (p[..., 2] > p[..., 1] - 5)) |
                    ((p[..., 0] > p[..., 1] - 25) & (p[..., 2] > p[..., 1] + 8)))
        fringe = (to_hole <= 6) & (magenta_chroma(pixels[..., :3]) | pink_rim)
        lab = cv2.cvtColor(pixels[..., :3].astype(np.float32) / 255, cv2.COLOR_RGB2LAB)
        pale_key_mix = (lab[..., 1] > 5) & (lab[..., 2] < 12)
        # Fit the immediate mixed boundary, including pale key tints that pass
        # an RGB-only magenta test. Alpha is still left completely unchanged.
        fringe |= (to_hole <= 2) | ((to_hole <= 8) & pale_key_mix)
    else:
        fringe = np.zeros_like(holes)
    unknown = holes | fringe
    if not unknown.any():
        return image.copy()
    valid = ~unknown
    if not valid.any():
        pixels[..., :3] = 0
        return Image.fromarray(pixels)
    seed = pixels.copy()
    seed[..., 3] = valid.astype(np.uint8) * 255
    field = extended_rgb(seed).astype(np.float32)
    fixed = pixels[..., :3].astype(np.float32)
    kernel = np.array([[0, .25, 0], [.25, 0, .25], [0, .25, 0]], np.float32)
    # Solve a smooth Dirichlet color field, initialized with local visible colors.
    for iteration in range(1536):
        average = cv2.filter2D(field, -1, kernel, borderType=cv2.BORDER_REFLECT_101)
        change = float(np.max(np.abs(average[unknown] - field[unknown])))
        field[unknown] = average[unknown]
        field[valid] = fixed[valid]
        if iteration > 31 and change < .025:
            break
    pixels[..., :3] = np.rint(np.clip(field, 0, 255)).astype(np.uint8)
    pixels[..., 3] = alpha
    return Image.fromarray(pixels)


def resize_condition(image, size):
    """Resize RGB and alpha independently so transparent fitted RGB reaches the VAE."""
    rgb = image.convert('RGB').resize(size, Image.Resampling.LANCZOS)
    alpha = image.getchannel('A').resize(size, Image.Resampling.LANCZOS)
    result = rgb.convert('RGBA')
    result.putalpha(alpha)
    return result


def model_condition(image):
    """Keep the trained 3x conditioning stage, then provide an already-target-size edit image.

    Qwen's RGBA edit resizer returns a copy at this size. It therefore cannot
    premultiply away the fitted hidden RGB before the four-channel VAE encoding.
    """
    return resize_condition(resize_condition(image, (576, 288)), (1152, 576))
