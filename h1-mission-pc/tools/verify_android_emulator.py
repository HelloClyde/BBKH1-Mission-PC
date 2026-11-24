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
TRACE_LOCATIONS = (('/sdcard/Android/data/'+PACKAGE+'/files/game/native-trace.log', False),
                   ('/sdcard/Android/data/'+PACKAGE+'/files/game/native-trace.log', True),
                   ('files/game/native-trace.log', True))


def trace_command(operation, path, as_app):
    """Support shell access to external storage and app-UID access to private internal files."""
    return ('shell', *(('run-as', PACKAGE) if as_app else ()), *operation, path)


def clear_old_trace_logs():
    """A fresh install has no external directory yet; remove only logs that actually exist."""
    for path, as_app in TRACE_LOCATIONS:
        try:
            adb(*trace_command(('test', '-f'), path, as_app))
        except subprocess.CalledProcessError:
            continue
        adb(*trace_command(('rm', '-f'), path, as_app))


def title_event_loop_ready(trace):
    """Resource loading alone is insufficient: Enter must wait until the real menu polls input."""
    trace = trace.replace('\r\n', '\n')
    return all(marker in trace for marker in ('IMAGE_RESOURCE 1\n', 'IMAGE_RESOURCE 2\n', 'API 0+854 '))


def wait_for_title(output, timeout=120):
    """Wait for native initialization instead of dropping the only Enter key during a slow launch."""
    deadline = time.monotonic() + timeout
    errors = {}
    while time.monotonic() < deadline:
        for path, as_app in TRACE_LOCATIONS:
            try:
                trace = adb(*trace_command(('cat',), path, as_app))
            except subprocess.CalledProcessError as error:
                errors[str((path, as_app))] = (error.stderr or b'').decode('utf-8', errors='replace')[-500:]
                continue
            (output/'startup-trace.log').write_text(trace, encoding='utf-8')
            if title_event_loop_ready(trace):
                return
        time.sleep(1)
    raise AssertionError('The native title event loop did not become ready: '+json.dumps(errors))


def character_gold_pixels(capture):
    """Keep the original visible name-field assertion, including its location and color threshold."""
    with Image.open(io.BytesIO(capture)) as frame:
        field = frame.convert('RGB').crop((50 * frame.width // 480, 70 * frame.height // 272,
                                          195 * frame.width // 480, 96 * frame.height // 272))
        return sum(red > 220 and green > 200 and blue < 80 for red, green, blue in field.getdata())


def wait_for_character(output, name, timeout=20):
    """Poll after one real key event; a stalled title screen must still fail validation."""
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        capture = adb('exec-out', 'screencap', '-p', binary=True)
        (output/(name+'.png')).write_bytes(capture)
        golden = character_gold_pixels(capture)
        if golden > 100:
            return capture, golden
        time.sleep(0.5)
    raise AssertionError('The character name field did not appear after the real Enter key')


def window_hierarchy(output, timeout=30):
    """Wait for a real accessibility root and use shell-owned storage, avoiding scoped-storage errors."""
    path = '/data/local/tmp/mission-window.xml'
    deadline, last_error = time.monotonic()+timeout, ''
    while time.monotonic() < deadline:
        try:
            adb('shell', 'rm', '-f', path)
            dump = adb('shell', 'uiautomator', 'dump', path)
            hierarchy = adb('shell', 'cat', path)
            (output/'initial-window.xml').write_text(hierarchy, encoding='utf-8')
            root = ET.fromstring(hierarchy)
            if root.tag != 'hierarchy':
                raise ValueError('Unexpected accessibility root')
            return root
        except (subprocess.CalledProcessError, ET.ParseError, ValueError) as error:
            last_error = str(error)+'; '+locals().get('dump','')[-300:]+'; '+locals().get('hierarchy','')[:300]
            time.sleep(0.5)
    raise AssertionError('Cannot obtain Android window hierarchy: '+last_error)


def adb(*arguments, binary=False):
    """Keep command failures visible, including device-side activity errors."""
    try:
        result = subprocess.run(['adb', *arguments], capture_output=True, check=True, timeout=180)
    except subprocess.CalledProcessError as error:
        error.add_note((error.stderr or b'').decode('utf-8', errors='replace')[-2000:])
        raise
    return result.stdout if binary else result.stdout.decode('utf-8', errors='replace')


def verify(apk, output):
    """Check bootstrap, native rendering, real input and returning from background."""
    output.mkdir(parents=True, exist_ok=True)
    adb('install', '-r', str(apk))
    adb('shell', 'am', 'force-stop', PACKAGE)
    # Remove only diagnostic logs so an earlier session cannot satisfy startup readiness.
    clear_old_trace_logs()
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
    wait_for_title(output)
    # Some SystemUI versions cache the setting before the shell changes it.
    # Acknowledge only the known fullscreen tutorial, using its actual UI bounds.
    for node in window_hierarchy(output).iter('node'):
        if node.get('package') == 'com.android.systemui' and node.get('text') == 'Got it':
            left, top, right, bottom = map(int, re.findall(r'\d+', node.get('bounds', '')))
            adb('shell', 'input', 'tap', str((left + right) // 2), str((top + bottom) // 2))
            time.sleep(1)
    character_pixels = {}
    for name in ['title', 'character', 'resumed']:
        if name == 'character':
            adb('shell', 'input', 'keyevent', '66')
        if name == 'resumed':
            adb('shell', 'input', 'keyevent', '3')
            time.sleep(1)
            adb('shell', 'am', 'start', '-W', '-n', PACKAGE + '/.BootstrapActivity')
            time.sleep(3)
        if name == 'title':
            capture = adb('exec-out', 'screencap', '-p', binary=True)
        else:
            capture, golden = wait_for_character(output, name)
            character_pixels[name] = golden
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
