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
from upload_draft_assets import upload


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

    def test_installer_cannot_change_a_published_or_different_source_release(self):
        for state in ({'isDraft':False,'targetCommitish':'correct'},
                      {'isDraft':True,'targetCommitish':'different'}):
            with patch('upload_draft_assets.subprocess.run',return_value=subprocess.CompletedProcess([],0,json.dumps(state),'')) as command:
                with self.assertRaisesRegex(ValueError,'exact source commit'):
                    upload('owner/repository','v0.1.0-beta.1','correct',[])
                self.assertEqual(command.call_count,1)

    def test_checked_installer_gets_a_checksum_sidecar(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);asset=root/'installer.apk';asset.write_bytes(b'checked installer')
            state=subprocess.CompletedProcess([],0,'{"isDraft":true,"targetCommitish":"correct"}','')
            with patch('upload_draft_assets.subprocess.run',return_value=state) as command:
                upload('owner/repository','v0.1.0-beta.1','correct',[asset])
                self.assertEqual(command.call_count,2)
                self.assertIn(str(asset),command.call_args.args[0])
                self.assertIn(str(asset)+'.sha256',command.call_args.args[0])
            import hashlib
            self.assertEqual((root/'installer.apk.sha256').read_text(),
                             hashlib.sha256(asset.read_bytes()).hexdigest()+'  installer.apk\n')
