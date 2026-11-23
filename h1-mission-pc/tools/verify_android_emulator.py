"""Exercise an installed Android APK through the real SDL Activity and key events."""
import argparse
import io
import json
from pathlib import Path
import subprocess
import time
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
    assert (output / 'title.png').read_bytes() != (output / 'character.png').read_bytes()
    log = adb('logcat', '-d')
    (output / 'logcat.txt').write_text(log, encoding='utf-8')
    assert not any(error in log for error in ['Fatal signal', 'FATAL EXCEPTION', 'outside its backing memory'])
    assert PACKAGE + '/.MissionActivity' in adb('shell', 'dumpsys', 'activity', 'activities')
    report = dict(abi=adb('shell', 'getprop', 'ro.product.cpu.abi').strip(),
                  checks=['bootstrap', 'native title', 'real Enter input', 'background/resume'])
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    verify(args.apk, args.out)
