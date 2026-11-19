"""H1 tiled BGR/BGRA RLE images, exported as editable RGBA PNG atlases."""
import hashlib
import struct

from PIL import Image, ImageChops

HEADER = struct.Struct("<HHBBHHH")


def image_metadata(payload):
    """Read the logical tile grid; offsets and dimensions stay in original pixels."""
    if len(payload) < HEADER.size:
        raise ValueError("Truncated H1 image header")
    tile_width, tile_height, depth, flags, tile_count, width, height = HEADER.unpack_from(payload)
    if depth not in (24, 32) or flags != 6:
        raise ValueError(f"Unsupported H1 image depth/flags: {depth}/{flags}")
    if not all((tile_width, tile_height, width, height)):
        raise ValueError("Zero image dimensions")
    if width % tile_width or height % tile_height:
        raise ValueError("Image dimensions are not an integral tile grid")
    if tile_count != width // tile_width * (height // tile_height):
        raise ValueError("Tile count differs from image grid")
    if width * height > 64_000_000:
        raise ValueError("Image exceeds the tool's 64 million pixel limit")
    return dict(tile_width=tile_width, tile_height=tile_height, bits_per_pixel=depth,
                flags=flags, tile_count=tile_count, width=width, height=height)


def _decode_tile(payload, offset, pixel_count, channels):
    """Decode literal/repeated runs; crop original trailing guard pixels like the renderer."""
    decoded = bytearray()
    while len(decoded) < pixel_count * channels:
        if offset + 2 > len(payload):
            raise ValueError("Truncated image RLE run")
        run = struct.unpack_from("<H", payload, offset)[0]
        offset += 2
        count = run & 0x7fff
        if not count:
            raise ValueError("Zero image RLE run")
        count = min(count, pixel_count - len(decoded) // channels)
        byte_count = count * channels if run & 0x8000 else channels
        if offset + byte_count > len(payload):
            raise ValueError("Truncated image RLE pixels")
        pixels = payload[offset:offset + byte_count]
        decoded.extend(pixels if run & 0x8000 else pixels * count)
        offset += byte_count
    return bytes(decoded)


def decode_image(payload):
    """Return an RGBA atlas; keep magenta RGB under transparent 24-bit pixels."""
    metadata = image_metadata(payload)
    width, height = metadata["width"], metadata["height"]
    tile_width, tile_height = metadata["tile_width"], metadata["tile_height"]
    channels = metadata["bits_per_pixel"] // 8
    table_end = HEADER.size + 4 * metadata["tile_count"]
    if table_end > len(payload):
        raise ValueError("Truncated image tile table")
    atlas = Image.new("RGBA", (width, height))
    for tile_index in range(metadata["tile_count"]):
        offset = struct.unpack_from("<I", payload, HEADER.size + tile_index * 4)[0]
        if offset < table_end or offset >= len(payload):
            raise ValueError(f"Invalid image tile offset: {offset}")
        raw = _decode_tile(payload, offset, tile_width * tile_height, channels)
        mode = "RGB" if channels == 3 else "RGBA"
        tile = Image.frombytes(mode, (tile_width, tile_height), raw, "raw",
                               "BGR" if channels == 3 else "BGRA").convert("RGBA")
        # H1 uses the magenta color key for both depths, in addition to 32-bit alpha.
        difference = ImageChops.difference(tile.convert("RGB"),
                                           Image.new("RGB", tile.size, (255, 0, 255)))
        red, green, blue = difference.split()
        mask = ImageChops.lighter(ImageChops.lighter(red, green), blue)
        mask = mask.point(lambda value: 255 if value else 0)
        tile.putalpha(mask if channels == 3 else ImageChops.multiply(tile.getchannel("A"), mask))
        column = tile_index % (width // tile_width)
        row = tile_index // (width // tile_width)
        atlas.paste(tile, (column * tile_width, row * tile_height))
    return atlas, metadata


def pixel_digest(image):
    """Compare pixels rather than PNG encoder metadata or compression choices."""
    return hashlib.sha256(image.convert("RGBA").tobytes()).hexdigest()


def _encode_rle(pixels, channels):
    """Encode repeated spans and literal spans with a maximum of 32767 pixels."""
    count = len(pixels) // channels
    output = bytearray()

    def pixel(index):
        return pixels[index * channels:(index + 1) * channels]

    position = 0
    while position < count:
        repeated = 1
        while (position + repeated < count and repeated < 0x7fff and
               pixel(position + repeated) == pixel(position)):
            repeated += 1
        if repeated >= 2:
            output.extend(struct.pack("<H", repeated))
            output.extend(pixel(position))
            position += repeated
            continue
        start = position
        position += 1
        while position < count and position - start < 0x7fff:
            if position + 1 < count and pixel(position) == pixel(position + 1):
                break
            position += 1
        output.extend(struct.pack("<H", 0x8000 | (position - start)))
        output.extend(pixels[start * channels:position * channels])
    return output


def encode_image(image, metadata):
    """Rebuild H1 tile offsets/RLE from PNG; reject silent resizing or alpha loss."""
    image = image.convert("RGBA")
    expected_size = (metadata["width"], metadata["height"])
    if image.size != expected_size:
        raise ValueError(f"PNG size {image.size} differs from logical atlas {expected_size}; "
                         "keep the HD master separately or explicitly use --resize-images")
    depth = metadata["bits_per_pixel"]
    if depth == 24:
        alpha = image.getchannel("A")
        if alpha.point(lambda value: 255 if value not in (0, 255) else 0).getbbox():
            raise ValueError("24-bit H1 images support color-key/binary transparency only")
        image = image.copy()
        transparent = alpha.point(lambda value: 255 if value == 0 else 0)
        image.paste((255, 0, 255, 0), mask=transparent)
    output = bytearray(HEADER.pack(metadata["tile_width"], metadata["tile_height"], depth,
                                  metadata["flags"], metadata["tile_count"], *expected_size))
    output.extend(bytes(4 * metadata["tile_count"]))
    tile_width, tile_height = metadata["tile_width"], metadata["tile_height"]
    for tile_index in range(metadata["tile_count"]):
        struct.pack_into("<I", output, HEADER.size + tile_index * 4, len(output))
        left = tile_index % (expected_size[0] // tile_width) * tile_width
        top = tile_index // (expected_size[0] // tile_width) * tile_height
        tile = image.crop((left, top, left + tile_width, top + tile_height))
        raw = (tile.convert("RGB").tobytes("raw", "BGR") if depth == 24
               else tile.tobytes("raw", "BGRA"))
        output.extend(_encode_rle(raw, depth // 8))
        output.extend(bytes((-len(output)) % 4))
    return bytes(output)
