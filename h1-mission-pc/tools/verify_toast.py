"""Inspect the captured map/name-entry screens without replaying gameplay.

Captures: h1_mission.exe 3200 toast-fixed.bmp tests/load.txt, then
h1_mission.exe 900 character-colors.bmp tests/new-game.txt, from the build dir.
The load scenario uses the existing test save, never a player's installed data.
"""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser()
p.add_argument('--build', type=Path, default=ROOT.parent/'build/h1-mission-pc')
a = p.parse_args()

def region(path, x, y, w, h):
    b = path.read_bytes()
    offset = struct.unpack_from('<I', b, 10)[0]
    width, height = struct.unpack_from('<ii', b, 18)
    assert b[:2] == b'BM' and struct.unpack_from('<H', b, 28)[0] == 24
    assert struct.unpack_from('<I', b, 30)[0] == 0
    stride = (width*3 + 3) & ~3
    colors = Counter()
    for row in range(y, y+h):
        source_y = height-1-row if height > 0 else row
        for col in range(x, x+w):
            pos = offset + source_y*stride + col*3
            blue, green, red = b[pos:pos+3]
            colors[(red, green, blue)] += 1
    return colors

# Original H1 GUI+900 sets COLORREF 0x15F9FC, i.e. RGB (252,249,21).
gold = (252, 249, 21)
toast = region(a.build/'toast-fixed.bmp', 222, 42, 36, 12)
character = region(a.build/'character-colors.bmp', 50, 70, 145, 26)
assert toast[gold] > 30 and toast[(0, 0, 0)] > 30, toast
assert character[gold] > 30, character
report = {
    'cause': 'GUI+8FC background and GUI+900 foreground were reversed',
    'foreground_rgb': list(gold),
    'toast_glyph_pixels': toast[gold],
    'toast_background_pixels': toast[(0, 0, 0)],
    'character_name_gold_pixels': character[gold],
    'bmp_bits_per_pixel': 24,
    'video_backend': 'windows (see toast-game.log)',
    'executable_sha256': hashlib.sha256((a.build/'h1_mission.exe').read_bytes()).hexdigest(),
    'evidence': ['toast-colors-test.log', 'toast-game.log', 'toast-character.log',
                 'toast-fixed.png', 'character-colors.png'],
}
(ROOT/'evidence/toast-check.json').write_text(json.dumps(report, indent=2)+'\n')
print(json.dumps(report, indent=2))
