"""Stage selected tree textures and capture the actual Windows game with private fixtures."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess

from PIL import Image

from mission_assets.comfy_batch import atomic_json
from mission_assets.textures import load_profile, write_profile_texture


def file_sha256(path):
    """Read only the requested immutable archive/native texture for its evidence hash."""
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        while block := stream.read(1024*1024):
            digest.update(block)
    return digest.hexdigest()


def main():
    """Keep source game saves intact; never open an existing hardlinked texture for writing."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--assets", type=Path, default=Path(__file__).resolve().parents[2]/"assets/mission")
    parser.add_argument("--profile", type=Path, required=True)
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--run-dir", type=Path, required=True)
    parser.add_argument("--fixture", action="append", default=[], help="ID=private-save-path; repeat for each tree")
    parser.add_argument("--fixtures-json", type=Path, help="Recorded original-map fixtures from prepare_tree_fixtures.py")
    parser.add_argument("--desktop", action="store_true")
    args = parser.parse_args()
    fixtures = {}
    for item in args.fixture:
        resource_id, filename = item.split("=", 1)
        fixtures[int(resource_id)] = Path(filename).resolve()
    if args.fixtures_json:
        records = json.loads(args.fixtures_json.read_text(encoding="utf-8"))
        for record in records["fixtures"]:
            fixture = args.fixtures_json.parent/record["fixture"]
            if file_sha256(fixture) != record["sha256"]:
                parser.error("Private fixture changed")
            fixtures[record["resource_id"]] = fixture.resolve()
    if not fixtures:
        parser.error("Provide explicit private fixtures or --fixtures-json")
    game, output = args.game.resolve(), args.run_dir.resolve()
    if output == game or output.is_relative_to(game):
        parser.error("Use a new isolated directory outside the source game")
    manifest = json.loads((args.assets/"manifest.json").read_text(encoding="utf-8"))
    profile_root, resources, profile = load_profile(args.profile, args.assets, manifest)
    entries = {entry["id"]: entry for entry in manifest["entries"]}
    for resource_id, fixture in fixtures.items():
        if resource_id not in resources or not fixture.is_file():
            parser.error("Missing tree resource or explicit private fixture")
        if resources[resource_id]["columns"] != 1 or resources[resource_id]["rows"] != 1:
            parser.error("Tree capture expects a single static sprite per resource")
    archives = {}
    for name, field in [("DataLib.dat", "data_sha256"), ("DataLibIndex.dat", "index_sha256")]:
        archives[name] = file_sha256(game/"data"/name)
        if archives[name] != manifest["archive"][field]:
            parser.error("Game source archive mismatch: "+name)
    output.mkdir(parents=True, exist_ok=False)
    (output/"data/textures").mkdir(parents=True)
    for name in ["h1_mission.exe", "SDL2.dll", "mission-pc.ini"]:
        shutil.copy2(game/name, output/name)
    for source in (game/"data").iterdir():
        if source.is_file():
            if source.suffix.lower() in [".lysav", ".txt"]:
                shutil.copy2(source, output/"data"/source.name)
            else:
                os.link(source, output/"data"/source.name)
    for source in (game/"data/textures").glob("*.h1tx"):
        os.link(source, output/"data/textures"/source.name)
    for folder in ['fonts','terrain']:
        if (game/'data'/folder).is_dir():shutil.copytree(game/'data'/folder,output/'data'/folder)
    textures = []
    # Stage the entire selected candidate, including source variants with no map
    # instance. Every scene therefore uses the final neighbouring trees as well.
    for resource_id in resources:
        resource = resources[resource_id]
        temporary = output/f"{resource_id:05d}.h1tx.new"
        with temporary.open("wb") as stream:
            write_profile_texture(stream, resource, entries[resource_id]["image"], profile_root)
        expected = 32+resource["width"]*resource["height"]*4
        if temporary.stat().st_size != expected:
            raise RuntimeError("Native tree texture is truncated")
        texture = dict(resource_id=resource_id, bytes=expected, sha256=file_sha256(temporary),
                       physical=[resource["width"], resource["height"]])
        textures.append(texture)
        target = output/"data/textures"/f"{resource_id:05d}.h1tx"
        if target.exists() and file_sha256(target) == texture["sha256"]:
            temporary.unlink()
        else:
            temporary.replace(target)
    tests = Path(__file__).resolve().parents[1]/"tests"
    (output/"load.txt").write_text('700 81 1\n900 81 0\n1400 40 1\n1600 40 0\n2200 40 1\n2400 40 0\n', encoding="utf-8")
    environment = dict(os.environ, SDL_VIDEODRIVER="windows" if args.desktop else "dummy", SDL_AUDIODRIVER="dummy")
    results = []
    for resource_id, fixture in fixtures.items():
        shutil.copy2(fixture, output/"data/lyxz1.lysav")
        fixture_hash = file_sha256(fixture)
        name = f"tree-{resource_id}"
        process = subprocess.run([str(output/"h1_mission.exe"), "5000", name+".bmp", "load.txt"],
            cwd=output, env=environment, capture_output=True, text=True, timeout=40)
        log = process.stdout+process.stderr
        trace = (output/"native-trace.log").read_text(encoding="utf-8")
        (output/(name+".log")).write_text(log, encoding="utf-8")
        (output/(name+".trace")).write_text(trace, encoding="utf-8")
        if process.returncode or "failed=0" not in log or "RENDER_PENDING" in log or "BITMAP_OUTSIDE" in trace:
            raise RuntimeError("Game/render failed: "+name)
        if not re.search(rf"^TEXTURE_TILE {resource_id} 0$", trace, re.M):
            raise RuntimeError("Target tree was not rendered: "+name)
        if file_sha256(output/"data/lyxz1.lysav") != fixture_hash:
            raise RuntimeError("Test unexpectedly changed its private save")
        with Image.open(output/(name+".bmp")) as image:
            if image.size != tuple(profile["render"]):
                raise RuntimeError("Wrong framebuffer size")
            image.save(output/(name+".png"))
            image.resize((1280, 720), Image.Resampling.LANCZOS).convert("RGB").save(output/(name+".jpg"), quality=94)
        result = dict(resource_id=resource_id, exit_code=process.returncode, summary=log.strip().splitlines()[-1],
                      actual_tree_rendered=True, fixture_sha256=fixture_hash, fixture_unchanged=True,
                      render_pending=0, bitmap_outside=0)
        results.append(result)
        print(json.dumps(result), flush=True)
    atomic_json(output/"results.json", dict(executable_sha256=file_sha256(output/"h1_mission.exe"),
        profile_sha256=file_sha256(args.profile), video_driver=environment["SDL_VIDEODRIVER"],
        render=profile["render"], archives=archives, textures=textures, cases=results,
        offline_only_resources=sorted(set(resources)-set(fixtures)),
        scope="Selected original-map static render cases; unreferenced variants packed but offline only; unchanged native checks reused"))


if __name__ == "__main__":
    main()
