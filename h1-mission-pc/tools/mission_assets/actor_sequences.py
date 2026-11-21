"""Read actual runtime actor grids and restore ordered video context without changing game timing."""

import hashlib
import io
import json
from pathlib import Path
import struct

from PIL import Image, ImageDraw

from .comfy_batch import atomic_json
from .hybrid_plan import atomic_png
from .seedvr import neutral_rgb
from .temporal import held_context, inferred_cutout, place_cutout, shared_placement


def actor_layouts(assets):
    """Use type-4 runtime descriptors, rather than guessing animation from PNG compression tiles."""
    assets = Path(assets)
    manifest = json.loads((assets / "manifest.json").read_text(encoding="utf-8"))
    images = {e["id"]: e for e in manifest["entries"] if e["type"] == 1}
    layouts = {}
    for entry in manifest["entries"]:
        if entry["type"] != 4:
            continue
        raw = (assets / entry["editable"]).read_bytes()
        if len(raw) < 20:
            continue
        anchor_x, anchor_y, width, height, image_id, shadow_id = struct.unpack_from("<hh4H", raw)
        if not (3000 <= image_id < 4000 and image_id in images and width and height):
            continue
        image = images[image_id]
        meta = image["image"]
        if meta["width"] % width or meta["height"] % height:
            raise ValueError(f"Actor {image_id}: runtime grid does not divide its image")
        layout = dict(
            image_id=image_id,
            descriptor=entry["id"],
            shadow_id=shadow_id,
            frame_width=width,
            frame_height=height,
            anchor=[anchor_x, anchor_y],
            columns=meta["width"] // width,
            rows=meta["height"] // height,
            editable=image["editable"],
            descriptor_sha256=hashlib.sha256(raw).hexdigest(),
            image_sha256=hashlib.sha256((assets / image["editable"]).read_bytes()).hexdigest(),
        )
        if layout["columns"] not in (3, 8, 11, 17, 21):
            raise ValueError(f"Unrecognized runtime actor family: {image_id}")
        if image_id in layouts and layouts[image_id] != layout:
            raise ValueError(f"Conflicting runtime descriptors: {image_id}")
        layouts[image_id] = layout
    return list(layouts.values())


def direction_frames(assets, layout, direction):
    """Extract logical poses in exactly the order used by the runtime frame formula."""
    width, height = layout["frame_width"], layout["frame_height"]
    with Image.open(Path(assets) / layout["editable"]) as master:
        return [
            master.crop(
                (i * width, direction * height, (i + 1) * width, (direction + 1) * height)
            ).convert("RGBA")
            for i in range(layout["columns"])
        ]


def restore_direction(assets, output, layout, direction, render, client, hold=4, background_rgb=None):
    """Share temporal identity across one actor's action sheet at one viewing direction.

    Sheets contain action boundaries, not one naturally played animation. Repeated
    poses isolate low-FPS changes for the video VAE. An explicit contrasting RGB
    background may be tested for thin limbs; default neutral batches remain identical.
    Results remain review candidates.
    """
    output = Path(output)
    source = direction_frames(assets, layout, direction)
    target = (
        round(layout["frame_width"] * render[0] / 480),
        round(layout["frame_height"] * render[1] / 272),
    )
    sequence, selected = held_context(list(range(len(source))), hold)
    logical, physical = shared_placement(source, target)
    size = (physical[2] - physical[0], physical[3] - physical[1])
    folder = output / f"{layout['image_id']:05d}" / f"direction-{direction}"
    folder.mkdir(parents=True, exist_ok=True)
    identity = dict(
        layout=layout,
        direction=direction,
        render=list(render),
        hold=hold,
        sequence=sequence,
        selected={str(k): v for k, v in selected.items()},
        geometry=dict(logical=logical, physical=physical),
        version=1,
    )
    if background_rgb is not None:
        if len(background_rgb)!=3 or any(not 0<=value<=255 for value in background_rgb):
            raise ValueError('Use three valid background color channels')
        background_rgb=tuple(background_rgb)
        identity.update(background_rgb=list(background_rgb),version=2)
    identity_path = folder / "identity.json"
    if identity_path.exists() and json.loads(
        identity_path.read_text(encoding="utf-8")
    ) != json.loads(json.dumps(identity)):
        raise ValueError("Source, geometry or context changed; select a new output directory")
    atomic_json(identity_path, identity)
    result_path = folder / "result.json"
    if result_path.exists():
        result = json.loads(result_path.read_text(encoding="utf-8"))
        if all((folder / path).exists() for path in result["rgba"]):
            return result
        raise ValueError("Candidate files disappeared; inspect before resuming")
    inputs=[]
    for index in sequence:
        crop=source[index].crop(logical)
        if background_rgb is None:inputs.append(neutral_rgb(crop))
        else:
            board=Image.new('RGBA',crop.size,(*background_rgb,255));board.alpha_composite(crop)
            inputs.append(board.convert('RGB'))
    pngs, seed_record = client.run("seedvr_video", inputs, size, folder / "seed-video-job.json")
    restored = [
        Image.open(io.BytesIO(pngs[selected[i]])).convert("RGB") for i in range(len(source))
    ]
    for index, image in enumerate(restored):
        atomic_png(image, folder / "restored-rgb" / f"{index:03d}.png")
    # A model-only alpha is inferred from each restored pose. Original alpha is never attached.
    pngs, mask_record = client.run("birefnet", restored, size, folder / "birefnet-job.json")
    rgba_paths, cutouts = [], []
    for index, (rgb, png) in enumerate(zip(restored, pngs)):
        matte = Image.open(io.BytesIO(png)).getchannel("A")
        atomic_png(matte, folder / "inferred-alpha" / f"{index:03d}.png")
        tile = place_cutout(inferred_cutout(rgb, matte,127 if background_rgb is None else background_rgb), target, physical)
        path = f"rgba/{index:03d}.png"
        atomic_png(tile, folder / path)
        rgba_paths.append(path)
        cutouts.append(tile)
    make_comparison(source, cutouts, folder / "comparison.png")
    result = dict(
        image_id=layout["image_id"],
        direction=direction,
        original_frames=len(source),
        context_frames=len(sequence),
        output_size=target,
        rgba=rgba_paths,
        seed_prompt_id=seed_record["prompt_id"],
        mask_prompt_id=mask_record["prompt_id"],
        seed_seconds=seed_record["seconds"],
        mask_seconds=mask_record["seconds"],
        source_mask_reapplied=False,
        status="visual-review-required",
        complete=False,
        note="Model completion does not certify identity, silhouettes or action transitions.",
    )
    if background_rgb is not None:
        result.update(background_rgb=list(background_rgb),matte_strategy='contrast-background-specific')
    atomic_json(result_path, result)
    return result


def make_comparison(sources, cutouts, path):
    """Keep source and candidate poses aligned, and reveal matte fringes on two backgrounds."""
    width = 220
    height = round(width * sources[0].height / sources[0].width)
    sheet = Image.new("RGB", (len(sources) * width, (height + 24) * 3), (65, 65, 65))
    draw = ImageDraw.Draw(sheet)
    for row, (images, color, label) in enumerate(
        [
            (sources, 127, "source"),
            (cutouts, 127, "video + BiRef / gray"),
            (cutouts, 245, "video + BiRef / white"),
        ]
    ):
        for index, image in enumerate(images):
            canvas = Image.new("RGBA", image.size, (color, color, color, 255))
            canvas.alpha_composite(image)
            method = Image.Resampling.NEAREST if row == 0 else Image.Resampling.LANCZOS
            sheet.paste(
                canvas.convert("RGB").resize((width, height), method),
                (index * width, row * (height + 24)),
            )
            draw.text(
                (index * width + 4, row * (height + 24) + height + 4),
                f"{label} / {index}",
                fill="white",
            )
    atomic_png(sheet, path)
