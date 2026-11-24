"""Lossless, seekable runtime blocks; PNG masters and game-data layouts stay unchanged."""
import hashlib
import io
from pathlib import Path
import struct
import tempfile
import os
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageChops
import zstandard

HEADER = struct.Struct('<4sIIIQ')
ENTRY = struct.Struct('<QII')
RUNTIME_SUFFIXES = {'.h1tx', '.h1an', '.h1wg', '.h1td', '.h1mm'}
FORMAT = 'h1cz-v2'
_WORKERS = min(8, max(1, (os.cpu_count() or 2) // 2))
# Load image plugins on the caller before workers enter Pillow's lazy registry initialization.
Image.init()
_POOL = ThreadPoolExecutor(max_workers=_WORKERS)


def filter_pixels(raw):
    """Reversibly decorrelate B/R from G, predict previous pixels and separate byte planes."""
    count = len(raw) // 4
    if not count:
        return raw
    image = Image.frombytes('RGBA', (count, 1), raw[:count*4])
    blue, green, red, alpha = image.split()
    color = Image.merge('RGBA', (ImageChops.subtract_modulo(blue, green), green,
                                 ImageChops.subtract_modulo(red, green), alpha))
    previous = ImageChops.offset(color, 1, 0)
    previous.putpixel((0, 0), (0, 0, 0, 0))
    delta = ImageChops.subtract_modulo(color, previous)
    return b''.join(channel.tobytes() for channel in delta.split()) + raw[count*4:]


def unfilter_pixels(filtered):
    """Reference inverse used by package verification; the native reader has a bounded C inverse."""
    count = len(filtered) // 4
    result = bytearray(len(filtered))
    blue = green = red = alpha = 0
    for index in range(count):
        blue = (blue + filtered[index]) & 255
        green = (green + filtered[count+index]) & 255
        red = (red + filtered[count*2+index]) & 255
        alpha = (alpha + filtered[count*3+index]) & 255
        result[index*4:index*4+4] = bytes(((blue+green)&255, green, (red+green)&255, alpha))
    result[count*4:] = filtered[count*4:]
    return bytes(result)


def encode_block(raw, width, webp, level):
    """Select exact bytes, reversible prediction or exact lossless WebP, all checksummed by Zstd."""
    compressor = zstandard.ZstdCompressor(level=level, write_checksum=True)
    best, codec = compressor.compress(raw), 1
    predicted = compressor.compress(filter_pixels(raw))
    if len(predicted) < len(best)*0.98:
        best, codec = predicted, 2
    if webp and len(best) > 128:
        columns = max(1, min(width, 16383), (len(raw)+4*16383-1)//(4*16383))
        rows = (len(raw)+columns*4-1)//(columns*4)
        padded = raw + bytes(columns*rows*4-len(raw))
        image = Image.frombytes('RGBA', (columns, rows), padded, 'raw', 'BGRA')
        output = io.BytesIO()
        image.save(output, 'WEBP', lossless=True, exact=True, method=4)
        encoded = compressor.compress(output.getvalue())
        if len(encoded) < len(best)*0.94:
            best, codec = encoded, 3
    return best, codec


def decode_block(payload, codec, expected):
    """Decode a block for offline integrity checks, preserving every byte including transparent RGB."""
    decoded = zstandard.ZstdDecompressor().decompress(payload, max_output_size=expected+65536)
    if codec == 2:
        decoded = unfilter_pixels(decoded)
    elif codec == 3:
        if decoded[:4] != b'RIFF' or decoded[8:16] != b'WEBPVP8L':
            raise ValueError('Runtime image blocks must use canonical lossless WebP')
        with Image.open(io.BytesIO(decoded)) as image:
            if image.width*image.height*4 > expected+65536:
                raise ValueError('Oversized lossless image block')
            decoded = image.convert('RGBA').tobytes('raw', 'BGRA')[:expected]
    elif codec != 1:
        raise ValueError('Unknown runtime block codec')
    if len(decoded) != expected:
        raise ValueError('Decoded block length mismatch')
    return decoded


def _compress_asset_blocks(source, destination, block_size=None, level=19):
    """Encode independently checksummed Zstd frames for bounded random-access reads."""
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve() or destination.exists() and os.path.samefile(source, destination):
        raise ValueError('Use a separate temporary output, never overwrite an input asset')
    with source.open('rb') as incoming:
        signature = incoming.read(32)
    if block_size is None:
        block_size = 4096 if signature[:4] == b'H1WG' else 65536 if signature[:4] == b'H1AN' else 262144
    if block_size < 4096 or block_size > 16*1048576 or block_size & (block_size - 1):
        raise ValueError('Invalid runtime block size')
    raw_bytes = source.stat().st_size
    count = (raw_bytes + block_size - 1) // block_size
    if count > 1048576:
        raise ValueError('Resource exceeds the runtime block-directory limit; use larger blocks')
    width = struct.unpack_from('<I', signature, 16)[0] if signature[:4] == b'H1TX' else 256
    webp = signature[:4] in (b'H1TX', b'H1TD', b'H1MM')
    digest, directory, seen = hashlib.sha256(), [], {}
    duplicate_blocks = 0
    with source.open('rb') as incoming, destination.open('wb') as output:
        if incoming.read(4) in (b'H1CZ', b'H1IP'):
            raise ValueError('Runtime resource is already compressed')
        incoming.seek(0)
        output.write(HEADER.pack(b'H1CZ', 2, block_size, count, raw_bytes))
        output.write(bytes(count * ENTRY.size))
        for first in range(0, count, _WORKERS*2):
            pending = []
            for index in range(first, min(count, first+_WORKERS*2)):
                raw = incoming.read(min(block_size, raw_bytes-index*block_size))
                if len(raw) != min(block_size, raw_bytes-index*block_size):
                    raise ValueError('Input resource changed while being compressed')
                digest.update(raw)
                identity = hashlib.sha256(raw).digest()
                if identity in seen:
                    pending.append((seen[identity], None)); duplicate_blocks += 1
                else:
                    seen[identity] = index
                    pending.append((None, _POOL.submit(encode_block, raw, width, webp, level)))
            for alias, future in pending:
                if future is None:
                    directory.append(directory[alias])
                else:
                    encoded, codec = future.result()
                    directory.append((output.tell(), len(encoded), codec)); output.write(encoded)
        if incoming.read(1):
            raise ValueError('Input resource grew while being compressed')
        output.seek(HEADER.size)
        for entry in directory:
            output.write(ENTRY.pack(*entry))
    return dict(format=FORMAT, codec='lossless-image-zstd', block_bytes=block_size,
                raw_bytes=raw_bytes, stored_bytes=destination.stat().st_size,
                raw_sha256=digest.hexdigest(), duplicate_blocks=duplicate_blocks,
                codecs={str(codec):sum(entry[2]==codec for entry in directory) for codec in (1,2,3)})


def compress_asset(source, destination, block_size=None, level=19):
    """Publish only a complete container; a failed build preserves any previous output."""
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve() or destination.exists() and os.path.samefile(source, destination):
        raise ValueError('Never replace the source resource')
    with tempfile.NamedTemporaryFile(dir=destination.parent, suffix='.imagepack.tmp', delete=False) as temporary:
        staged = Path(temporary.name)
    try:
        report = _compress_asset_blocks(source, staged, block_size, level)
        staged.chmod(0o644)
        staged.replace(destination)
        return report
    finally:
        staged.unlink(missing_ok=True)


def compress_generated_asset(path, block_size=None):
    """Atomically replace only a freshly generated runtime file after its encoder has closed it."""
    path = Path(path)
    with tempfile.NamedTemporaryFile(dir=path.parent, suffix='.compressed.tmp', delete=False) as temporary:
        staged = Path(temporary.name)
    try:
        report = compress_asset(path, staged, block_size=block_size)
        staged.chmod(0o644)
        staged.replace(path)
        return report
    finally:
        staged.unlink(missing_ok=True)


def decompress_asset(source, destination):
    """Stream an old generated container to a temporary input when upgrading an existing game."""
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve() or destination.exists() and os.path.samefile(source, destination):
        raise ValueError('Use a separate decompression output')
    physical = source.stat().st_size
    with source.open('rb') as incoming, destination.open('wb') as output:
        magic, version, block, count, logical = HEADER.unpack(incoming.read(HEADER.size))
        if magic != b'H1CZ' or version not in (1, 2) or not 4096 <= block <= 16*1048576 or block & (block-1) or count > 1048576 or count != (logical+block-1)//block:
            raise ValueError('Invalid compressed resource')
        for index in range(count):
            incoming.seek(HEADER.size+index*ENTRY.size)
            offset, stored, codec = ENTRY.unpack(incoming.read(ENTRY.size))
            if offset < HEADER.size+count*ENTRY.size or stored > block+65536 or offset+stored > physical or (version == 1 and codec != 1):
                raise ValueError('Invalid runtime block directory')
            incoming.seek(offset)
            output.write(decode_block(incoming.read(stored), codec, min(block, logical-index*block)))
