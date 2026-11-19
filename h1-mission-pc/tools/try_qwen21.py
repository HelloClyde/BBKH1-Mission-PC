"""Try native RGBA sprite restoration and save the server PNG without replacing its alpha."""
import argparse
import io
import json
from pathlib import Path
import time

import numpy as np
from PIL import Image

from mission_assets.qwen21 import Qwen21Client, inspect_native_rgba

ROOT = Path(__file__).resolve().parents[1]
CHARACTER_PROMPT = (
    "This is an RGBA image with transparency. "
    "请将参考图中这一帧等距俯视角RPG人物精细化，作为同一游戏角色的高清替换素材。"
    "保持原来的姿势、视角、身体比例、盔甲配色、武器位置，以及人物在完整透明画布中的占比和双脚落点。"
    "补足盔甲与武器细节，让新的RGB轮廓与新的透明度自然一致，边缘细腻干净，"
    "人物以外保留真正透明区域，武器和身体间的空隙也应透明。"
    "保持游戏预渲染精灵的美术风格，不增加背景、地面、投影、描边或文字。"
    "The image has alpha channel and the background is transparent."
)
EFFECT_PROMPT = (
    "This is an RGBA image with transparency. "
    "请把参考图这一帧游戏魔法特效精细化为高清RGBA素材。保持原光束、光环、粒子的位置、"
    "方向、颜色和画布占比，精细恢复亮部和渐隐过渡。透明度应与新生成的光晕共同生成，"
    "光晕边缘自然衰减，空白区域真正透明。不添加背景、人物、文字或实色底板。"
    "The image has alpha channel and the background is transparent."
)


def main():
    """Record native alpha differences and provenance without clipping to the old silhouette."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--assets", type=Path, default=ROOT.parent / "assets/mission")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--server", default="http://127.0.0.1:8188")
    parser.add_argument("--comfy-input", type=Path)
    parser.add_argument("--id", type=int, default=3001)
    parser.add_argument("--frame", type=int, default=0)
    parser.add_argument("--width", type=int, default=800)
    parser.add_argument("--height", type=int, default=800)
    parser.add_argument("--steps", type=int, default=25)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--cache-device", choices=["auto", "cpu", "gpu", "off"], default="auto",
                        help="Prefix-cache location; CPU reduces VRAM use without reducing cache precision")
    parser.add_argument("--prompt", type=Path, help="Optional UTF-8 prompt for a different asset family")
    parser.add_argument("--reference-file", type=Path,
                        help="Optional uncut restored RGB reference; source alpha remains comparison-only")
    args = parser.parse_args()
    if any(value < 32 or value % 32 for value in (args.width, args.height)):
        parser.error("Use positive multiples of 32 for native Qwen dimensions")
    output = args.out.resolve()
    if output.is_relative_to(args.assets.resolve()):
        parser.error("Keep trials outside original assets")
    output.mkdir(parents=True, exist_ok=True)
    basename = f"{args.id:05d}-{args.frame:05d}"
    if (output / (basename + "-qwen21.png")).exists():
        parser.error("This trial already exists; select another output directory or seed")
    manifest = json.loads((args.assets / "manifest.json").read_text(encoding="utf-8"))
    entry = next(item for item in manifest["entries"] if item["id"] == args.id and item["type"] == 1)
    metadata = entry["image"]
    if not 0 <= args.frame < metadata["tile_count"]:
        parser.error("Frame index is outside the original tile grid")
    width, height = metadata["tile_width"], metadata["tile_height"]
    columns = metadata["width"] // width
    x, y = args.frame % columns * width, args.frame // columns * height
    with Image.open(args.assets / entry["editable"]) as atlas:
        reference = atlas.convert("RGBA").crop((x, y, x + width, y + height))
    reference.save(output / (basename + "-source.png"))
    original_source = reference
    if args.reference_file:
        with Image.open(args.reference_file) as restored:
            reference = restored.convert("RGBA")
        reference.save(output / (basename + "-reference.png"))
    prompt = (args.prompt.read_text(encoding="utf-8") if args.prompt else
              EFFECT_PROMPT if args.id == 65 else CHARACTER_PROMPT)
    client = Qwen21Client(args.server, input_directory=args.comfy_input)
    while True:
        queue = client.get("/queue")
        if not queue.get("queue_running") and not queue.get("queue_pending"):
            break
        print("Waiting for the shared ComfyUI queue", flush=True)
        time.sleep(30)
    print(f"Native Qwen Image 2.1 RGBA: ID {args.id} frame {args.frame}, {args.width}x{args.height}", flush=True)
    png, record = client.generate(reference, prompt, (args.width, args.height), args.seed, args.steps,
                                  args.cache_device)
    destination = output / (basename + "-qwen21.png")
    destination.write_bytes(png)  # Exact server PNG; no mask replacement or alpha cleanup.
    try:
        record.update(inspect_native_rgba(png, (args.width, args.height)))
    except ValueError as error:
        record.update(validation="failed", error=str(error))
        (output / (basename + "-trial.json")).write_text(json.dumps(record, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
        raise SystemExit(f"Native RGBA validation failed; raw server PNG retained at {destination}: {error}")
    with Image.open(io.BytesIO(png)) as generated:
        alpha = np.asarray(generated.getchannel("A"))
        old_alpha = np.asarray(original_source.getchannel("A").resize(generated.size, Image.Resampling.LANCZOS))
        record.update(resource_id=args.id, frame=args.frame, output_size=list(generated.size),
                      reference_file=str(args.reference_file) if args.reference_file else None,
                      reference_alpha_extrema=list(reference.getchannel("A").getextrema()),
                      alpha_min=int(alpha.min()), alpha_max=int(alpha.max()),
                      fully_transparent_pixels=int((alpha == 0).sum()),
                      fully_opaque_pixels=int((alpha == 255).sum()),
                      partial_alpha_pixels=int(((alpha > 0) & (alpha < 255)).sum()),
                      alpha_differs_from_resized_source=bool(np.any(alpha != old_alpha)),
                      alpha_difference_pixels=int((alpha != old_alpha).sum()))
    (output / (basename + "-trial.json")).write_text(json.dumps(record, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in record.items() if key not in ("workflow", "server_file")}))


if __name__ == "__main__":
    main()
