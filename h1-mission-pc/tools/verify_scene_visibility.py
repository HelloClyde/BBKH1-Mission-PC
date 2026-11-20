"""Exercise the real SDL game with staged scene textures and a private save copy."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

from PIL import Image


def main():
    """Capture menu, changed camera positions and a repeated walking route."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, required=True, help="Packaged game directory")
    parser.add_argument("--run-dir", type=Path, required=True, help="New isolated acceptance directory")
    parser.add_argument("--desktop", action="store_true", help="Use the real Windows video driver")
    args = parser.parse_args()
    game, output = args.game.resolve(), args.run_dir.resolve()
    output.mkdir(parents=True, exist_ok=False)
    for name in ("h1_mission.exe", "SDL2.dll", "mission-pc.ini"):
        shutil.copy2(game / name, output / name)
    (output / "data/textures").mkdir(parents=True)
    for source in (game / "data").iterdir():
        if source.is_file():
            if source.name.lower().endswith((".lysav", ".txt")):
                shutil.copy2(source, output / "data" / source.name)
            else:
                os.link(source, output / "data" / source.name)
    for source in (game / "data/textures").glob("*.h1tx"):
        os.link(source, output / "data/textures" / source.name)
    tests = Path(__file__).resolve().parents[1] / "tests"
    load = (tests / "load.txt").read_text(encoding="utf-8")
    (output / "load.txt").write_text(load, encoding="utf-8")
    (output / "east.txt").write_text(load + "\n3000 79 1\n9000 79 0\n", encoding="utf-8")
    shutil.copy2(tests / "visibility-walk.txt", output / "walk.txt")
    menu = load + '\n2500 41 1\n2700 41 0\n'
    (output / 'menu.txt').write_text(menu, encoding='utf-8')
    (output / 'menu-return.txt').write_text(menu +
        '3000 81 1\n3080 81 0\n3250 81 1\n3330 81 0\n3500 81 1\n3580 81 0\n3800 40 1\n3900 40 0\n', encoding='utf-8')
    environment = dict(os.environ, SDL_AUDIODRIVER="dummy")
    environment["SDL_VIDEODRIVER"] = "windows" if args.desktop else "dummy"
    cases = [("title", 1200, None), ("city", 3000, "load.txt"),
             ("east", 9500, "east.txt"), ("walk", 42500, "walk.txt"),
             ("menu", 3500, "menu.txt"), ("menu-return", 4500, "menu-return.txt")]
    results = []
    for name, duration, script in cases:
        command = [str(output / "h1_mission.exe"), str(duration), name + ".bmp"]
        if script:
            command.append(script)
        process = subprocess.run(command, cwd=output, env=environment, capture_output=True,
                                 text=True, timeout=duration / 1000 + 40)
        trace = (output / "native-trace.log").read_text(encoding="utf-8")
        log = process.stdout + process.stderr
        (output / (name + ".trace")).write_text(trace, encoding="utf-8")
        (output / (name + ".log")).write_text(log, encoding="utf-8")
        if process.returncode or "failed=0" not in log or "RENDER_PENDING" in log:
            raise RuntimeError(f"{name}: game or render ordering failed; inspect saved logs")
        if "BITMAP_OUTSIDE" in trace:
            raise RuntimeError(f"{name}: positive-area source crop outside atlas")
        loaded = sorted(set(map(int, re.findall(r"^TEXTURE (\d+)", trace, re.M))))
        if name == "title" and not {1, 2}.issubset(loaded):
            raise RuntimeError("Menu did not load its actual HD replacements")
        if name != "title" and not {741, 8024, 8025}.issubset(loaded):
            raise RuntimeError("Town did not load its actual HD map/building replacements")
        if name in ('menu', 'menu-return') and not {28, 29}.issubset(loaded):
            raise RuntimeError('System menu did not load its original-artwork SeedVR textures')
        body_frames = sorted(set(map(int, re.findall(r'^TEXTURE_TILE 3001 (\d+)', trace, re.M))))
        walk_directions = sorted({frame // 21 for frame in body_frames if 3 <= frame % 21 <= 10})
        if name == 'walk' and walk_directions != list(range(8)):
            raise RuntimeError(f'Walking direction coverage incomplete: {walk_directions}')
        with Image.open(output / (name + ".bmp")) as image:
            if image.size != (2560, 1440):
                raise RuntimeError("Capture is not the configured QHD framebuffer")
            image.save(output / (name + ".png"))
            image.resize((1280, 720), Image.Resampling.LANCZOS).convert("RGB").save(
                output / (name + ".jpg"), quality=92)
        result = dict(case=name, exit_code=process.returncode, loaded_textures=loaded,
                      summary=log.strip().splitlines()[-1], render_pending=0, bitmap_outside=0,
                      body_frames=body_frames, walking_directions=walk_directions)
        results.append(result)
        print(json.dumps(result), flush=True)
    headers = {}
    for source in (output / "data/textures").glob("*.h1tx"):
        with source.open("rb") as stream:
            magic, version, lw, lh, pw, ph, columns, rows = struct.unpack("<4s7I", stream.read(32))
        if magic != b"H1TX" or version != 1 or source.stat().st_size != 32 + pw*ph*columns*rows*4:
            raise RuntimeError(f"Corrupt texture: {source}")
        headers[source.stem] = dict(logical=[lw, lh], pixels=[pw, ph], grid=[columns, rows])
    evidence = dict(executable_sha256=hashlib.sha256((output / "h1_mission.exe").read_bytes()).hexdigest(),
                    video_driver=environment["SDL_VIDEODRIVER"], cases=results,
                    texture_headers=headers, scope="Menu and town walking; not a full-game art review")
    (output / "results.json").write_text(json.dumps(evidence, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
