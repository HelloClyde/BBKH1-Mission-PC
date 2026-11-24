"""Image-aware distribution encoding. Metadata, alpha and UI remain exact; masters are read-only."""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import io
import os
from pathlib import Path
import re
import struct
import tempfile
import zlib
from PIL import Image, ImageChops, ImageDraw, ImageFilter
import zstandard

HEADER = struct.Struct('<4sIIIQII')
ENTRY = struct.Struct('<QQQ6I')
TILE = struct.Struct('<Q4I')
FORMAT = 'h1ip-v1'
Image.init()


def is_lossless_ui(resource):
    """The complete UI, glyph and inventory-icon ranges retain every BGRA byte."""
    return resource < 400 or resource >= 3900


def sparse_decode(payload, width, height):
    """Expand canonical H1AN spans without changing transparent pixel coverage."""
    pixels = bytearray(width * height * 4)
    offset = written = 0
    while offset < len(payload):
        command, = struct.unpack_from('<I', payload, offset)
        offset += 4
        count = command & 0x7fffffff
        if not count or written + count > width * height:
            raise ValueError('Invalid animation run')
        if not command & 0x80000000:
            size = count * 4
            if offset + size > len(payload):
                raise ValueError('Truncated animation literal')
            pixels[written*4:(written+count)*4] = payload[offset:offset+size]
            offset += size
        written += count
    if written != width*height:
        raise ValueError('Incomplete animation frame')
    return bytes(pixels)


def sparse_encode(pixels):
    """Match the game's original maximal zero/nonzero-alpha runs exactly."""
    alpha = pixels[3::4]
    pieces = []
    for match in re.finditer(rb'\x00+|[^\x00]+', alpha):
        first, last = match.span()
        visible = alpha[first] != 0
        pieces.append(struct.pack('<I', (last-first) | (0 if visible else 0x80000000)))
        if visible:
            pieces.append(pixels[first*4:last*4])
    return b''.join(pieces)


def edge_patch(pixels, width, height):
    """Preserve the bilinear sampling border and one pixel on each side of the alpha silhouette."""
    alpha = Image.frombytes('L', (width, height), pixels[3::4])
    boundary = ImageChops.subtract(alpha.filter(ImageFilter.MaxFilter(3)),
                                   alpha.filter(ImageFilter.MinFilter(3))).point(lambda n: 255 if n else 0)
    ImageDraw.Draw(boundary).rectangle((0, 0, width-1, height-1), outline=255, width=2)
    mask, patch = bytearray((width*height+7)//8), bytearray()
    for match in re.finditer(rb'[^\x00]+', boundary.tobytes()):
        for pixel in range(*match.span()):
            mask[pixel//8] |= 1 << (pixel%8)
            patch += pixels[pixel*4:pixel*4+3]
    return mask, patch


def encode_image(pixels, width, height, quality, lossless=False, protect_edges=False):
    """Encode true 2D images and verify exact alpha for every image before publication."""
    image = Image.frombytes('RGBA', (width, height), pixels, 'raw', 'BGRA')
    output = io.BytesIO()
    image.save(output, 'WEBP', lossless=lossless, quality=100 if lossless else quality,
               alpha_quality=100, method=4, exact=True)
    webp = output.getvalue()
    decoded = Image.open(io.BytesIO(webp)).convert('RGBA').tobytes('raw', 'BGRA')
    if decoded[3::4] != pixels[3::4] or (lossless and decoded != pixels):
        raise ValueError('Image codec changed lossless channels')
    mask = bytearray()
    patch = bytearray()
    if protect_edges and not lossless:
        mask, patch = edge_patch(pixels, width, height)
    raw = struct.pack('<4sIII', b'WPI1', len(webp), len(mask), len(patch)) + webp + mask + patch
    payload = zstandard.ZstdCompressor(level=9, write_checksum=True).compress(raw)
    return payload, zlib.crc32(pixels[3::4]), zlib.crc32(pixels) if lossless else 0


def _encode(source, destination, resource, quality, actor_quality, workers):
    """Write indexed image payloads while retaining the original logical file layout."""
    raw_bytes = source.stat().st_size
    entries = []
    shared_images = {}
    with source.open('rb') as raw, destination.open('w+b') as target, ThreadPoolExecutor(max_workers=workers) as pool:
        header = raw.read(44)
        signature = header[:4]
        if signature == b'H1TX':
            values = struct.unpack('<4s7I', header[:32])
            width, height, columns, rows = values[4:]
            count, prefix, kind = columns*rows, header[:32], 1
            if raw_bytes != 32+count*width*height*4:
                raise ValueError('Invalid atlas size')
        elif signature == b'H1AN':
            values = struct.unpack('<4s10I', header)
            width, height = values[4:6]
            edges, count = values[9:11]
            raw.seek(0)
            prefix, kind = raw.read(44+edges*8+count*8), 2
        elif signature == b'H1WG':
            values = struct.unpack('<11I', header)
            width, height = values[7:9]
            count, prefix, kind = 1, header, 3
            if raw_bytes != 44+width*height*4:
                raise ValueError('Invalid ground size')
        else:
            raise ValueError('Compact encoding only supports pixel-aware resource types')
        if values[1] != 1 or not width or not height or not count:
            raise ValueError('Unsupported image layout')
        target.write(bytes(HEADER.size+(count+1)*ENTRY.size))

        def store(logical, length, payload, codec, w=0, h=0, alpha=0, pixel=0):
            digest = hashlib.sha256(payload).digest() if codec in (2, 3) else None
            if digest is not None and digest in shared_images:
                offset = shared_images[digest]
            else:
                offset = target.tell()
                target.write(payload)
                if digest is not None:
                    shared_images[digest] = offset
            entries.append((logical, length, offset, len(payload), codec, w, h, alpha, pixel))

        store(0, len(prefix), zstandard.ZstdCompressor(level=9, write_checksum=True).compress(prefix), 1)
        if kind != 3:
            lossless = kind == 1 and is_lossless_ui(resource)
            selected_quality = actor_quality if kind == 2 or 3000 <= resource < 3900 else quality
            protect = kind == 1 and values[2] == values[3]*2

            def frames():
                for frame in range(count):
                    if kind == 1:
                        logical, length = 32+frame*width*height*4, width*height*4
                    else:
                        logical, length = struct.unpack_from('<II', prefix, 44+edges*8+frame*8)
                    raw.seek(logical)
                    data = raw.read(length)
                    if len(data) != length:
                        raise ValueError('Truncated source image')
                    pixels = data if kind == 1 else sparse_decode(data, width, height)
                    if kind == 2 and sparse_encode(pixels) != data:
                        raise ValueError('Animation source is not canonical')
                    yield logical, length, pixels

            # Bound pending raw images; large atlases never enter memory as one allocation.
            pending = []
            for logical, length, pixels in frames():
                pending.append((logical, length, pool.submit(encode_image, pixels, width, height,
                                                            selected_quality, lossless, protect)))
                if len(pending) >= workers:
                    logical, length, job = pending.pop(0)
                    payload, alpha, pixel = job.result()
                    store(logical, length, payload, 2 if kind == 1 else 3, width, height, alpha, pixel)
            for logical, length, job in pending:
                payload, alpha, pixel = job.result()
                store(logical, length, payload, 2 if kind == 1 else 3, width, height, alpha, pixel)
        else:
            tile_size, border = 512, 16
            columns, rows = (width+tile_size-1)//tile_size, (height+tile_size-1)//tile_size
            tile_entries, pending = [], []

            def finish_tile(item):
                w, h, job = item
                payload, alpha, _ = job.result()
                tile_entries.append((target.tell(), len(payload), alpha, w, h))
                target.write(payload)

            for y in range(0, height, tile_size):
                for x in range(0, width, tile_size):
                    left, top = max(0, x-border), max(0, y-border)
                    right, bottom = min(width, x+tile_size+border), min(height, y+tile_size+border)
                    w, h = right-left, bottom-top
                    pixels = bytearray()
                    for line in range(top, bottom):
                        raw.seek(44+(line*width+left)*4)
                        pixels += raw.read(w*4)
                    pending.append((w, h, pool.submit(encode_image, bytes(pixels), w, h, quality)))
                    if len(pending) >= workers:
                        finish_tile(pending.pop(0))
            for item in pending:
                finish_tile(item)
            table = b''.join(TILE.pack(*item) for item in tile_entries)
            directory = struct.pack('<5I', columns, rows, tile_size, border, zlib.crc32(table)) + table
            store(44, width*height*4, directory, 4, width, height)
        table = b''.join(ENTRY.pack(*entry) for entry in entries)
        target.seek(0)
        target.write(HEADER.pack(b'H1IP', 1, kind, count+1, raw_bytes, zlib.crc32(table), 0))
        target.write(table)
    return dict(format=FORMAT, raw_bytes=raw_bytes, stored_bytes=destination.stat().st_size,
                images=len(tile_entries) if kind == 3 else count,
                lossless=kind == 1 and is_lossless_ui(resource), alpha_exact=True,
                quality=actor_quality if kind == 2 or 3000 <= resource < 3900 else quality)


def compress_image_asset(source, destination, resource, quality=75, actor_quality=80, workers=4):
    """Atomically publish a separate product file. Never overwrite a source or linked master."""
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve() or (destination.exists() and os.path.samefile(source, destination)):
        raise ValueError('Source and product must be separate files')
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as stream:
        temporary = Path(stream.name)
    try:
        result = _encode(source, temporary, resource, quality, actor_quality, workers)
        temporary.replace(destination)
        return result
    finally:
        temporary.unlink(missing_ok=True)


def compress_generated_image(path, resource):
    """Replace only a newly generated atlas, retaining the editor's PNG masters."""
    path = Path(path)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as stream:
        staged = Path(stream.name)
    try:
        result = _encode(path, staged, resource, 75, 80, 4)
        staged.replace(path)
        return result
    finally:
        staged.unlink(missing_ok=True)
