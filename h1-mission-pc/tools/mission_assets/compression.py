"""Lossless, seekable runtime blocks; PNG masters and game-data layouts stay unchanged."""
import hashlib
from pathlib import Path
import struct
import tempfile
import zstandard

HEADER = struct.Struct('<4sIIIQ')
ENTRY = struct.Struct('<QII')
RUNTIME_SUFFIXES = {'.h1tx', '.h1an', '.h1wg', '.h1td', '.h1mm'}


def compress_asset(source, destination, block_size=None, level=9):
    """Encode independently checksummed Zstd frames for bounded random-access reads."""
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve():
        raise ValueError('Use a separate temporary output, never overwrite an input asset')
    if block_size is None:
        block_size = 4096 if source.suffix == '.h1wg' else 65536 if source.suffix == '.h1an' else 262144
    if block_size < 4096 or block_size > 1048576 or block_size & (block_size - 1):
        raise ValueError('Invalid runtime block size')
    raw_bytes = source.stat().st_size
    count = (raw_bytes + block_size - 1) // block_size
    if count > 1048576:
        raise ValueError('Resource exceeds the runtime block-directory limit; use larger blocks')
    compressor = zstandard.ZstdCompressor(level=level, write_checksum=True)
    digest, directory = hashlib.sha256(), []
    with source.open('rb') as incoming, destination.open('wb') as output:
        if incoming.read(4) == b'H1CZ':
            raise ValueError('Runtime resource is already compressed')
        incoming.seek(0)
        output.write(HEADER.pack(b'H1CZ', 1, block_size, count, raw_bytes))
        output.write(bytes(count * ENTRY.size))
        for index in range(count):
            raw = incoming.read(min(block_size, raw_bytes - index * block_size))
            if len(raw) != min(block_size, raw_bytes - index * block_size):
                raise ValueError('Input resource changed while being compressed')
            digest.update(raw)
            compressed = compressor.compress(raw)
            directory.append((output.tell(), len(compressed), 1))
            output.write(compressed)
        if incoming.read(1):
            raise ValueError('Input resource grew while being compressed')
        output.seek(HEADER.size)
        for entry in directory:
            output.write(ENTRY.pack(*entry))
    return dict(format='h1cz-v1', codec='zstd', block_bytes=block_size,
                raw_bytes=raw_bytes, stored_bytes=destination.stat().st_size,
                raw_sha256=digest.hexdigest())


def compress_generated_asset(path):
    """Atomically replace only a freshly generated runtime file after its encoder has closed it."""
    path = Path(path)
    with tempfile.NamedTemporaryFile(dir=path.parent, suffix='.compressed.tmp', delete=False) as temporary:
        staged = Path(temporary.name)
    try:
        report = compress_asset(path, staged)
        staged.chmod(0o644)
        staged.replace(path)
        return report
    finally:
        staged.unlink(missing_ok=True)
