"""Validate the accepted generated sprites and deterministic native packing."""
import hashlib,json,struct,sys,tempfile,unittest
from pathlib import Path
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from pack_map_view_skin import pack,SPRITES

ASSETS=Path(__file__).resolve().parents[2]/'assets/mission-ui/map-view'


class MapViewSkin(unittest.TestCase):
    def test_actual_generated_inputs_repack_exactly(self):
        record=json.loads((ASSETS/'generation.json').read_text(encoding='utf-8'))
        for name,key in [('gpt-generated-sheet.png','source_sha256'),('label.png','label_source_sha256')]:
            self.assertEqual(hashlib.sha256((ASSETS/name).read_bytes()).hexdigest(),record[key])
        with tempfile.TemporaryDirectory() as directory:
            packed=pack(ASSETS/'gpt-generated-sheet.png',directory,ASSETS/'label.png')
            self.assertEqual(packed['sprites'][0]['source_image'],'label.png')
            self.assertEqual((Path(directory)/'15000.h1tx').read_bytes(),(ASSETS/'15000.h1tx').read_bytes())
            self.assertEqual(Image.open(Path(directory)/'atlas.png').tobytes(),Image.open(ASSETS/'atlas.png').tobytes())

    def test_transparent_gutters_and_native_texture_contract(self):
        raw=(ASSETS/'15000.h1tx').read_bytes();header=struct.unpack_from('<4s7I',raw)
        self.assertEqual(header,(b'H1TX',1,60,120,360,720,1,1))
        self.assertLessEqual(len(raw)-32,1024*1024)
        atlas=Image.open(ASSETS/'atlas.png').convert('RGBA')
        self.assertEqual(raw[32:],atlas.tobytes('raw','BGRA'))
        self.assertEqual(len(SPRITES),17)
        for top,bottom in [(12,16),(61,64),(118,120)]:
            self.assertIsNone(atlas.getchannel('A').crop((0,top*6,360,bottom*6)).getbbox())
        pixels=atlas.tobytes()
        for offset in range(0,len(pixels),4):
            if not pixels[offset+3]:self.assertEqual(pixels[offset:offset+3],b'\0\0\0')


if __name__=='__main__':unittest.main()
