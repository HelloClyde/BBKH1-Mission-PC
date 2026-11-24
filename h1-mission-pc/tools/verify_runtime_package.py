"""Verify that an installed distribution stays compressed and contains the complete HD set."""
import argparse
import json
from pathlib import Path
import struct
import zipfile
import zlib
import zstandard
from mission_assets.compression import HEADER, ENTRY, RUNTIME_SUFFIXES, FORMAT, decode_block
from mission_assets.image_pack import HEADER as IMAGE_HEADER, ENTRY as IMAGE_ENTRY, FORMAT as IMAGE_FORMAT


def first_logical_bytes(resource, physical):
    """Validate the complete index and decode its exact metadata before accepting a package member."""
    signature = resource.read(4)
    resource.seek(0)
    if signature == b'H1IP':
        signature, version, kind, count, logical, checksum, reserved = IMAGE_HEADER.unpack(resource.read(IMAGE_HEADER.size))
        assert version == 1 and kind in (1, 2, 3) and 2 <= count <= 65537 and not reserved
        table = resource.read(count*IMAGE_ENTRY.size)
        assert len(table) == count*IMAGE_ENTRY.size and zlib.crc32(table) == checksum
        end = 0
        for i in range(count):
            position, length, offset, stored, codec, width, height, alpha, pixel = IMAGE_ENTRY.unpack_from(table, i*IMAGE_ENTRY.size)
            assert position == end and length and offset >= IMAGE_HEADER.size+len(table) and stored and offset+stored <= physical
            assert codec == (1 if i == 0 else 2 if kind == 1 else 3 if kind == 2 else 4)
            end += length
        assert end == logical
        position, length, offset, stored, *_ = IMAGE_ENTRY.unpack_from(table)
        assert length <= 1048576
        resource.seek(offset)
        first = zstandard.ZstdDecompressor().decompress(resource.read(stored), max_output_size=1048576)
        assert len(first) == length
        return first, logical
    signature, version, block, count, logical = HEADER.unpack(resource.read(HEADER.size))
    assert signature == b'H1CZ' and version in (1, 2) and 4096 <= block <= 16*1048576
    assert not block & (block-1) and count == (logical + block - 1)//block and count > 0
    offset, stored, codec = ENTRY.unpack(resource.read(ENTRY.size))
    assert offset >= HEADER.size + count * ENTRY.size and offset + stored <= physical and codec in ((1,) if version == 1 else (1, 2, 3))
    resource.seek(offset)
    first = decode_block(resource.read(stored), codec, min(block, logical))
    assert len(first) == min(block, logical)
    return first, logical


def verify(path, max_bytes=None):
    """Decode real first blocks, validate logical atlas lengths and reject raw HD materials."""
    with zipfile.ZipFile(path) as package:
        members = package.infolist()
        names = [item.filename for item in members]
        if len(names) != len(set(names)) or any(name.endswith(('.lysav', '.tmp')) for name in names):
            raise ValueError('Duplicate members, player saves or partial files in runtime package')
        identity = json.loads(package.read('data-build.json'))
        assert identity['runtime_format'] in ('h1cz-v1', FORMAT, IMAGE_FORMAT)
        assert identity['original_data_matches'] and identity['original_index_matches']
        textures = animations = wrapped = 0
        magic = {'.h1tx':b'H1TX', '.h1an':b'H1AN', '.h1wg':b'H1WG', '.h1td':b'H1TD', '.h1mm':b'H1MM'}
        for member in members:
            suffix = Path(member.filename).suffix
            if suffix not in RUNTIME_SUFFIXES:
                continue
            with package.open(member) as resource:
                first, logical = first_logical_bytes(resource, member.file_size)
                assert first[:4] == magic[suffix]
                if suffix == '.h1tx':
                    _, _, _, width, height, columns, rows = struct.unpack_from('<7I', first, 4)
                    assert logical == 32 + width*height*columns*rows*4
            wrapped += 1
            textures += member.filename.startswith('data/textures/') and suffix == '.h1tx'
            animations += suffix == '.h1an'
        assert textures == identity['texture_count'] and animations == identity['animation_count']
        installed = sum(item.file_size for item in members)
        if max_bytes is not None:
            assert installed <= max_bytes and Path(path).stat().st_size <= max_bytes, 'Product exceeds its installed/download budget'
        storage = identity['runtime_storage']
        base = storage.get('base_data')
        if base:
            with package.open('data/DataLib.dat') as resource:
                _, base_logical = first_logical_bytes(resource, package.getinfo('data/DataLib.dat').file_size)
                assert base_logical == base['raw_bytes']
        assert wrapped == storage['files']
        result = dict(runtime_format=identity['runtime_format'], installed_bytes=installed,
                      logical_bytes=installed-storage['stored_bytes']+storage['raw_bytes']+
                          (base['raw_bytes']-base['stored_bytes'] if base else 0),
                      compressed_resources=wrapped, textures=textures, animations=animations,
                      first_blocks_decoded=True)
        print(json.dumps(result, indent=2))
        return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path)
    parser.add_argument('--max-bytes', type=int)
    args = parser.parse_args()
    verify(args.package, args.max_bytes)
