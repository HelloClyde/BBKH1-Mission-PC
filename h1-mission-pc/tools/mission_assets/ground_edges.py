"""Remove foreign context colors from fixed-geometry ground exports.

Native model outputs remain immutable. RGB donors come from the model's own
interior, while original colors identify material and the reserved color key.
Original alpha is never enlarged and assigned to the generated tile.
"""
import cv2
import numpy as np
from PIL import Image
from scipy.spatial import cKDTree

EDGE_POLICY = 'own-material-boundary-v1'
KEY_TRANSITION_POLICY = 'native-neighbor-key-chroma-v3'


def diamond_mask(width=384, height=192):
    """Rasterize the half-open isometric ownership geometry at pixel centers."""
    yy, xx = np.mgrid[:height, :width]
    u = (xx + .5) / width + (yy + .5) / height - .5
    v = -(xx + .5) / width + (yy + .5) / height + .5
    return (u >= 0) & (u < 1) & (v >= 0) & (v < 1)


def magenta_chroma(rgb):
    """Identify key-colored spill, without treating blue water as magenta."""
    p = rgb.astype(np.int16)
    return ((p[..., 0] > p[..., 1] + 20) &
            (p[..., 2] > p[..., 1] + 20) &
            (p[..., 0] > 70) & (p[..., 2] > 70))


def clean_source_tile(image):
    """Resolve H1's exact color key and its near-key placeholder fringes first."""
    pixels = np.array(image.convert('RGBA'))
    exact = np.all(pixels[..., :3] == (255, 0, 255), axis=2)
    visible = pixels[..., 3] > 0
    near = magenta_chroma(pixels[..., :3]) & visible
    dominant_key = near.sum() > max(128, visible.sum() * .5)
    if dominant_key:
        keyed = exact | near
    else:
        # Only trim nearly exact key fringes connected to the known key padding.
        p = pixels[..., :3].astype(np.int16)
        padding = cv2.dilate(exact.astype(np.uint8), np.ones((3, 3), np.uint8)) > 0
        fringe = padding & (p[..., 0] > 190) & (p[..., 2] > 190) & (p[..., 1] < 70)
        keyed = exact | fringe
    pixels[keyed] = 0
    pixels[pixels[..., 3] == 0, :3] = 0
    return Image.fromarray(pixels), dict(keyed_pixels=int(keyed.sum()), dominant_key=bool(dominant_key))


def extended_rgb(pixels):
    """Extend visible colors before interpolation; hidden key RGB cannot bleed."""
    rgb = pixels[..., :3].copy()
    valid = pixels[..., 3] > 0
    if not valid.any():
        return np.zeros_like(rgb)
    if valid.all():
        return rgb
    _, labels = cv2.distanceTransformWithLabels((~valid).astype(np.uint8), cv2.DIST_L2,
                                               5, labelType=cv2.DIST_LABEL_PIXEL)
    lut = np.zeros((labels.max() + 1, 3), np.uint8)
    lut[labels[valid]] = rgb[valid]
    rgb[~valid] = lut[labels[~valid]]
    return rgb


def lab_colors(rgb):
    """Use standard floating-point CIELAB, with comparable luminance and chroma."""
    return cv2.cvtColor(rgb.astype(np.float32) / 255, cv2.COLOR_RGB2LAB)


def native_reference(source, size):
    """Build a color reference only; this does not supply the generated alpha."""
    pixels = np.array(source)
    return cv2.resize(extended_rgb(pixels), size, interpolation=cv2.INTER_LINEAR)


def hot_colors(rgb):
    """Detect bright molten colors that are especially visible on dark paving."""
    p = rgb.astype(np.int16)
    return ((p[..., 0] > 150) & (p[..., 1] > 40) &
            (p[..., 0] > p[..., 1] + 35) &
            (p[..., 1] > p[..., 2] + 15) & (p[..., 0] > p[..., 2] + 60))


def warm_material(rgb):
    """Allow warm sand/stone by chromaticity, including dark source texels."""
    p = rgb.astype(np.float32)
    return (p[..., 0] > p[..., 1] * 1.12) & (p[..., 1] > p[..., 2] * 1.12) & (p[..., 0] > p[..., 2] * 1.3)


def donor_colors(rgb, reference, trusted, targets):
    """Find nearby native detail of the expected material, rather than copying low-res RGB."""
    ys, xs = np.nonzero(trusted)
    ty, tx = np.nonzero(targets)
    colors = lab_colors(rgb)
    expected = lab_colors(reference)
    bias = np.median((colors - expected)[trusted], axis=0)
    features = np.column_stack((xs * .35, ys * .35, colors[trusted]))
    queries = np.column_stack((tx * .35, ty * .35, expected[targets] + bias))
    tree = cKDTree(features)
    _, indices = tree.query(queries, workers=1)
    return rgb[ys[indices], xs[indices]]


def remove_key_spill(pixels, geometry, reference, source_support):
    """Estimate fresh key-color coverage from predicted RGB, retaining the new matte."""
    result = pixels.copy()
    rgb, alpha = result[..., :3], result[..., 3]
    # Generated alpha can contain a one-pixel, disconnected rim cut from a neighbor.
    # Opening the fresh matte removes that ridge without importing a source mask.
    opened = cv2.morphologyEx(alpha, cv2.MORPH_OPEN,
                             cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (5, 5)))
    alpha[:] = np.minimum(alpha, opened)
    count, labels, stats, _ = cv2.connectedComponentsWithStats((alpha >= 128).astype(np.uint8))
    keep = np.zeros_like(alpha, dtype=bool)
    for label in range(1, count):
        if stats[label, cv2.CC_STAT_AREA] >= 64:
            keep |= labels == label
    if keep.any():
        halo = cv2.distanceTransform((~keep).astype(np.uint8), cv2.DIST_L2, cv2.DIST_MASK_PRECISE)
        alpha[halo > 3] = 0
    p, r = rgb.astype(np.int16), reference.astype(np.int16)
    red_excess = (p[..., 0] - p[..., 1]) - (r[..., 0] - r[..., 1])
    blue_excess = (p[..., 2] - p[..., 1]) - (r[..., 2] - r[..., 1])
    relative_spill = (red_excess > 12) & (blue_excess > 12)
    weak_key = (p[..., 2] > p[..., 1] + 10) & (p[..., 0] > p[..., 1] - 25)
    spill = geometry & (alpha > 0) & (magenta_chroma(rgb) | relative_spill | weak_key)
    delta = np.linalg.norm(lab_colors(rgb) - lab_colors(reference), axis=2)
    foreground = geometry & source_support & (alpha > 200) & ~spill & (delta < 30)
    if foreground.any():
        _, labels = cv2.distanceTransformWithLabels((~foreground).astype(np.uint8), cv2.DIST_L2,
                                                   5, labelType=cv2.DIST_LABEL_PIXEL)
        lut = np.zeros((labels.max() + 1, 3), np.uint8)
        lut[labels[foreground]] = rgb[foreground]
        donor = lut[labels[spill]].astype(np.float32)
    else:
        # The reference can come from clean native neighbors in this exact context.
        donor = reference[spill].astype(np.float32)
    observed = rgb[spill].astype(np.float32)
    delta = np.array([255, 0, 255], np.float32) - donor
    fraction = np.clip(((observed - donor) * delta).sum(axis=1) /
                       np.maximum(1, (delta * delta).sum(axis=1)), 0, 1)
    # The RGB/alpha change follows fresh color evidence; no source mask is applied.
    rgb[spill] = donor.astype(np.uint8)
    alpha[spill] = np.rint(alpha[spill] * (1 - fraction)).astype(np.uint8)
    # Key contamination can be pale pink, below a saturated-magenta threshold.
    # Match only that excess chroma to the center's own material; retain native L/detail.
    current_lab = lab_colors(rgb)
    expected_lab = cv2.GaussianBlur(lab_colors(reference), (0, 0), 4)
    pink_tint = (alpha > 0) & (current_lab[..., 1] > expected_lab[..., 1] + 4) & (current_lab[..., 2] < expected_lab[..., 2] - 4)
    current_lab[..., 1][pink_tint] = expected_lab[..., 1][pink_tint]
    current_lab[..., 2][pink_tint] = expected_lab[..., 2][pink_tint]
    corrected_rgb = np.rint(np.clip(cv2.cvtColor(current_lab, cv2.COLOR_LAB2RGB), 0, 1) * 255).astype(np.uint8)
    rgb[pink_tint] = corrected_rgb[pink_tint]
    result[result[..., 3] == 0] = 0
    return result, int((spill | pink_tint).sum())


def repair_center(native, original, context_center):
    """Repair only foreign boundary RGB, with a separate color-key transition path."""
    pixels = np.array(native.convert('RGBA'))
    raw_pixels = pixels.copy()
    height, width = pixels.shape[:2]
    geometry = diamond_mask(width, height)
    pixels[~geometry] = 0
    source, source_info = clean_source_tile(original)
    source_pixels = np.array(source)
    small_geometry = diamond_mask(*source.size)
    source_holes = (source_pixels[..., 3][small_geometry] == 0).mean()
    transition = source_info['dominant_key'] and source_holes > .1
    if transition:
        # The source itself has a blended key fringe. Exclude it from COLOR
        # reference/donor selection, never from the generated output matte.
        p = source_pixels[..., :3].astype(np.int16)
        source_weak_key = (p[..., 2] > p[..., 1] + 10) & (p[..., 0] > p[..., 1] - 25)
        source_pixels[source_weak_key] = 0
        source = Image.fromarray(source_pixels)
    reference = native_reference(source, (width, height))
    if transition:
        # Rectangular native centers retain their real neighbors in the corners.
        # Their clean material chroma disambiguates source fringes already blended
        # with magenta, without borrowing a different map or resizing its alpha.
        rgb_raw = raw_pixels[..., :3]
        p = rgb_raw.astype(np.int16)
        weak_key = (p[..., 2] > p[..., 1] + 10) & (p[..., 0] > p[..., 1] - 25)
        outside_distance = cv2.distanceTransform((~geometry).astype(np.uint8), cv2.DIST_L2, cv2.DIST_MASK_PRECISE)
        donors = (~geometry) & (outside_distance > 8) & (raw_pixels[..., 3] > 200) & ~weak_key & ~magenta_chroma(rgb_raw)
        if donors.any():
            reference = donor_colors(rgb_raw, reference, donors, np.ones_like(geometry)).reshape(height, width, 3)
    rgb = pixels[..., :3]
    distance = cv2.distanceTransform(geometry.astype(np.uint8), cv2.DIST_L2, cv2.DIST_MASK_PRECISE)
    band = geometry & (distance <= 12)
    context = native_reference(context_center.convert('RGBA'), (width, height))
    own_lab, context_lab, model_lab = map(lab_colors, (reference, context, rgb))
    own_delta = np.linalg.norm(model_lab - own_lab, axis=2)
    context_delta = np.linalg.norm(model_lab - context_lab, axis=2)
    source_delta = np.linalg.norm(own_lab - context_lab, axis=2)
    foreign = band & (source_delta > 12) & (own_delta > 22) & (context_delta + 6 < own_delta)
    # A hot or key-colored rim on an otherwise cold material needs no subjective threshold.
    nearby_hot = cv2.dilate(warm_material(reference).astype(np.uint8), np.ones((25, 25), np.uint8)) > 0
    foreign |= band & hot_colors(rgb) & ~nearby_hot
    key_bad = geometry & magenta_chroma(rgb) & ~magenta_chroma(reference)
    if not transition:
        foreign |= key_bad
    else:
        foreign[:] = False
    repair = (cv2.dilate(foreign.astype(np.uint8), np.ones((5, 5), np.uint8)) > 0)
    key_bad_margin = cv2.dilate(key_bad.astype(np.uint8), np.ones((5, 5), np.uint8)) > 0
    repair &= geometry & ((distance <= 14) | (key_bad_margin & (not transition)))
    trusted = geometry & (distance >= 14) & (pixels[..., 3] >= 200)
    trusted &= ~magenta_chroma(rgb)
    # Donors must be generated foreground supported by the source material, not key padding.
    source_support = cv2.resize(source_pixels[..., 3], (width, height), interpolation=cv2.INTER_NEAREST) > 128
    trusted &= source_support
    if repair.any() and trusted.any():
        rgb[repair] = donor_colors(rgb, reference, trusted, repair)
    elif repair.any():
        raise ValueError('Foreign edge has no native foreground donor')
    key_pixels = 0
    if transition:
        pixels, key_pixels = remove_key_spill(pixels, geometry, reference, source_support)
    pixels[~geometry] = 0
    pixels[pixels[..., 3] == 0, :3] = 0
    remaining_hot = band & hot_colors(pixels[..., :3]) & ~nearby_hot
    remaining_key = geometry & (pixels[..., 3] > 0) & magenta_chroma(pixels[..., :3]) & ~magenta_chroma(reference)
    report = dict(policy=EDGE_POLICY, boundary_rgb_repaired=int(repair.sum()),
                  key_rgb_repaired_outside_band=int((repair & (distance > 14)).sum()),
                  detected_foreign_pixels=int(foreign.sum()), key_spill_pixels=key_pixels,
                  key_transition=bool(transition), remaining_hot_edge=int(remaining_hot.sum()),
                  key_transition_revision=KEY_TRANSITION_POLICY if transition else None,
                  remaining_key_spill=int(remaining_key.sum()), source=source_info,
                  original_alpha_resized_and_applied=False)
    return Image.fromarray(pixels), report
