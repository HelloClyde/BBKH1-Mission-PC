"""Exercise configured Windows render sizes and real 2x/4x PNG imports in isolated data."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess

from PIL import Image
from mission_assets import archive

ROOT = Path(__file__).resolve().parents[1]


def stage_program(build, target):
    target.mkdir(parents=True, exist_ok=True)
    for name in ("h1_mission.exe", "SDL2.dll"):
        shutil.copy2(build / name, target / name)


def stage_original_data(build, target):
    target.mkdir()
    for name in ("DataLib.dat", "DataLibIndex.dat", "HZK_LIB.BIN", "ascii.bin", "cjk16.bin"):
        try:
            os.link(build / "data" / name, target / name)
        except OSError:
            shutil.copy2(build / "data" / name, target / name)
    shutil.copy2(build / "data/LyxzConfigInf.txt", target / "LyxzConfigInf.txt")


def run_title(case, width, height, desktop):
    window_width, window_height = min(width, 1280), min(height, 720)
    (case / "mission-pc.ini").write_text(
        f"[display]\nwindow_width={window_width}\nwindow_height={window_height}\n"
        f"render_width={width}\nrender_height={height}\nfilter=nearest\n"
        "[assets]\ntexture_directory=data/textures\ncache_mb=64\n", encoding="utf-8")
    env = os.environ.copy()
    env.update(SDL_VIDEODRIVER="windows" if desktop else "dummy", SDL_AUDIODRIVER="dummy")
    result = subprocess.run([str(case / "h1_mission.exe"), "800", "title.bmp"],
                            cwd=case, env=env, capture_output=True, text=True, timeout=30)
    (case / "run.log").write_text(result.stdout + result.stderr, encoding="utf-8")
    if result.returncode or "failed=0" not in result.stderr:
        raise AssertionError(result.stderr)
    with Image.open(case / "title.bmp") as capture:
        if capture.size != (width, height):
            raise AssertionError((capture.size, width, height))
    return dict(render=[width, height], window=[window_width, window_height], exit_code=result.returncode)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, required=True)
    parser.add_argument("--run-dir", type=Path, required=True)
    parser.add_argument("--assets", type=Path, default=ROOT.parent / "assets/mission")
    parser.add_argument("--desktop", action="store_true")
    args = parser.parse_args()
    build, stage = args.build.resolve(), args.run_dir.resolve()
    if stage.exists():
        raise SystemExit("Use a fresh run directory to protect existing tests and saves")
    stage.mkdir(parents=True)
    report = dict(video="windows" if args.desktop else "dummy", resolutions=[], native_textures=[])
    for width, height in ((480, 272), (1280, 720), (1920, 1080)):
        case = stage / f"render-{width}x{height}"
        stage_program(build, case)
        stage_original_data(build, case / "data")
        report["resolutions"].append(run_title(case, width, height, args.desktop))
    # Only the test's private copy is edited; repository master PNGs remain untouched.
    fixture = stage / "assets-fixture"
    shutil.copytree(args.assets, fixture)
    with Image.open(fixture / "images/00001.png") as source:
        original = source.convert("RGBA")
    for scale in (2, 4):
        case = stage / f"native-texture-{scale}x"
        stage_program(build, case)
        width, height = original.width * scale, original.height * scale
        image = original.resize((width, height), Image.Resampling.NEAREST)
        for y in range(40, 56):
            for x in range(40, 72):
                image.putpixel((x, y), (0x12, 0x34, 0x56, 255) if x % 2 == 0 else (0xab, 0xcd, 0xef, 255))
        image.save(fixture / "images/00001.png")
        packed = archive.pack(fixture, case / "data")
        assert packed["native_texture_resource_ids"] == [1], packed
        assert packed["original_data_matches"] and packed["original_index_matches"]
        entry = run_title(case, width, height, args.desktop)
        with Image.open(case / "title.bmp") as capture:
            capture = capture.convert("RGB")
            matched = sum(capture.getpixel((x, y)) == ((0x12, 0x34, 0x56) if x % 2 == 0 else (0xab, 0xcd, 0xef))
                          for y in range(40, 56) for x in range(40, 72))
        assert matched == 512, matched  # A 480x272 intermediate framebuffer loses these alternating subpixels.
        trace = (case / "native-trace.log").read_text()
        assert f"physical={width}x{height}" in trace
        entry.update(scale=scale, native_detail_pixels=matched, original_data_matches=True)
        report["native_textures"].append(entry)
    report["executable_sha256"] = hashlib.sha256((build / "h1_mission.exe").read_bytes()).hexdigest()
    archive.write_json(stage / "display-acceptance.json", report)
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
