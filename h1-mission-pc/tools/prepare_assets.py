"""Prepare the original local H1 data and font assets; no firmware is executed."""
import argparse
import hashlib
from pathlib import Path
import shutil

def prepare(game_data, font, kernel, output):
    output.mkdir(parents=True, exist_ok=True)
    for name in ['DataLib.dat','DataLibIndex.dat','LyxzConfigInf.txt']:
        source=game_data/name
        if source.resolve()!=(output/name).resolve():shutil.copy2(source,output/name)
    if font.resolve()!=(output/'HZK_LIB.BIN').resolve():shutil.copy2(font,output/'HZK_LIB.BIN')
    raw=kernel.read_bytes()
    if hashlib.sha256(raw).hexdigest()!='5446a98e8498488ff5e61dbbb882542f558e125d175bfe3b98b2f19c119e16d9':
        raise ValueError('Expected the H1 V1.41 kernel for the verified font offsets')
    base=0x80003fc0
    ascii_data=b''.join(raw[a-base:a-base+n] for a,n in [(0x803186d0,3072),(0x80316ee0,4096),(0x80313f40,12288)])
    (output/'ascii.bin').write_bytes(ascii_data)
    (output/'cjk16.bin').write_bytes(raw[0x804b5620-base:0x804b5620-base+23940*32])
    print(f'Prepared H1 resources in {output}')

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--game-data',type=Path,required=True)
    p.add_argument('--font',type=Path,required=True)
    p.add_argument('--kernel',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();prepare(a.game_data,a.font,a.kernel,a.out)
