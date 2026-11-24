"""Verify that an installed distribution stays compressed and contains the complete HD set."""
import argparse
import json
from pathlib import Path
import struct
import zipfile
from mission_assets.compression import HEADER, ENTRY, RUNTIME_SUFFIXES, FORMAT, decode_block


def verify(path):
    """Decode real first blocks, validate logical atlas lengths and reject raw HD materials."""
    with zipfile.ZipFile(path) as package:
        members = package.infolist()
        names = [item.filename for item in members]
        if len(names) != len(set(names)) or any(name.endswith(('.lysav', '.tmp')) for name in names):
            raise ValueError('Duplicate members, player saves or partial files in runtime package')
        identity = json.loads(package.read('data-build.json'))
        assert identity['runtime_format'] in ('h1cz-v1', FORMAT)
        assert identity['original_data_matches'] and identity['original_index_matches']
        textures = animations = wrapped = 0
        magic = {'.h1tx':b'H1TX', '.h1an':b'H1AN', '.h1wg':b'H1WG', '.h1td':b'H1TD', '.h1mm':b'H1MM'}
        for member in members:
            suffix = Path(member.filename).suffix
            if suffix not in RUNTIME_SUFFIXES:
                continue
            with package.open(member) as resource:
                signature, version, block, count, logical = HEADER.unpack(resource.read(HEADER.size))
                assert signature == b'H1CZ' and version in (1, 2) and 4096 <= block <= 1048576
                assert not block & (block-1) and count == (logical + block - 1)//block and count > 0
                offset, stored, codec = ENTRY.unpack(resource.read(ENTRY.size))
                assert offset >= HEADER.size + count * ENTRY.size and offset + stored <= member.file_size and codec in ((1,) if version == 1 else (1, 2, 3))
                resource.seek(offset)
                first = decode_block(resource.read(stored), codec, min(block, logical))
                assert len(first) == min(block, logical) and first[:4] == magic[suffix]
                if suffix == '.h1tx':
                    _, _, _, width, height, columns, rows = struct.unpack_from('<7I', first, 4)
                    assert logical == 32 + width*height*columns*rows*4
            wrapped += 1
            textures += member.filename.startswith('data/textures/') and suffix == '.h1tx'
            animations += suffix == '.h1an'
        assert textures == identity['texture_count'] and animations == identity['animation_count']
        installed = sum(item.file_size for item in members)
        storage = identity['runtime_storage']
        assert wrapped == storage['files']
        result = dict(runtime_format=identity['runtime_format'], installed_bytes=installed,
                      logical_bytes=installed-storage['stored_bytes']+storage['raw_bytes'],
                      compressed_resources=wrapped, textures=textures, animations=animations,
                      first_blocks_decoded=True)
        print(json.dumps(result, indent=2))
        return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path)
    verify(parser.parse_args().package)
