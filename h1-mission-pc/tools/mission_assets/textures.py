"""Stream tiled native-resolution RGBA textures while retaining original logical dimensions."""
import struct
import json
from pathlib import Path
import hashlib
from PIL import Image

TEXTURE_HEADER = struct.Struct("<4s7I")


def load_profile(path, assets, manifest):
    """Load an explicitly selected completed profile and verify its original source inputs."""
    root = Path(path).resolve().parent
    profile = json.loads(Path(path).read_text(encoding="utf-8"))
    if (profile.get("format") != "h1-mission-texture-profile" or profile.get("version") != 1
            or not profile.get("complete")):
        raise ValueError("Texture profile is unsupported or still incomplete")
    fingerprint = hashlib.sha256((assets / "manifest.json").read_bytes())
    for entry in manifest["entries"]:
        if entry["type"] == 1:
            fingerprint.update(hashlib.sha256((assets / entry["editable"]).read_bytes()).digest())
    if fingerprint.hexdigest() != profile.get("source_sha256"):
        raise ValueError("Texture profile was generated from different source assets")
    resources = {item["id"]: item for item in profile["resources"]}
    allowed = {entry["id"] for entry in manifest["entries"] if entry["type"] == 1}
    if len(resources) != len(profile["resources"]) or not resources.keys() <= allowed:
        raise ValueError("Texture profile contains duplicate or unknown image IDs")
    return root, resources, profile


def write_profile_texture(output, resource, metadata, profile_root):
    """Stream separate PNG frames instead of materializing a huge 2K animation atlas."""
    columns = metadata["width"] // metadata["tile_width"]
    rows = metadata["height"] // metadata["tile_height"]
    width, height = resource["width"], resource["height"]
    if (resource["columns"], resource["rows"], len(resource["tiles"])) != (columns, rows, columns * rows):
        raise ValueError("Profile tile grid differs from original logical geometry")
    if (not isinstance(width, int) or not isinstance(height, int) or not 1 <= width <= 16384
            or not 1 <= height <= 16384 or width * height * columns * rows > 512_000_000):
        raise ValueError("Profile texture dimensions exceed supported limits")
    output.write(TEXTURE_HEADER.pack(b"H1TX", 1, metadata["tile_width"], metadata["tile_height"],
                                    width, height, columns, rows))
    for tile in resource["tiles"]:
        if isinstance(tile, dict) and "solid" in tile:
            rgba = tile["solid"]
            if len(rgba) != 4 or any(not isinstance(value, int) or not 0 <= value <= 255 for value in rgba):
                raise ValueError("Invalid solid RGBA profile tile")
            pixel = bytes((rgba[2], rgba[1], rgba[0], rgba[3]))
            remaining = width * height
            chunk = pixel * min(remaining, 262144)
            while remaining:
                count = min(remaining, len(chunk) // 4)
                output.write(chunk[:count * 4]); remaining -= count
        elif isinstance(tile, str):
            path = (profile_root / tile).resolve()
            if not path.is_relative_to(profile_root.resolve()):
                raise ValueError("Profile frame path escapes its own directory")
            with Image.open(path) as image:
                if image.size != (width, height):
                    raise ValueError(f"Profile frame has wrong size: {path}")
                output.write(image.convert("RGBA").tobytes("raw", "BGRA"))
        else:
            raise ValueError("Invalid profile tile entry")
    return dict(logical_tile_width=metadata["tile_width"], logical_tile_height=metadata["tile_height"],
                physical_tile_width=width, physical_tile_height=height, columns=columns, rows=rows)


def edit_profile_frame(profile_path, resource_id, frame_index):
    """Give one resource/frame its own editable copy without modifying shared inference results."""
    profile_path = Path(profile_path).resolve()
    root = profile_path.parent
    profile = json.loads(profile_path.read_text(encoding="utf-8"))
    if not profile.get("complete") or profile.get("format") != "h1-mission-texture-profile":
        raise ValueError("Only a completed texture profile can be edited")
    resource = next((item for item in profile["resources"] if item["id"] == resource_id), None)
    if resource is None or not 0 <= frame_index < len(resource["tiles"]):
        raise ValueError("Unknown profile resource/frame")
    relative = f"overrides/{resource_id:05d}/{frame_index:05d}.png"
    destination = root / relative
    if not destination.exists():
        tile = resource["tiles"][frame_index]
        if isinstance(tile, dict):
            image = Image.new("RGBA", (resource["width"], resource["height"]), tuple(tile["solid"]))
        else:
            source = (root / tile).resolve()
            if not source.is_relative_to(root):
                raise ValueError("Profile frame path escapes its own directory")
            with Image.open(source) as existing:
                image = existing.convert("RGBA")
        destination.parent.mkdir(parents=True, exist_ok=True)
        image.save(destination)
    resource["tiles"][frame_index] = relative
    temporary = profile_path.with_suffix(".tmp")
    temporary.write_text(json.dumps(profile, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    temporary.replace(profile_path)
    return destination


def write_texture(output, image, metadata):
    """Write BGRA tiles individually so the runtime can load a bounded working set."""
    columns = metadata["width"] // metadata["tile_width"]
    rows = metadata["height"] // metadata["tile_height"]
    if image.width % columns or image.height % rows:
        raise ValueError("Replacement PNG dimensions must preserve the original integral tile grid")
    width, height = image.width // columns, image.height // rows
    if not width or not height or width > 16384 or height > 16384:
        raise ValueError("Replacement texture tile exceeds supported dimensions")
    if image.width * image.height > 256_000_000:
        raise ValueError("Replacement texture exceeds 256 million pixels")
    output.write(TEXTURE_HEADER.pack(b"H1TX", 1, metadata["tile_width"], metadata["tile_height"],
                                     width, height, columns, rows))
    for row in range(rows):
        for column in range(columns):
            tile = image.crop((column * width, row * height,
                               (column + 1) * width, (row + 1) * height))
            output.write(tile.convert("RGBA").tobytes("raw", "BGRA"))
    return dict(logical_tile_width=metadata["tile_width"], logical_tile_height=metadata["tile_height"],
                physical_tile_width=width, physical_tile_height=height, columns=columns, rows=rows)
