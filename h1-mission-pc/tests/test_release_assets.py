"""Verify Release splitting, failed-download recovery and published-release protection."""
from pathlib import Path
import json
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools'))
from publish_runtime_release import stage_assets, publish
from join_release_archive import join


class ReleaseAssetTests(unittest.TestCase):
    def inputs(self, root):
        archive, report = root/'runtime.zip', root/'runtime.json'
        archive.write_bytes(bytes(range(199)))
        report.write_text('{}')
        return archive, report

    def test_split_round_trip_and_single_file_keeps_original(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);archive,report=self.inputs(root)
            assets=stage_assets(archive,report,root/'parts',chunk_bytes=64)
            manifest=root/'parts/download-manifest.json'
            identity=json.loads(manifest.read_text())
            self.assertEqual([part['bytes'] for part in identity['parts']],[64,64,64,7])
            self.assertTrue((root/'parts/join_release_archive.py').is_file())
            self.assertEqual(join(manifest,root/'joined.zip'),199)
            self.assertEqual((root/'joined.zip').read_bytes(),archive.read_bytes())
            single=stage_assets(archive,report,root/'single',chunk_bytes=200)
            self.assertEqual(single[0],archive)
            self.assertFalse((root/'single/runtime.zip').exists())

    def test_bad_part_never_publishes_partial_archive(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);archive,report=self.inputs(root)
            stage_assets(archive,report,root/'parts',chunk_bytes=64)
            (root/'parts/runtime.zip.002').write_bytes(b'damaged')
            with self.assertRaisesRegex(ValueError,'Damaged'):
                join(root/'parts/download-manifest.json',root/'joined.zip')
            self.assertFalse((root/'joined.zip').exists())
            self.assertFalse(any(path.name.startswith('tmp') for path in root.iterdir()))

    def test_existing_download_and_published_release_are_preserved(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);existing=root/'joined.zip';existing.write_bytes(b'previous download')
            with self.assertRaisesRegex(ValueError,'already exists'):
                join(root/'not-read.json',existing)
            self.assertEqual(existing.read_bytes(),b'previous download')
            with patch('publish_runtime_release.subprocess.run',return_value=subprocess.CompletedProcess([],0,'{"isDraft":false}','')) as command:
                with self.assertRaisesRegex(ValueError,'published release'):
                    publish([], 'owner/repository','tag','commit','2k',root)
                self.assertEqual(command.call_count,1)

    def test_authentication_failure_does_not_create_a_release(self):
        failure=subprocess.CompletedProcess([],1,'','HTTP 403: forbidden')
        with patch('publish_runtime_release.subprocess.run',return_value=failure) as command:
            with self.assertRaisesRegex(RuntimeError,'403'):
                publish([], 'owner/repository','tag','commit','2k',Path('.'))
            self.assertEqual(command.call_count,1)
