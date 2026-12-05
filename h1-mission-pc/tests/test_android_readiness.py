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
from verify_android_emulator import title_event_loop_ready, wait_for_character, clear_old_trace_logs, window_hierarchy
from verify_android_hd import world_cameras


def screenshot(character):
    image=Image.new('RGB',(480,272),(20,20,20))
    if character:
        ImageDraw.Draw(image).rectangle((60,74,180,90),fill=(255,220,0))
    stream=io.BytesIO();image.save(stream,'PNG');return stream.getvalue()


class AndroidReadinessTests(unittest.TestCase):
    def test_world_readiness_uses_real_terrain_after_api_trace_is_capped(self):
        trace='API 0+854 args=0\nIMAGE_RESOURCE 6\nTERRAIN_BUILD resource=741 chunks=49 bytes=59621632 camera=1744,1046 world=0\n'
        self.assertEqual(world_cameras(trace),[(1744,1046)])
        self.assertEqual(world_cameras(trace.replace('\n','\r\n')),[(1744,1046)])
        self.assertEqual(world_cameras(trace+'TERRAIN_BUILD resource=741 chunks=0 bytes=59621632 camera=1750,1046 world=0\n')[-1],(1750,1046))

    def test_loading_or_zero_byte_terrain_is_not_a_running_world(self):
        self.assertFalse(world_cameras('IMAGE_RESOURCE 6\nAPI 0+854 args=0\n'))
        self.assertFalse(world_cameras('TERRAIN_BUILD resource=741 bytes=12 camera=1,2\n'))
        self.assertFalse(world_cameras('IMAGE_RESOURCE 37\nTERRAIN_BUILD resource=741 bytes=0 camera=1,2\n'))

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

    def test_transient_missing_hierarchy_cannot_be_parsed_as_a_valid_window(self):
        missing=subprocess.CalledProcessError(1,['cat'],stderr=b'No such file')
        valid='<hierarchy><node package="org.bbkh1.mission" /></hierarchy>'
        replies=['','ERROR: null root node',missing,'','UI hierarchy dumped',valid]
        with tempfile.TemporaryDirectory() as folder, patch('verify_android_emulator.time.sleep'), \
             patch('verify_android_emulator.adb',side_effect=replies):
            root=window_hierarchy(Path(folder))
            self.assertEqual(root.tag,'hierarchy')
            self.assertEqual((Path(folder)/'initial-window.xml').read_text(),valid)

    def test_permanently_invalid_hierarchy_still_fails(self):
        with tempfile.TemporaryDirectory() as folder, patch('verify_android_emulator.time.sleep'), \
             patch('verify_android_emulator.time.monotonic',side_effect=[0,1,31]), \
             patch('verify_android_emulator.adb',side_effect=['','null root','cat: file missing']):
            with self.assertRaisesRegex(AssertionError,'window hierarchy'):
                window_hierarchy(Path(folder))
