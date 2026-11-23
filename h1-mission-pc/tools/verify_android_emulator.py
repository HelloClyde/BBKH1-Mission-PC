"""Exercise an installed Android APK through the real SDL Activity and key events."""
import argparse
import io
import json
import re
from pathlib import Path
import subprocess
import time
import xml.etree.ElementTree as ET
from PIL import Image

PACKAGE = 'org.bbkh1.mission'


def adb(*arguments, binary=False):
    """Keep command failures visible, including device-side activity errors."""
    result = subprocess.run(['adb', *arguments], capture_output=True, check=True, timeout=180)
    return result.stdout if binary else result.stdout.decode('utf-8', errors='replace')


def verify(apk, output):
    """Check bootstrap, native rendering, real input and returning from background."""
    output.mkdir(parents=True, exist_ok=True)
    adb('install', '-r', str(apk))
    # Match Android CTS's legal fullscreen precondition on a fresh emulator.
    adb('shell', 'settings', 'put', 'secure', 'immersive_mode_confirmations', 'confirmed')
    adb('logcat', '-c')
    adb('shell', 'am', 'start', '-W', '-n', PACKAGE + '/.BootstrapActivity')
    deadline = time.monotonic() + 120
    while time.monotonic() < deadline:
        if 'org.bbkh1.mission/.MissionActivity' in adb('shell', 'dumpsys', 'activity', 'activities'):
            break
        time.sleep(2)
    else:
        raise AssertionError('Bootstrap did not launch the native SDL Activity')
    time.sleep(4)
    # Some SystemUI versions cache the setting before the shell changes it.
    # Acknowledge only the known fullscreen tutorial, using its actual UI bounds.
    adb('shell', 'uiautomator', 'dump', '/sdcard/mission-window.xml')
    hierarchy = adb('exec-out', 'cat', '/sdcard/mission-window.xml')
    (output / 'initial-window.xml').write_text(hierarchy, encoding='utf-8')
    for node in ET.fromstring(hierarchy).iter('node'):
        if node.get('package') == 'com.android.systemui' and node.get('text') == 'Got it':
            left, top, right, bottom = map(int, re.findall(r'\d+', node.get('bounds', '')))
            adb('shell', 'input', 'tap', str((left + right) // 2), str((top + bottom) // 2))
            time.sleep(1)
    character_pixels = {}
    for name in ['title', 'character', 'resumed']:
        if name == 'character':
            adb('shell', 'input', 'keyevent', '66')
            time.sleep(2)
        if name == 'resumed':
            adb('shell', 'input', 'keyevent', '3')
            time.sleep(1)
            adb('shell', 'am', 'start', '-W', '-n', PACKAGE + '/.BootstrapActivity')
            time.sleep(3)
        capture = adb('exec-out', 'screencap', '-p', binary=True)
        (output / (name + '.png')).write_bytes(capture)
        with Image.open(io.BytesIO(capture)) as frame:
            assert frame.width > frame.height, 'The native game must keep the device in landscape'
            assert len(frame.convert('RGB').getcolors(frame.width * frame.height)) > 1000
            if name != 'title':
                field = frame.convert('RGB').crop((50 * frame.width // 480, 70 * frame.height // 272,
                                                  195 * frame.width // 480, 96 * frame.height // 272))
                golden = sum(red > 220 and green > 200 and blue < 80
                             for red, green, blue in field.getdata())
                assert golden > 100, 'The character name field did not appear after the real Enter key'
                character_pixels[name] = golden
    assert (output / 'title.png').read_bytes() != (output / 'character.png').read_bytes()
    log = adb('logcat', '-d')
    (output / 'logcat.txt').write_text(log, encoding='utf-8')
    assert not any(error in log for error in ['Fatal signal', 'FATAL EXCEPTION', 'outside its backing memory'])
    assert PACKAGE + '/.MissionActivity' in adb('shell', 'dumpsys', 'activity', 'activities')
    report = dict(abi=adb('shell', 'getprop', 'ro.product.cpu.abi').strip(),
                  character_name_gold_pixels=character_pixels,
                  checks=['bootstrap', 'native title', 'real Enter input and character field', 'background/resume'])
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    try:
        verify(args.apk, args.out)
    except BaseException:
        args.out.mkdir(parents=True, exist_ok=True)
        try:
            (args.out / 'failure-logcat.txt').write_text(adb('logcat', '-d'), encoding='utf-8')
        except subprocess.SubprocessError:
            pass
        raise
