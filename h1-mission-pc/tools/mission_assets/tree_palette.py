"""Foreground/material-aware Lab Color Match for transparent green-tree sprites."""

import cv2
import numpy as np
from PIL import Image


def smoothstep(values):
    """Blend material and trunk-region boundaries without introducing a colour seam."""
    values = np.clip(values, 0, 1)
    return values * values * (3 - 2 * values)


def material_weights(rgba):
    """Separate foliage, lower bark and upper wood without using an output alpha mask."""
    rgb = rgba[:, :, :3].astype(np.float32) / 255
    hsv = cv2.cvtColor(rgb, cv2.COLOR_RGB2HSV)
    leaf = np.minimum.reduce([
        smoothstep((hsv[:, :, 0] - 40) / 15),
        smoothstep((170 - hsv[:, :, 0]) / 15),
        smoothstep((hsv[:, :, 1] - .08) / .20),
    ])
    rows = np.nonzero(rgba[:, :, 3] > 16)[0]
    if not len(rows):
        raise ValueError("Tree image has no visible pixels")
    top, bottom = int(rows.min()), int(rows.max()) + 1
    vertical = (np.arange(rgba.shape[0], dtype=np.float32)[:, None] - top) / max(1, bottom-top)
    lower = smoothstep((vertical - .60) / .14)
    return {"foliage": leaf, "lower_trunk": (1-leaf)*lower,
            "upper_branches": (1-leaf)*(1-lower)}


def weighted_stats(lab, weights):
    """Ignore transparent/white padding and give opaque foreground the greatest weight."""
    keep = weights > 1e-4
    pixels, weight = lab[keep].astype(np.float64), weights[keep].astype(np.float64)
    if weight.sum() < 16:
        raise ValueError("Insufficient material reference colours")
    mean = np.average(pixels, axis=0, weights=weight)
    centered = pixels[:, 1:] - mean[1:]
    covariance = (centered*weight[:, None]).T@centered/weight.sum() + np.eye(2)*.25
    return mean, covariance, float(weight.sum())


def matrix_power(matrix, exponent):
    """Evaluate a stable symmetric covariance power for the chroma transfer."""
    values, vectors = np.linalg.eigh(matrix)
    return (vectors*np.maximum(values, 1e-5)**exponent)@vectors.T


def chroma_match(source_covariance, reference_covariance):
    """Match chroma with a bounded Gaussian MKL/optimal-transport transform."""
    square = matrix_power(source_covariance, .5)
    inverse = matrix_power(source_covariance, -.5)
    transform = inverse@matrix_power(square@reference_covariance@square, .5)@inverse
    left, singular, right = np.linalg.svd(transform)
    return (left*np.clip(singular, .65, 1.55))@right


def match_tree_colors(reference_image, target_image):
    """Restore the reference palette while keeping target dimensions and every alpha byte.

    Source alpha is used only to sample reference colours. It never becomes the
    result's mask. L receives a material-wise offset; texture is neither filtered
    nor resampled. This material model is for green trees, not arbitrary UI/FX.
    """
    if reference_image.mode != "RGBA" or target_image.mode != "RGBA":
        raise ValueError("Use RGBA tree cutouts after background removal")
    reference, target = np.array(reference_image), np.array(target_image)
    target_lab = cv2.cvtColor(target[:, :, :3].astype(np.float32)/255, cv2.COLOR_RGB2LAB)
    reference_lab = cv2.cvtColor(reference[:, :, :3].astype(np.float32)/255, cv2.COLOR_RGB2LAB)
    target_weights, reference_weights = material_weights(target), material_weights(reference)
    target_alpha = (target[:, :, 3].astype(np.float32)/255)**2
    reference_alpha = (reference[:, :, 3].astype(np.float32)/255)**2
    matched, stats = np.zeros_like(target_lab), []
    for name, weights in target_weights.items():
        mean, covariance, mass = weighted_stats(target_lab, weights*target_alpha)
        ref_mean, ref_covariance, ref_mass = weighted_stats(reference_lab, reference_weights[name]*reference_alpha)
        transform = chroma_match(covariance, ref_covariance)
        change = np.empty_like(target_lab)
        change[:, :, 0] = target_lab[:, :, 0] + np.clip(ref_mean[0]-mean[0], -8, 8)
        change[:, :, 1:] = (target_lab[:, :, 1:]-mean[1:])@transform.T + ref_mean[1:]
        matched += change*weights[:, :, None]
        stats.append(dict(material=name, before_lab=mean.tolist(), reference_lab=ref_mean.tolist(),
                          chroma_transform=transform.tolist(), source_mass=mass, reference_mass=ref_mass))
    matched[:, :, 0] = np.clip(matched[:, :, 0], 0, 100)
    rgb = cv2.cvtColor(matched, cv2.COLOR_LAB2RGB)
    result = target.copy()
    result[:, :, :3] = np.clip(np.rint(rgb*255), 0, 255).astype(np.uint8)
    result[result[:, :, 3] == 0, :3] = 0
    if not np.array_equal(result[:, :, 3], target[:, :, 3]):
        raise ValueError("Colour matching changed the target alpha")
    corrected = cv2.cvtColor(result[:, :, :3].astype(np.float32)/255, cv2.COLOR_RGB2LAB)
    for entry in stats:
        mean, _, _ = weighted_stats(corrected, target_weights[entry["material"]]*target_alpha)
        entry["after_lab"] = mean.tolist()
        entry["before_mean_delta_e76"] = float(np.linalg.norm(np.array(entry["before_lab"])-entry["reference_lab"]))
        entry["after_mean_delta_e76"] = float(np.linalg.norm(mean-entry["reference_lab"]))
    report = dict(method="Foreground/material-masked Lab MKL chroma transfer; L offset only",
                  alpha_bit_identical=True, geometry_changed=False, output_size=list(target_image.size),
                  material_stats=stats, metrics_scope="Material mean colours, not ground-truth detail quality")
    return Image.fromarray(result), report
