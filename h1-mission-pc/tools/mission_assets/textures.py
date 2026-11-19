"""Stream tiled native-resolution RGBA textures while retaining original logical dimensions."""
import struct

TEXTURE_HEADER = struct.Struct("<4s7I")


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
