"""Unpack resource IDs into editable files and rebuild DataLib without renumbering."""
from collections import Counter
import hashlib
import html
import json
import os
from pathlib import Path
import shutil
import struct
import tempfile
import wave
import zlib

from PIL import Image

from .images import decode_image, encode_image, pixel_digest
from .textures import write_texture, load_profile, write_profile_texture

INDEX_RECORD = struct.Struct("<III")
SAMPLE_RATE = 11025  # game_clock_initialize writes 0x2b11 to the SDL audio descriptor.
SUPPORT_FILES = ("HZK_LIB.BIN", "ascii.bin", "cjk16.bin", "LyxzConfigInf.txt")


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def asset_path(root, relative):
    """Resolve manifest paths inside the asset tree, including on Windows."""
    path = (root / relative).resolve()
    if not path.is_relative_to(root.resolve()):
        raise ValueError(f"Asset path escapes the source tree: {relative}")
    return path


def write_json(path, value):
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def pack_terrain_assets(profile_root, destination, profile):
    """Select one accepted ground renderer and remove superseded runtime overlays only."""
    policy = profile.get('terrain', {})
    terrain = destination / 'terrain'
    if policy.get('mode') == 'atlas':
        ids = policy.get('resource_ids', [])
        if not ids or any(type(value) is not int or not 1 <= value <= 65535 for value in ids) or len(set(ids)) > 256:
            raise ValueError('Atlas ground requires explicit valid resource IDs')
        resource_ids = {resource['id'] for resource in profile['resources']}
        if not set(ids) <= resource_ids:
            raise ValueError('Atlas ground IDs are absent from the texture profile')
        terrain.mkdir(parents=True, exist_ok=True)
        for resource_id in ids:
            (terrain / f'world-{resource_id:05d}.h1wg').unlink(missing_ok=True)
        (terrain / 'grass-detail.h1td').unlink(missing_ok=True)
        receipt = dict(format='h1-atlas-ground-selection', version=1, resource_ids=sorted(set(ids)),
                       revision=policy.get('revision'), legacy_world_overlay=False, legacy_grass_detail=False)
        write_json(terrain / 'atlas-ground.json', receipt)
        # The small bounded runtime selector enables continuous, unfiltered atlas sampling.
        selected = receipt['resource_ids']
        (terrain / 'atlas-ground.h1at').write_bytes(
            struct.pack('<4sII', b'H1AT', 1, len(selected)) + struct.pack('<' + 'I' * len(selected), *selected))
        return {'terrain_atlas': receipt}
    if policy.get('mode') not in (None, 'world'):
        raise ValueError('Unknown terrain rendering policy')
    (terrain / 'atlas-ground.h1at').unlink(missing_ok=True)
    (terrain / 'atlas-ground.json').unlink(missing_ok=True)
    from .ground_detail import pack_ground_detail
    from .ground_world_pack import pack_world_ground
    result = {}
    detail = pack_ground_detail(profile_root / 'ground-detail', terrain)
    if detail is not None:
        result['ground_detail'] = detail
    else:
        (terrain / 'grass-detail.h1td').unlink(missing_ok=True)
    world = pack_world_ground(profile_root / 'world-ground', terrain)
    if world is not None:
        result['world_ground'] = world
    return result


def write_catalog(root, entries):
    """Build an offline image browser with small first-frame previews and stable resource IDs."""
    cards = []
    for entry in entries:
        if entry["type"] != 1:
            continue
        metadata = entry["image"]
        relative = html.escape(entry["editable"], quote=True)
        preview = html.escape(entry["preview"], quote=True)
        description = (f'ID {entry["id"]:05d} · {metadata["width"]}×{metadata["height"]} · '
                       f'{metadata["tile_count"]} tiles · {metadata["bits_per_pixel"]} bit')
        cards.append(f'<a class="card" href="{relative}" data-id="{entry["id"]}">'
                     f'<img loading="lazy" src="{preview}" alt="{description}">'
                     f'<span>{description}</span></a>')
    page = '''<!doctype html><html lang="zh-CN"><meta charset="utf-8">
<title>使命素材索引</title><style>
body{font:15px system-ui;margin:24px;background:#20232a;color:#eee}
input{padding:10px;font:inherit}main{display:flex;flex-wrap:wrap;gap:12px;margin-top:20px}
.card{display:flex;flex-direction:column;align-items:center;justify-content:space-between;
width:190px;padding:12px;background:#333944;color:#eee;text-decoration:none;border-radius:8px}
img{max-width:160px;max-height:128px;image-rendering:pixelated;
background:repeating-conic-gradient(#aaa 0% 25%,#eee 0% 50%) 50%/16px 16px}
span{font-size:12px;margin-top:12px}</style>
<h1>使命素材索引</h1><p>预览展示图集的第一格；点击打开完整 PNG。ID 与游戏资源编号一致。</p>
<label>资源 ID：<input type="search" id="search" placeholder="例如 1、3100"></label><main>
''' + "\n".join(cards) + '''</main><script>
document.getElementById('search').addEventListener('input',e=>{
const value=e.target.value.trim();document.querySelectorAll('.card').forEach(card=>{
card.style.display=!value||card.dataset.id.includes(value)?'flex':'none';});});
</script></html>'''
    (root / "catalog.html").write_text(page + "\n", encoding="utf-8")


def unpack(data_directory, destination, progress=print):
    """Extract all index slots, raw records, PNG atlases, WAV audio and runtime fonts."""
    data_directory, destination = Path(data_directory), Path(destination)
    if destination.exists() and any(destination.iterdir()):
        raise ValueError("Unpack destination must be empty")
    index = (data_directory / "DataLibIndex.dat").read_bytes()
    data = (data_directory / "DataLib.dat").read_bytes()
    if len(index) % INDEX_RECORD.size:
        raise ValueError("Index length is not divisible by 12")
    destination.mkdir(parents=True, exist_ok=True)
    entries, empty_slots, cursor = [], [], 0
    rows = list(INDEX_RECORD.iter_unpack(index))
    for resource_id, (key, offset, size) in enumerate(rows, 1):
        if not any((key, offset, size)):
            continue
        if offset != cursor or offset + size > len(data):
            raise ValueError(f"Non-contiguous or out-of-range resource ID {resource_id}")
        if key and key & 0xffff != resource_id:
            raise ValueError(f"Index key does not match resource ID {resource_id}")
        if not size:
            empty_slots.append(dict(id=resource_id, key=key))
            continue
        payload = data[offset:offset + size]
        cursor += size
        resource_type = key >> 16
        entry = dict(id=resource_id, key=key, type=resource_type, source_offset=offset,
                     source_size=size, source_sha256=sha256(payload))
        stem = f"{resource_id:05d}"
        if resource_type == 1:
            entry["original"] = f"original/images/{stem}.h1img.z"
            entry["editable"] = f"images/{stem}.png"
            entry["preview"] = f"previews/{stem}.png"
            for name in ("original", "editable", "preview"):
                asset_path(destination, entry[name]).parent.mkdir(parents=True, exist_ok=True)
            asset_path(destination, entry["original"]).write_bytes(zlib.compress(payload, 9))
            image, metadata = decode_image(payload)
            entry["image"] = metadata
            entry["pixel_sha256"] = pixel_digest(image)
            image.save(asset_path(destination, entry["editable"]), compress_level=6)
            entry["editable_sha256"] = sha256(asset_path(destination, entry["editable"]).read_bytes())
            preview = image.crop((0, 0, metadata["tile_width"], metadata["tile_height"]))
            preview.thumbnail((160, 128), Image.Resampling.NEAREST)
            preview.save(asset_path(destination, entry["preview"]))
        elif resource_type == 9:
            if size % 2:
                raise ValueError(f"Odd PCM length in resource ID {resource_id}")
            entry["editable"] = f"audio/{stem}.wav"
            entry["audio"] = dict(sample_rate=SAMPLE_RATE, channels=1, sample_width=2)
            path = asset_path(destination, entry["editable"])
            path.parent.mkdir(parents=True, exist_ok=True)
            with wave.open(str(path), "wb") as output:
                output.setparams((1, 2, SAMPLE_RATE, size // 2, "NONE", "not compressed"))
                output.writeframes(payload)
        else:
            folder, extension = {2: ("scripts", "script"), 3: ("maps", "map")}.get(
                resource_type, (f"records/type-{resource_type:02d}", "record"))
            entry["editable"] = f"{folder}/{stem}.{extension}"
            path = asset_path(destination, entry["editable"])
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(payload)
        entries.append(entry)
        if len(entries) % 100 == 0:
            progress(f"Unpacked {len(entries)} resources", flush=True)
    if cursor != len(data):
        raise ValueError("Data archive has unreferenced trailing bytes")
    support = []
    for name in SUPPORT_FILES:
        relative = ("defaults/" if name.endswith(".txt") else "fonts/") + name
        output = asset_path(destination, relative)
        output.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(data_directory / name, output)
        support.append(dict(path=relative, runtime_name=name, sha256=sha256(output.read_bytes())))
    manifest = dict(format="h1-mission-editable-assets", version=1,
                    archive=dict(index_slots=len(rows), index_sha256=sha256(index),
                                 data_sha256=sha256(data), data_bytes=len(data)),
                    empty_slots=empty_slots, entries=entries, support_files=support)
    write_json(destination / "manifest.json", manifest)
    write_catalog(destination, entries)
    return dict(resources=len(entries), types=dict(Counter(str(e["type"]) for e in entries)),
                archive=manifest["archive"])


def load_manifest(root):
    manifest = json.loads((root / "manifest.json").read_text(encoding="utf-8"))
    if manifest.get("format") != "h1-mission-editable-assets" or manifest.get("version") != 1:
        raise ValueError("Unsupported asset manifest")
    return manifest


def resize_logical_tiles(image, metadata):
    """Downsample an integer-scale HD master one tile at a time to prevent frame bleeding."""
    width, height = metadata["width"], metadata["height"]
    scale = image.width // width
    if scale < 1 or image.size != (width * scale, height * scale):
        raise ValueError("HD PNG must use a uniform integer scale of the original atlas")
    output = Image.new("RGBA", (width, height))
    tile_width, tile_height = metadata["tile_width"], metadata["tile_height"]
    for top in range(0, height, tile_height):
        for left in range(0, width, tile_width):
            tile = image.crop((left * scale, top * scale, (left + tile_width) * scale,
                               (top + tile_height) * scale))
            output.paste(tile.resize((tile_width, tile_height), Image.Resampling.LANCZOS),
                         (left, top))
    if metadata["bits_per_pixel"] == 24:
        output.putalpha(output.getchannel("A").point(lambda value: 255 if value >= 128 else 0))
    return output


def load_editable_png(path, allow_hd):
    """Load a bounded atlas; explicitly allow 4x masters of the largest original sheets."""
    pixel_limit = 256_000_000 if allow_hd else 64_000_000
    previous_limit = Image.MAX_IMAGE_PIXELS
    try:
        Image.MAX_IMAGE_PIXELS = pixel_limit
        with Image.open(path) as source:
            if source.format != "PNG":
                raise ValueError(f"Editable image must be PNG: {path}")
            if source.width * source.height > pixel_limit:
                raise ValueError(f"Editable PNG exceeds {pixel_limit} pixels: {path}")
            return source.convert("RGBA")
    except Image.DecompressionBombError as error:
        raise ValueError(f"Editable PNG exceeds the supported atlas size: {path}") from error
    finally:
        Image.MAX_IMAGE_PIXELS = previous_limit


def resource_payload(root, entry, resize_images=False, texture_writer=None):
    """Reuse original image encodings unless PNG pixels changed; import other files directly."""
    editable = asset_path(root, entry["editable"])
    if entry["type"] == 1:
        original = zlib.decompress(asset_path(root, entry["original"]).read_bytes())
        if sha256(original) != entry["source_sha256"]:
            raise ValueError(f'Original image backup checksum mismatch: ID {entry["id"]}')
        if sha256(editable.read_bytes()) == entry["editable_sha256"]:
            return original
        image = load_editable_png(editable, allow_hd=True)
        size = (entry["image"]["width"], entry["image"]["height"])
        if image.size != size and resize_images:
            # Explicit export option only: the editable HD master file is never overwritten.
            image = resize_logical_tiles(image, entry["image"])
        elif image.size != size and texture_writer:
            texture_writer(entry, image)
            return original  # Original geometry and data remain the compatibility fallback.
        if image.size == size and pixel_digest(image) == entry["pixel_sha256"]:
            return original
        return encode_image(image, entry["image"])
    if entry["type"] == 9:
        with wave.open(str(editable), "rb") as source:
            if (source.getnchannels(), source.getsampwidth(), source.getframerate(),
                    source.getcomptype()) != (1, 2, SAMPLE_RATE, "NONE"):
                raise ValueError(f"Audio must be mono 16-bit PCM at {SAMPLE_RATE} Hz: {editable}")
            return source.readframes(source.getnframes())
    return editable.read_bytes()


def pack(source_directory, destination, resize_images=False, profile_path=None, texture_sink=None, compressed=False):
    """Recalculate every size/offset and preserve existing saves in ordinary directory builds.

    A streaming texture_sink receives each closed temporary atlas and its resource ID;
    the caller archives it before we release it, instead of assembling a runtime tree.
    """
    root, destination = Path(source_directory).resolve(), Path(destination).resolve()
    if texture_sink and destination.exists():
        raise ValueError("Streaming textures requires a fresh staging directory")
    if destination.is_relative_to(root):
        raise ValueError("Pack output must be outside the editable asset tree")
    manifest = load_manifest(root)
    profile_root, profile_resources, profile = None, {}, None
    if profile_path:
        if resize_images:
            raise ValueError("A native-resolution profile cannot be combined with --resize-images")
        profile_root, profile_resources, profile = load_profile(profile_path, root, manifest)
    slots = manifest["archive"]["index_slots"]
    if not isinstance(slots, int) or not 1 <= slots <= 65535:
        raise ValueError("Invalid index slot count")
    entries = {entry["id"]: entry for entry in manifest["entries"]}
    empty = {entry["id"]: entry for entry in manifest["empty_slots"]}
    if (len(entries) != len(manifest["entries"]) or len(empty) != len(manifest["empty_slots"])
            or entries.keys() & empty.keys()
            or any(not 1 <= key <= slots for key in entries.keys() | empty.keys())):
        raise ValueError("Duplicate or out-of-range resource IDs in manifest")
    destination.mkdir(parents=True, exist_ok=True)
    index, offset, changed = bytearray(slots * INDEX_RECORD.size), 0, []
    texture_directory = asset_path(destination, "textures")
    previous_ids = []
    texture_manifest = texture_directory / "manifest.json"
    if texture_manifest.exists():
        previous = json.loads(texture_manifest.read_text(encoding="utf-8"))
        if previous.get("format") != "h1tx-set" or previous.get("version") != 1:
            raise ValueError("Invalid generated texture manifest format")
        previous_ids = [item["id"] for item in previous.get("textures", [])]
        if any(not isinstance(value, int) or not 1 <= value <= slots for value in previous_ids):
            raise ValueError("Invalid generated texture manifest")
    temporary_paths = []
    texture_imports = []

    def finish_texture(entry, path, metadata):
        """Compress a completed atlas before publication, keeping the editing inputs read-only."""
        if compressed == 'compact':
            from .image_pack import compress_generated_image
            metadata['storage'] = compress_generated_image(path, entry['id'])
        elif compressed:
            from .compression import compress_generated_asset
            metadata['storage'] = compress_generated_asset(path)
        texture_imports.append(dict(id=entry['id'], temporary=path, **metadata))
        if texture_sink:
            texture_sink(path, entry['id'])
            path.unlink()

    def stage_texture(entry, image):
        with tempfile.NamedTemporaryFile(dir=destination, delete=False) as texture_file:
            path = Path(texture_file.name)
            temporary_paths.append(path)
            metadata = write_texture(texture_file, image, entry["image"])
        finish_texture(entry, path, metadata)

    def stage_profile(entry, resource):
        with tempfile.NamedTemporaryFile(dir=destination, delete=False) as texture_file:
            path = Path(texture_file.name)
            temporary_paths.append(path)
            if any(isinstance(tile, dict) and "original_frame" in tile for tile in resource["tiles"]):
                with Image.open(asset_path(root, entry["editable"])) as original_atlas:
                    metadata = write_profile_texture(texture_file, resource, entry["image"], profile_root,
                                                     original_atlas=original_atlas)
            else:
                metadata = write_profile_texture(texture_file, resource, entry["image"], profile_root)
        finish_texture(entry, path, metadata)

    try:
        with tempfile.NamedTemporaryFile(dir=destination, delete=False) as data_file:
            data_path = Path(data_file.name)
            temporary_paths.append(data_path)
            for resource_id in range(1, slots + 1):
                if resource_id in entries:
                    entry = entries[resource_id]
                    if entry["key"] != ((entry["type"] << 16) | resource_id):
                        raise ValueError(f"Invalid resource key: ID {resource_id}")
                    if resource_id in profile_resources:
                        stage_profile(entry, profile_resources[resource_id])
                        payload = zlib.decompress(asset_path(root, entry["original"]).read_bytes())
                        if sha256(payload) != entry["source_sha256"]:
                            raise ValueError(f"Original image checksum mismatch: ID {resource_id}")
                    else:
                        payload = resource_payload(root, entry, resize_images, stage_texture)
                    if sha256(payload) != entry["source_sha256"]:
                        changed.append(resource_id)
                    INDEX_RECORD.pack_into(index, (resource_id - 1) * INDEX_RECORD.size,
                                           entry["key"], offset, len(payload))
                    data_file.write(payload)
                    offset += len(payload)
                elif resource_id in empty:
                    INDEX_RECORD.pack_into(index, (resource_id - 1) * INDEX_RECORD.size,
                                           empty[resource_id]["key"], offset, 0)
        with tempfile.NamedTemporaryFile(dir=destination, delete=False) as index_file:
            index_path = Path(index_file.name)
            temporary_paths.append(index_path)
            index_file.write(index)
        hd_ids = [texture["id"] for texture in texture_imports]
        report = dict(resources=len(entries), changed_resource_ids=sorted(set(changed + hd_ids)),
                      legacy_changed_resource_ids=changed, native_texture_resource_ids=hd_ids, data_bytes=offset,
                      data_sha256=sha256(data_path.read_bytes()), index_sha256=sha256(index),
                      original_data_matches=False, original_index_matches=False,
                      resized_images=resize_images)
        report["original_data_matches"] = report["data_sha256"] == manifest["archive"]["data_sha256"]
        report["original_index_matches"] = report["index_sha256"] == manifest["archive"]["index_sha256"]
        report['texture_storage'] = dict(files=sum('storage' in t for t in texture_imports),
            raw_bytes=sum(t.get('storage', {}).get('raw_bytes', 0) for t in texture_imports),
            stored_bytes=sum(t.get('storage', {}).get('stored_bytes', 0) for t in texture_imports))
        os.replace(data_path, destination / "DataLib.dat")
        os.replace(index_path, destination / "DataLibIndex.dat")
        texture_directory.mkdir(exist_ok=True)
        published = []
        for texture in texture_imports:
            if not texture_sink:
                os.replace(texture["temporary"], texture_directory / f'{texture["id"]:05d}.h1tx')
            published.append({key: value for key, value in texture.items() if key != "temporary"})
        for resource_id in set(previous_ids) - set(hd_ids):
            asset_path(destination, f"textures/{resource_id:05d}.h1tx").unlink(missing_ok=True)
        write_json(texture_manifest, dict(format="h1tx-set", version=1, textures=published))
        for support in manifest["support_files"]:
            target = destination / support["runtime_name"]
            # Retain a developer's settings and saves on repeated builds.
            if target.exists() and target.suffix == ".txt":
                continue
            shutil.copy2(asset_path(root, support["path"]), target)
        font_assets = root.parent / "fonts"
        if font_assets.is_dir():
            shutil.copytree(font_assets, destination / "fonts", dirs_exist_ok=True)
        if profile_path:
            report.update(pack_terrain_assets(Path(profile_path).resolve().parent, destination, profile))
        else:
            (destination / "terrain" / "grass-detail.h1td").unlink(missing_ok=True)
            (destination / "terrain" / "atlas-ground.h1at").unlink(missing_ok=True)
            (destination / "terrain" / "atlas-ground.json").unlink(missing_ok=True)
        write_json(destination / "asset-build.json", report)
        return report
    finally:
        for path in temporary_paths:
            path.unlink(missing_ok=True)


def verify(source_directory, data_directory):
    """Compare an unmodified rebuild against both original archive fingerprints."""
    manifest = load_manifest(Path(source_directory))
    data_directory = Path(data_directory)
    report = {name: sha256((data_directory / name).read_bytes()) for name in
              ("DataLib.dat", "DataLibIndex.dat")}
    if report["DataLib.dat"] != manifest["archive"]["data_sha256"]:
        raise ValueError("Rebuilt DataLib.dat differs from the original archive")
    if report["DataLibIndex.dat"] != manifest["archive"]["index_sha256"]:
        raise ValueError("Rebuilt DataLibIndex.dat differs from the original index")
    textures = data_directory / "textures/manifest.json"
    overrides = json.loads(textures.read_text(encoding="utf-8")).get("textures", []) if textures.exists() else []
    return dict(result="legacy-byte-identical-with-native-textures" if overrides else "byte-identical",
                sha256=report, native_texture_resource_ids=[item["id"] for item in overrides])
