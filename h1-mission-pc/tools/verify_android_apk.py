"""Check that the Android deliverable contains the actual native game and bootstrap data."""
import argparse
import struct
import zipfile
import io


def verify(path):
    """Reject empty shells, wrong ABIs and missing game data before uploading an APK."""
    with zipfile.ZipFile(path) as apk:
        for abi, machine in [('arm64-v8a', 183), ('x86_64', 62)]:
            for library in ['main', 'SDL2']:
                name = f'lib/{abi}/lib{library}.so'
                elf = apk.read(name)
                if elf[:6] != b'\x7fELF\x02\x01' or struct.unpack_from('<H', elf, 18)[0] != machine:
                    raise ValueError(f'{name} is not the expected little-endian 64-bit ELF')
                if len(elf) < 65536:
                    raise ValueError(f'{name} is unexpectedly small')
                program_offset = struct.unpack_from('<Q', elf, 32)[0]
                entry_size, entry_count = struct.unpack_from('<HH', elf, 54)
                for index in range(entry_count):
                    offset = program_offset + index * entry_size
                    if struct.unpack_from('<I', elf, offset)[0] == 1:
                        alignment = struct.unpack_from('<Q', elf, offset + 48)[0]
                        if alignment < 16384:
                            raise ValueError(f'{name} lacks 16 KB load segment alignment')
        if any(name.endswith('.wasm') for name in apk.namelist()):
            raise ValueError('Build-time bytecode must not ship in the native APK')
        with zipfile.ZipFile(io.BytesIO(apk.read('assets/base-data.zip'))) as data:
            for name in ['data/DataLib.dat', 'data/DataLibIndex.dat', 'data/LyxzConfigInf.txt',
                         'data/HZK_LIB.BIN', 'data/fonts/gbk-unicode.bin', 'mission-pc.ini']:
                if data.getinfo(name).file_size == 0:
                    raise ValueError(f'Empty bootstrap asset: {name}')
            if any(name.endswith('.lysav') for name in data.namelist()):
                raise ValueError('A distribution must never contain player saves')
    print('APK verified: ARM64 + x86_64 native game, SDL2 and playable bootstrap data')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk')
    verify(parser.parse_args().apk)
