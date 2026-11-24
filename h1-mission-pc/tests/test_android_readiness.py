"""Ensure slow Android startup cannot lose input or turn an unchanged title into a passing test."""
from pathlib import Path
import io
import sys
import tempfile
import unittest
import subprocess
from unittest.mock import patch
from PIL import Image, ImageDraw
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from verify_android_emulator import title_event_loop_ready, wait_for_character, clear_old_trace_logs


def screenshot(character):
    image=Image.new('RGB',(480,272),(20,20,20))
    if character:
        ImageDraw.Draw(image).rectangle((60,74,180,90),fill=(255,220,0))
    stream=io.BytesIO();image.save(stream,'PNG');return stream.getvalue()


class AndroidReadinessTests(unittest.TestCase):
    def test_loaded_images_do_not_mean_input_is_ready(self):
        trace='IMAGE_RESOURCE 1\nIMAGE_RESOURCE 2\n'
        self.assertFalse(title_event_loop_ready(trace))
        self.assertTrue(title_event_loop_ready(trace+'API 0+854 args=00000000\n'))
        self.assertTrue(title_event_loop_ready((trace+'API 0+854 args=0\n').replace('\n','\r\n')))
        self.assertFalse(title_event_loop_ready('IMAGE_RESOURCE 10001\nIMAGE_RESOURCE 2\nAPI 0+854 args=0'))

    def test_slow_transition_waits_without_sending_extra_input(self):
        with tempfile.TemporaryDirectory() as folder, patch('verify_android_emulator.time.sleep'), \
             patch('verify_android_emulator.adb',side_effect=[screenshot(False),screenshot(True)]) as command:
            capture,golden=wait_for_character(Path(folder),'character')
            self.assertGreater(golden,100)
            self.assertEqual(capture,(Path(folder)/'character.png').read_bytes())
            self.assertEqual(command.call_count,2)
            self.assertTrue(all(call.args==('exec-out','screencap','-p') for call in command.call_args_list))

    def test_unchanged_title_times_out_and_keeps_failure_capture(self):
        with tempfile.TemporaryDirectory() as folder, patch('verify_android_emulator.time.sleep'), \
             patch('verify_android_emulator.time.monotonic',side_effect=[0,1,21]), \
             patch('verify_android_emulator.adb',return_value=screenshot(False)):
            with self.assertRaisesRegex(AssertionError,'name field'):
                wait_for_character(Path(folder),'character')
            self.assertEqual((Path(folder)/'character.png').read_bytes(),screenshot(False))

    def test_first_install_does_not_try_to_delete_a_nonexistent_external_log(self):
        with patch('verify_android_emulator.adb',side_effect=subprocess.CalledProcessError(1,['test'])) as command:
            clear_old_trace_logs()
            self.assertEqual(command.call_count,3)
            self.assertTrue(all('test' in call.args and 'rm' not in call.args for call in command.call_args_list))

    def test_only_existing_diagnostic_log_is_removed(self):
        missing=subprocess.CalledProcessError(1,['test'])
        with patch('verify_android_emulator.adb',side_effect=['','',missing,missing]) as command:
            clear_old_trace_logs()
            removals=[call.args for call in command.call_args_list if 'rm' in call.args]
            self.assertEqual(len(removals),1)
            self.assertTrue(removals[0][-1].endswith('/game/native-trace.log'))
