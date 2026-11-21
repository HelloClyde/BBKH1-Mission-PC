"""Restore continuous real-map RGB, retaining world placement instead of reusing tile identities."""
import cv2
import numpy as np
from PIL import Image


def prepare_continuous_rgb(image):
    """Harmonize grass low frequencies before SeedVR; retain the original road and water structure."""
    rgb = np.asarray(image.convert('RGB'), dtype=np.float32)
    red, green, blue = rgb[:, :, 0], rgb[:, :, 1], rgb[:, :, 2]
    grass = np.clip((green-blue-20)/24, 0, 1)*np.clip((green-red+8)/16, 0, 1)
    low = cv2.GaussianBlur(rgb, (0, 0), 1.5)
    detail = rgb-low
    yy, xx = np.mgrid[:rgb.shape[0], :rgb.shape[1]]
    u = (xx+.5)/64+(yy+.5)/32-.5
    v = -(xx+.5)/64+(yy+.5)/32+.5
    # Cross the actual diagonal map boundaries; an atlas contact sheet has no
    # such adjacency. A wider band applies only to coloured ground, keeping
    # grey paving geometry close to its original shape.
    weight = cv2.GaussianBlur(grass, (0, 0), 3)
    band = np.where(weight > .15, .20, .035)
    ru, rv = np.rint(u), np.rint(v)
    near_u, near_v = np.abs(u-ru) < band, np.abs(v-rv) < band
    u0, u1 = np.where(near_u, ru-band, u), np.where(near_u, ru+band, u)
    v0, v1 = np.where(near_v, rv-band, v), np.where(near_v, rv+band, v)
    fu = np.where(near_u, (u-u0)/(2*band), 0)[:, :, None]
    fv = np.where(near_v, (v-v0)/(2*band), 0)[:, :, None]
    def sample(a, b):
        return cv2.remap(low, (32*(a-b+1)-.5).astype(np.float32),
                         (16*(a+b)-.5).astype(np.float32), cv2.INTER_LINEAR,
                         borderMode=cv2.BORDER_REFLECT_101)
    colour = (sample(u0,v0)*(1-fu)+sample(u1,v0)*fu)*(1-fv)+(sample(u0,v1)*(1-fu)+sample(u1,v1)*fu)*fv
    distance = np.minimum(np.abs(u-np.rint(u)), np.abs(v-np.rint(v)))*64/np.sqrt(5)
    detail *= np.clip(distance/1.5, 0, 1)[:, :, None]
    result = colour+detail
    return Image.fromarray(np.clip(np.rint(result), 0, 255).astype(np.uint8))
