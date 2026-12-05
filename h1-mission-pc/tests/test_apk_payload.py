"""Bounded nested-APK reads must seek without loading a whole HD asset or crossing its boundary."""
import io
from pathlib import Path
import sys
import tempfile
import unittest
import zipfile
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from apk_payload import StoredMember

class ApkPayloadTests(unittest.TestCase):
    def archive(self,folder,compression=zipfile.ZIP_STORED):
        nested=io.BytesIO()
        with zipfile.ZipFile(nested,'w') as package:
            package.writestr('data/one',b'first');package.writestr('data/two',b'second'*100)
        path=Path(folder)/'game.apk'
        with zipfile.ZipFile(path,'w') as apk:
            apk.writestr('before',b'prefix');apk.writestr('assets/base-data.zip',nested.getvalue(),compress_type=compression);apk.writestr('after',b'private suffix')
        return path,nested.getvalue()
    def test_nested_zip_random_access_and_eof(self):
        with tempfile.TemporaryDirectory() as folder:
            path,expected=self.archive(folder)
            with zipfile.ZipFile(path) as apk,StoredMember(path,apk.getinfo('assets/base-data.zip')) as stream:
                self.assertEqual(stream.read(9),expected[:9]);stream.seek(-20,2);self.assertEqual(stream.read(100),expected[-20:]);self.assertEqual(stream.read(1),b'')
                stream.seek(0)
                with zipfile.ZipFile(stream) as data:self.assertEqual(data.read('data/two'),b'second'*100)
    def test_cannot_seek_outside_asset(self):
        with tempfile.TemporaryDirectory() as folder:
            path,expected=self.archive(folder)
            with zipfile.ZipFile(path) as apk,StoredMember(path,apk.getinfo('assets/base-data.zip')) as stream:
                with self.assertRaises(ValueError):stream.seek(-1)
                with self.assertRaises(ValueError):stream.seek(len(expected)+1)
    def test_rejects_compressed_large_asset(self):
        with tempfile.TemporaryDirectory() as folder:
            path,_=self.archive(folder,zipfile.ZIP_DEFLATED)
            with zipfile.ZipFile(path) as apk:
                with self.assertRaisesRegex(ValueError,'uncompressed'):StoredMember(path,apk.getinfo('assets/base-data.zip'))

if __name__=='__main__':unittest.main()
