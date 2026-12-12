"""Learn and persist the first dart through real Android screen taps in both touch modes."""
import argparse
import base64
import configparser
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import subprocess
import time
import zlib
from PIL import Image
from save_editor.model import SaveDocument, DECODE, ENCODE
from save_editor.progression import experience_thresholds, level_stat_gains
from verify_android_emulator import (PACKAGE, adb, clear_old_trace_logs,
                                     trace_command, wait_for_title, window_hierarchy)
from verify_android_hd import read_trace


CATALOG_OFFSET = 12926  # VERSION-2.0, 12 rows of five little-endian uint16 values


def fixture_bytes():
    """Reproduce the missing first tier in an unlearned level-four synthetic save."""
    path = Path(__file__).parents[1] / 'tests/fixtures/dart-new-character.json'
    fixture = json.loads(path.read_text(encoding='utf-8'))
    raw = zlib.decompress(base64.b64decode(fixture['save_zlib_base64']))
    assert hashlib.sha256(raw).hexdigest() == fixture['sha256']
    document = SaveDocument(raw)
    assert document.read_word(0, 0x38) == 1 and not document.actors[0x82]
    current = document.values(0)
    gains = level_stat_gains(1, 4, current['physique'])
    changes = {key: current[key] + amount for key, amount in gains.items()}
    changes.update(spirit_points=60, attribute_points=15, learning_points=2)
    document.update(0, changes)
    thresholds = experience_thresholds()
    for offset, value in ((0x3c, thresholds[2]), (0x40, 0),
                          (0x44, thresholds[3]-thresholds[2]), (0x48, thresholds[3])):
        struct.pack_into('<I', document.actors, offset, value)
    struct.pack_into('<H', document.actors, 0x38, 4)
    raw = document.to_bytes()
    assert struct.unpack_from('<5H', raw.translate(DECODE), CATALOG_OFFSET) == (5701, 5702, 5703, 5704, 0)
    return raw[:CATALOG_OFFSET] + bytes(2).translate(ENCODE) + raw[CATALOG_OFFSET+2:]


def capture(output, name):
    """Retain the actual device frame, including overlays and the learn button."""
    raw = adb('exec-out', 'screencap', '-p', binary=True)
    (output / (name + '.png')).write_bytes(raw)
    with Image.open(io.BytesIO(raw)) as image:
        return image.size


def wait_trace(output, marker, timeout=60):
    """Wait for a production resource/load marker without manufacturing UI state."""
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        _, trace, _ = read_trace()
        if marker in trace:
            return trace
        time.sleep(.5)
    (output / 'failure.trace').write_text(trace, encoding='utf-8')
    capture(output, 'failure')
    raise AssertionError('Native UI did not reach ' + marker)


def tap_node(output, identifier):
    """Operate the real Android settings widgets using their accessibility bounds."""
    tree = window_hierarchy(output)
    node = next(n for n in tree.iter('node') if n.get('resource-id') == identifier)
    x1, y1, x2, y2 = map(int, re.findall(r'\d+', node.get('bounds')))
    adb('shell', 'input', 'tap', str((x1+x2)//2), str((y1+y2)//2))
    time.sleep(.5)


def set_mode(output, mode):
    """Select click-only or virtual controls through the shipping settings dialog."""
    tap_node(output, PACKAGE + ':id/touch_settings_button')
    tap_node(output, PACKAGE + ':id/touch_mode_' + mode)
    tap_node(output, 'android:id/button1')


def game_viewport(output, root, as_app):
    """Account for the SDL surface and renderer letterboxing rather than assuming screen pixels."""
    width, height = capture(output, 'title')
    ini = configparser.ConfigParser()
    ini.read_string(adb(*trace_command(('cat',), root + '/mission-pc.ini', as_app)))
    render_width = ini.getint('display', 'render_width', fallback=480)
    render_height = ini.getint('display', 'render_height', fallback=272)
    tree = window_hierarchy(output)
    surfaces = [node for node in tree.iter('node')
                if 'Surface' in node.get('class', '') and node.get('bounds')]
    bounds = (0, 0, width, height)
    if surfaces:
        bounds = tuple(map(int, re.findall(r'\d+', surfaces[0].get('bounds'))))
    left, top, right, bottom = bounds
    scale = min((right-left)/render_width, (bottom-top)/render_height)
    return (left+((right-left)-render_width*scale)/2,
            top+((bottom-top)-render_height*scale)/2,
            render_width*scale, render_height*scale)


def tap_game(viewport, x, y):
    """Send real touchscreen down/up through Android and SDL, not the CLI replay path."""
    left, top, width, height = viewport
    adb('shell', 'input', 'tap', str(round(left+x*width/480)), str(round(top+y*height/272)))
    time.sleep(1)


def skill_button_visible(frame, viewport):
    """Observe the learn-button gold text/frame and the skill-window border on device pixels."""
    left, top, width, height = viewport
    def fraction(rectangle):
        x1, y1, x2, y2 = rectangle
        crop = frame.convert('RGB').crop((round(left+x1*width/480), round(top+y1*height/272),
                                          round(left+x2*width/480), round(top+y2*height/272)))
        gold = sum(r > 120 and g > 80 and r > g*1.05 and b < g*.7 for r, g, b in crop.getdata())
        return gold / (crop.width * crop.height)
    return fraction((304,55,384,80)) > .05 and fraction((58,25,62,230)) > .08


def wait_skill_button(output, viewport):
    """Non-image skill definitions need not appear in image-resource logs; inspect the real UI."""
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        capture(output, 'skill-list')
        with Image.open(output/'skill-list.png') as frame:
            if skill_button_visible(frame, viewport):
                return
        time.sleep(.5)
    raise AssertionError('The actual skill window/learn button is not visible')


def exercise(output, mode, fixture):
    """Choose the dart, activate its visible learn button, confirm, and verify the saved skill."""
    output.mkdir(parents=True, exist_ok=True)
    root, _, as_app = read_trace()
    adb('shell', 'am', 'force-stop', PACKAGE)
    save_path = root + '/data/lyxz1.lysav'
    # -T prevents terminal byte conversion. tee returns the exact written bytes as a transport check.
    access = ['run-as', PACKAGE] if as_app else []
    written = subprocess.run(['adb', 'shell', '-T', *access, 'tee', save_path],
                             input=fixture, capture_output=True, timeout=30)
    assert written.returncode == 0, written.stderr.decode('utf-8', errors='replace')
    assert written.stdout == fixture, 'Save fixture transport changed bytes'
    clear_old_trace_logs()
    adb('shell', 'am', 'start', '-W', '-n', PACKAGE + '/.BootstrapActivity')
    wait_for_title(output)
    set_mode(output, mode)
    viewport = game_viewport(output, root, as_app)
    adb('shell', 'input', 'keyevent', '20')
    time.sleep(.3)
    adb('shell', 'input', 'keyevent', '66')
    wait_trace(output, 'IMAGE_RESOURCE 5\n')
    adb('shell', 'input', 'keyevent', '66')
    wait_trace(output, 'WORLD load camera=')
    wait_trace(output, 'IMAGE_RESOURCE 6\n')
    time.sleep(1)
    # The bottom HUD skill icon is how a phone player opens the skill list.
    tap_game(viewport, 71, 263)
    wait_skill_button(output, viewport)
    tap_game(viewport, 90, 77)
    capture(output, 'dart-selected')
    tap_game(viewport, 340, 65)
    capture(output, 'learn-confirmation')
    tap_game(viewport, 286, 152)
    time.sleep(8)
    capture(output, 'learned')
    tap_game(viewport, 377, 27)
    adb('shell', 'input', 'keyevent', '111')
    time.sleep(1)
    adb('shell', 'input', 'keyevent', '20')
    time.sleep(.3)
    adb('shell', 'input', 'keyevent', '66')
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        raw = adb('exec-out', *(('run-as', PACKAGE) if as_app else ()), 'cat', save_path, binary=True)
        saved = SaveDocument(raw)
        if saved.read_word(0, 0x204) == 5701 and saved.read_word(0, 0x76) == 1:
            break
        time.sleep(.5)
    else:
        capture(output, 'failure')
        raise AssertionError('Real taps did not learn/persist dart: ' +
                             str(dict(skill=saved.read_word(0, 0x204), points=saved.read_word(0, 0x76))))
    assert saved.actors[0x82] == 1
    assert struct.unpack_from('<5H', raw.translate(DECODE), CATALOG_OFFSET) == (5701, 5702, 5703, 5704, 1)
    other_skills = slice(CATALOG_OFFSET+10, CATALOG_OFFSET+120)
    assert raw[other_skills] == fixture[other_skills]
    (output / 'learned.lysav').write_bytes(raw)
    _, trace, _ = read_trace()
    (output / 'native.trace').write_text(trace, encoding='utf-8')
    return dict(mode=mode, viewport=viewport, learn_button_visible=True, skill=5701, points_before=2, points_after=1,
                missing_first_tier_recovered=True, other_skill_rows_unchanged=True,
                learned_count=saved.actors[0x82], saved=True)


def verify(output):
    """Only run destructive fixture setup on the disposable CI emulator."""
    assert adb('shell', 'getprop', 'ro.kernel.qemu').strip() == '1', 'Requires disposable emulator'
    output.mkdir(parents=True, exist_ok=True)
    fixture = fixture_bytes()
    report = dict(abi=adb('shell', 'getprop', 'ro.product.cpu.abi').strip(),
                  cases=[exercise(output/mode, mode, fixture) for mode in ('click', 'virtual')])
    (output / 'acceptance.json').write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')
    print(json.dumps(report))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', required=True, type=Path)
    arguments = parser.parse_args()
    try:
        verify(arguments.out)
    except BaseException:
        arguments.out.mkdir(parents=True, exist_ok=True)
        capture(arguments.out, 'failure')
        (arguments.out/'failure-logcat.txt').write_text(adb('logcat', '-d'), encoding='utf-8')
        raise
