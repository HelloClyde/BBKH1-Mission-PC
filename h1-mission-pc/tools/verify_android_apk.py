"""Check that the Android deliverable contains the actual native game and bootstrap data."""
import argparse
import struct
import zipfile


def verify(path):
    """Reject empty shells, wrong ABIs and missing game data before uploading an APK."""
    with zipfile.ZipFile(path) as apk:
        for name in ['lib/armeabi-v7a/libmain.so', 'lib/armeabi-v7a/libSDL2.so']:
            elf = apk.read(name)
            if elf[:6] != b'\x7fELF\x01\x01' or struct.unpack_from('<H', elf, 18)[0] != 40:
                raise ValueError(f'{name} is not a little-endian 32-bit ARM ELF')
            if len(elf) < 65536:
                raise ValueError(f'{name} is unexpectedly small')
        with apk.open('assets/base-data.zip') as payload, zipfile.ZipFile(payload) as data:
            for name in ['data/DataLib.dat', 'data/DataLibIndex.dat', 'data/LyxzConfigInf.txt',
                         'data/HZK_LIB.BIN', 'data/fonts/gbk-unicode.bin', 'mission-pc.ini']:
                if data.getinfo(name).file_size == 0:
                    raise ValueError(f'Empty bootstrap asset: {name}')
            if any(name.endswith('.lysav') for name in data.namelist()):
                raise ValueError('A distribution must never contain player saves')
    print('APK verified: ARMv7 native game, SDL2 and playable bootstrap data')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk')
    verify(parser.parse_args().apk)
