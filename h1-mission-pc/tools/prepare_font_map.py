"""Generate the complete two-byte GBK to Unicode map used by the portable C renderer."""
import argparse
from pathlib import Path
import struct


def font_map():
    """Enumerate legal lead/trail positions; undefined GBK pairs retain a zero entry."""
    values = []
    for lead in range(0x81, 0xff):
        for trail in [*range(0x40, 0x7f), *range(0x80, 0xff)]:
            try:
                values.append(ord(bytes((lead, trail)).decode('gbk')))
            except UnicodeDecodeError:
                values.append(0)
    return b'H1GM' + struct.pack('<I', 1) + struct.pack('<' + 'H' * len(values), *values)


def main():
    """Rebuild this small data table with Python's standard GBK codec, without a GPU."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, default=Path(__file__).resolve().parents[2] / 'assets/fonts/gbk-unicode.bin')
    args = parser.parse_args()
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(font_map())
    print(args.out)


if __name__ == '__main__':
    main()
