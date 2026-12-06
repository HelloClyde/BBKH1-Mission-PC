"""Shared HD staging preserves data bytes, validates provenance and excludes executables."""
from pathlib import Path
import hashlib,json,sys,tempfile,unittest,zipfile
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from prepare_android_hd import prepare

class SharedHdTests(unittest.TestCase):
    def fixture(self,root):
        profile=root/'profile.json';profile.write_bytes(b'accepted profile')
        identity=dict(quality='2k',texture_count=1232,animation_count=105,
            profile_sha256=hashlib.sha256(profile.read_bytes()).hexdigest())
        archive=root/'shared.zip'
        with zipfile.ZipFile(archive,'w') as package:
            package.writestr('data-build.json',json.dumps(identity))
            package.writestr('mission-pc.ini','[display]\nrender_width=2560\nrender_height=1440\n')
            package.writestr('data/fixture.h1tx',b'compressed texture')
            package.writestr('h1_mission.exe',b'not for Mac or Android')
            package.writestr('SDL2.dll',b'not for Mac or Android')
        return archive,profile,hashlib.sha256(archive.read_bytes()).hexdigest()

    def test_both_platforms_preserve_payload_and_exclude_windows(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);archive,profile,digest=self.fixture(root)
            for platform in ('android','macos'):
                out=root/platform
                with patch('prepare_android_hd.verify',return_value={'complete':True}) as validator:
                    prepare(archive,profile,out,digest,platform)
                    validator.assert_called_once_with(archive)
                self.assertEqual((out/'data/fixture.h1tx').read_bytes(),b'compressed texture')
                self.assertFalse((out/'h1_mission.exe').exists())
                self.assertFalse((out/'SDL2.dll').exists())
                self.assertEqual(json.loads((out/(platform+'-hd-source.json')).read_text())['platform'],platform)

    def test_wrong_digest_and_profile_never_create_destination(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);archive,profile,digest=self.fixture(root)
            out=root/'out'
            with self.assertRaisesRegex(ValueError,'SHA256 mismatch'):prepare(archive,profile,out,'0'*64,'macos')
            profile.write_bytes(b'another profile')
            with patch('prepare_android_hd.verify',return_value={}):
                with self.assertRaisesRegex(ValueError,'differs'):prepare(archive,profile,out,digest,'macos')
            self.assertFalse(out.exists())

    def test_existing_directory_is_preserved(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);archive,profile,digest=self.fixture(root)
            out=root/'existing';out.mkdir();save=out/'my-save.lysav';save.write_bytes(b'keep')
            with self.assertRaisesRegex(ValueError,'fresh'):prepare(archive,profile,out,digest,'macos')
            self.assertEqual(save.read_bytes(),b'keep')

if __name__=='__main__':unittest.main()
