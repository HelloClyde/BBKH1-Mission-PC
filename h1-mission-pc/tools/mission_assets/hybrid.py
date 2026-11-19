"""Restore independent RGBA game frames, retaining native alpha and fixed logical placement."""

from collections import defaultdict
import hashlib
import io
import json
import math
from pathlib import Path
import time

import numpy as np
from PIL import Image

from .comfy_batch import IndependentBatchClient, atomic_json
from .hybrid_plan import atomic_png
from .seedvr import neutral_rgb

CHARACTER_PROMPT = (
    "This is an RGBA image with transparency. "
    "请将参考图中这一帧等距俯视角RPG人物或怪物精细化，作为同一游戏角色的高清替换素材。"
    "保持原来的姿势、视角、身体比例、盔甲配色、武器位置，以及角色在透明画布中的占比和双脚落点。"
    "保持原有肢体、衣物和装备数量，不改变物种、造型、方向或动作。"
    "补足材质细节，让新的RGB轮廓与新的透明度自然一致，边缘细腻干净，"
    "角色以外保留真正透明区域，武器和身体间的空隙也应透明。"
    "保持游戏预渲染精灵的美术风格，不增加背景、地面、投影、描边或文字。"
    "The image has alpha channel and the background is transparent."
)
OBJECT_PROMPT = (
    "This is an RGBA image with transparency. "
    "精细恢复参考图这一张游戏素材，输出真正的透明背景RGBA。只恢复现有物体的纹理与自然透明边缘。"
    "参考图灰色区域是空白背景，必须透明。严格保留全部物体的种类、数量、形状、颜色、视角、"
    "轮廓、内部空隙和每个部件在画布中的原位置与占比，不重新设计，不添加或删减物体。"
    "保留预渲染等距视角游戏素材风格。不增加背景、地面、投影、描边或文字。"
    "The image has alpha channel and the background is transparent."
)
TILE_PROMPT = (
    "This is an RGBA image with transparency. "
    "这是一个用于无缝拼接的等距俯视游戏地表图块。精细恢复原有地表纹理，输出透明背景RGBA。"
    "严格保留原图块的菱形外轮廓、四个角、边界位置、颜色和画布占比。所有原灰色背景均应透明。"
    "保持纹理边界可拼接，不移动或扩大地面，不添加立体物体、背景、阴影、边框或文字。"
    "The image has alpha channel and the background is transparent."
)
UI_PROMPT = (
    "This is an RGBA image with transparency. "
    "精细恢复这一张游戏界面素材，生成新的高清RGB和匹配的透明通道。"
    "灰色空白背景应为真正透明。严格保持每个界面元素的位置、尺寸、颜色、外形和内部空隙。"
    "完整保留原有全部汉字、数字和符号，逐字不改，不增删文字，不添加装饰，不改变界面布局。"
    "The image has alpha channel and the background is transparent."
)
EFFECT_PROMPT = (
    "This is an RGBA image with transparency. "
    "仅精细恢复参考图这一帧游戏技能特效，生成相匹配的RGB与透明通道。"
    "严格保持粒子、火焰、光束的原始形状、颜色、方向、位置和画布占比，灰色空白背景应透明。"
    "保留细光束与渐隐边缘，不添加任何物体、背景、地面、投影或文字。"
    "The image has alpha channel and the background is transparent."
)
PROMPTS = dict(
    character=CHARACTER_PROMPT,
    object=OBJECT_PROMPT,
    tile=TILE_PROMPT,
    ui=UI_PROMPT,
    effect=EFFECT_PROMPT,
)


def prompt_family(frame):
    """Keep terrain, text, effects and living actors under explicit preservation instructions."""
    resource_id = frame["uses"][0][0]
    if tuple(frame["source_size"]) == (64, 32) and resource_id < 1000:
        return "tile"
    if resource_id < 100 or 9000 <= resource_id < 9100:
        return "ui"
    if 3000 <= resource_id < 4000:
        return "character"
    if 5000 <= resource_id < 5600 or 9700 <= resource_id < 10000:
        return "effect"
    return "object"


def placement(frame):
    """Use source alpha only to choose a padded rectangular region, never as an output mask."""
    width, height = frame["source_size"]
    if frame["engine"] == "seedvr":
        return (0, 0, width, height), (0, 0, *frame["size"])
    left, top, right, bottom = frame["bbox"]
    left, top = max(0, left - 8), max(0, top - 8)
    # Quantized empty padding makes differently shaped poses batchable without scaling them.
    right = left + math.ceil((min(width, right + 8) - left) / 8) * 8
    bottom = top + math.ceil((min(height, bottom + 8) - top) / 8) * 8
    logical = (left, top, right, bottom)
    physical = tuple(
        round(value * frame["size"][axis % 2] / frame["source_size"][axis % 2])
        for axis, value in enumerate(logical)
    )
    return logical, physical


def seed_input(output, key, frame):
    """Neutral composite removes invisible magenta before RGB restoration."""
    with Image.open(output / "source" / (key + ".png")) as source:
        logical, physical = placement(frame)
        image = neutral_rgb(source.convert("RGBA").crop(logical))
    return image, (physical[2] - physical[0], physical[3] - physical[1])


def qwen_reference(output, key, frame):
    """Pad the uncut restored RGB to the decoder grid without stretching the object."""
    with Image.open(output / "seedvr" / (key + ".png")) as restored:
        size = tuple(math.ceil(value / 32) * 32 for value in restored.size)
        reference = Image.new("RGB", size, (127, 127, 127))
        reference.paste(restored.convert("RGB"), (0, 0))
    return reference


def batches(groups, maximum_frames=16, maximum_pixels=8_000_000):
    """Bound mapped still lists by frame count and aggregate pixels, preserving stable order."""
    for dimensions, keys in groups.items():
        target = dimensions[-2:]
        count = max(1, min(maximum_frames, maximum_pixels // (target[0] * target[1])))
        for offset in range(0, len(keys), count):
            yield dimensions, keys[offset : offset + count]


def progress(output, plan, phase, **extra):
    """Expose meaningful phase counts for a running or resumed command."""
    atomic_json(
        output / "progress.json", dict(status=phase, complete=False, counts=plan["counts"], **extra)
    )


def preserve_shapes(output, plan):
    """Resample existing RGBA jointly for analytic silhouettes and rejected glow families."""
    done = 0
    for key, frame in plan["frames"].items():
        if frame["engine"] not in ("shape", "glow_preserve"):
            continue
        path = output / "tiles" / (key + ".png")
        if not path.exists():
            with Image.open(output / "source" / (key + ".png")) as source:
                # Pillow's RGBA resize filters premultiplied channels together.
                restored = source.convert("RGBA").resize(frame["size"], Image.Resampling.LANCZOS)
            atomic_png(restored, path)
        done += 1
    return done


def seed_phase(output, plan, client, maximum_frames=16):
    """Keep SeedVR loaded across batches; each mapped inference sees one still image."""
    groups = defaultdict(list)
    for key, frame in plan["frames"].items():
        if frame["engine"] not in ("seedvr", "hybrid"):
            continue
        logical, physical = placement(frame)
        dimensions = (
            logical[2] - logical[0],
            logical[3] - logical[1],
            physical[2] - physical[0],
            physical[3] - physical[1],
        )
        groups[dimensions].append(key)
    completed, total = 0, sum(map(len, groups.values()))
    for dimensions, keys in batches(groups, maximum_frames):
        pending = [k for k in keys if not (output / "seedvr" / (k + ".png")).exists()]
        if pending:
            inputs = [seed_input(output, k, plan["frames"][k])[0] for k in keys]
            batch_id = hashlib.sha256("".join(keys).encode()).hexdigest()
            progress(output, plan, "seedvr", completed=completed, total=total, current=keys)
            pngs, record = client.run(
                "seedvr", inputs, dimensions[-2:], output / "jobs/seedvr" / (batch_id + ".json")
            )
            for key, png in zip(keys, pngs):
                destination = output / "seedvr" / (key + ".png")
                destination.parent.mkdir(parents=True, exist_ok=True)
                destination.write_bytes(png)
        for key in keys:
            if (
                plan["frames"][key]["engine"] == "seedvr"
                and not (output / "tiles" / (key + ".png")).exists()
            ):
                with Image.open(output / "seedvr" / (key + ".png")) as restored:
                    atomic_png(restored.convert("RGBA"), output / "tiles" / (key + ".png"))
        completed += len(keys)
        print(f"SeedVR {completed}/{total} independent stills", flush=True)


def finish_native(output, key, frame, png):
    """Place native generated RGBA; alpha cleanup uses generated values exclusively."""
    with Image.open(io.BytesIO(png)) as generated:
        rgba = np.array(generated.convert("RGBA"))
    alpha = rgba[:, :, 3]
    native_alpha_valid = int(alpha.max()) > 0 and int(alpha.min()) < 255
    logical, physical = placement(frame)
    width, height = physical[2] - physical[0], physical[3] - physical[1]
    # The validated character outputs contain only alpha 1..3 in otherwise empty areas.
    rgba[alpha <= 3] = 0
    crop = Image.fromarray(rgba).crop((0, 0, width, height))
    tile = Image.new("RGBA", tuple(frame["size"]))
    tile.paste(crop, physical[:2])  # Rectangular placement, without a source alpha mask.
    generated_alpha = np.asarray(tile.getchannel("A")) > 16
    with Image.open(output / "source" / (key + ".png")) as source:
        original_alpha_values = np.asarray(
            source.getchannel("A").resize(frame["size"], Image.Resampling.NEAREST)
        )
        original_alpha = original_alpha_values > 16
    union = np.logical_or(generated_alpha, original_alpha).sum()
    iou = float(np.logical_and(generated_alpha, original_alpha).sum() / max(1, union))
    coverage = float(generated_alpha.sum() / max(1, original_alpha.sum()))
    original_mean = (
        float(original_alpha_values[original_alpha].mean()) if original_alpha.any() else 0.0
    )
    final_alpha_values = np.asarray(tile.getchannel("A"))
    generated_mean = (
        float(final_alpha_values[generated_alpha].mean()) if generated_alpha.any() else 0.0
    )
    opacity_ratio = generated_mean / max(1.0, original_mean)
    opacity_review = not 2 / 3 <= opacity_ratio <= 1.5
    borders = (alpha[:8], alpha[-8:], alpha[:, :8], alpha[:, -8:])
    border_max = max(int(edge.max()) for edge in borders)
    left, top, right, bottom = frame["bbox"]
    padding = (top - logical[1], logical[3] - bottom, left - logical[0], logical[2] - right)
    # Terrain corners and UI frames may legitimately touch the original canvas boundary.
    # Only a border with actual empty reference padding can reveal an unintended clipped object.
    empty_margin_max = max(
        (int(edge.max()) for edge, margin in zip(borders, padding) if margin >= 4), default=0
    )
    # Flags require visual review. None of these metrics alter generated RGB or alpha.
    # An unchanged UI alpha outline cannot prove its generated Chinese labels are correct.
    text_review = prompt_family(frame) == "ui"
    needs_review = (
        not native_alpha_valid
        or iou < 0.5
        or not 0.6 <= coverage <= 1.6
        or empty_margin_max > 32
        or text_review
        or opacity_review
    )
    record = dict(
        iou=iou,
        coverage_ratio=coverage,
        border_alpha_max=border_max,
        empty_margin_alpha_max=empty_margin_max,
        text_review_required=text_review,
        native_alpha_valid=native_alpha_valid,
        source_visible_alpha_mean=original_mean,
        generated_visible_alpha_mean=generated_mean,
        opacity_ratio=opacity_ratio,
        opacity_review_required=opacity_review,
        output_mask_reapplied=False,
        alpha_cleanup_threshold=3,
        source_alpha_used_for="rectangular-region-and-comparison-only",
        needs_review=needs_review,
    )
    atomic_json(output / "qa" / (key + ".json"), record)
    atomic_png(tile, output / ("review" if needs_review else "tiles") / (key + ".png"))
    return record


def qwen_phase(output, plan, client, maximum_frames=16):
    """Generate new color and alpha together, with family prompts and persistent raw masters."""
    groups = defaultdict(list)
    for key, frame in plan["frames"].items():
        if frame["engine"] != "hybrid":
            continue
        _, physical = placement(frame)
        target = tuple(
            math.ceil(v / 32) * 32 for v in (physical[2] - physical[0], physical[3] - physical[1])
        )
        groups[(prompt_family(frame), *target)].append(key)
    completed, total = 0, sum(map(len, groups.values()))
    for dimensions, keys in batches(groups, maximum_frames, 4_000_000):
        pending = [k for k in keys if not (output / "native-rgba" / (k + ".png")).exists()]
        if pending:
            inputs = [qwen_reference(output, k, plan["frames"][k]) for k in keys]
            batch_id = hashlib.sha256("".join(keys).encode()).hexdigest()
            progress(
                output, plan, "qwen-native-rgba", completed=completed, total=total, current=keys
            )
            pngs, record = client.run(
                "qwen",
                inputs,
                dimensions[-2:],
                output / "jobs/qwen" / (batch_id + ".json"),
                PROMPTS[dimensions[0]],
            )
            for key, png in zip(keys, pngs):
                destination = output / "native-rgba" / (key + ".png")
                destination.parent.mkdir(parents=True, exist_ok=True)
                destination.write_bytes(png)
        for key in keys:
            if not (output / "qa" / (key + ".json")).exists():
                finish_native(
                    output,
                    key,
                    plan["frames"][key],
                    (output / "native-rgba" / (key + ".png")).read_bytes(),
                )
        completed += len(keys)
        print(f"Qwen native RGBA {completed}/{total} independent stills", flush=True)


def finalize(output, plan):
    """Publish a complete profile only when every deduplicated image has an accepted tile."""
    missing = [key for key in plan["frames"] if not (output / "tiles" / (key + ".png")).exists()]
    method_overrides = {}
    material_overrides = {}
    for key, frame in plan["frames"].items():
        if frame["engine"] == "hybrid":
            qa_path = output / "qa" / (key + ".json")
            qa = json.loads(qa_path.read_text(encoding="utf-8")) if qa_path.exists() else None
            if qa is None or qa.get("needs_review"):
                missing.append(key)
            elif qa.get("visual_review", {}).get("method") == "original-rgba-joint-resampling":
                method_overrides[key] = qa["visual_review"]
            elif qa.get("visual_review", {}).get("method") == "gpt-image-water-projection":
                material_overrides[key] = qa["visual_review"]
    missing = sorted(set(missing))
    if missing:
        progress(output, plan, "review-required", missing=len(missing), keys=missing)
        raise ValueError(
            f"{len(missing)} frames missing or awaiting visual review; no complete profile written"
        )
    counts = dict(
        plan["counts"],
        reviewed_original_fallback_unique=len(method_overrides),
        reviewed_material_override_unique=len(material_overrides),
        accepted_native_unique=plan["counts"].get("hybrid_unique", 0) - len(method_overrides)
                              - len(material_overrides),
    )
    provenance = dict(plan["identity"], reviewed_original_fallbacks=method_overrides,
                      reviewed_material_overrides=material_overrides)
    profile = dict(
        format="h1-mission-texture-profile",
        version=1,
        complete=True,
        render=plan["identity"]["render"],
        source_sha256=plan["identity"]["source_sha256"],
        provenance=provenance,
        counts=counts,
        resources=plan["resources"],
    )
    atomic_json(output / "profile.json", profile)
    atomic_json(output / "progress.json", dict(status="complete", complete=True, counts=counts))
    return profile
