"""Check map identity, actual staggered placement and standalone navigation pack bytes."""
import json,struct,sys,tempfile,unittest
from pathlib import Path
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.minimaps import compose_overview,pack_minimap,MINIMAP_HEADER,map_fingerprint


class MinimapAssetsTests(unittest.TestCase):
    def test_geometry_color_key_and_static_anchor(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);(root/'maps').mkdir();(root/'images').mkdir();(root/'records').mkdir()
            atlas=Image.new('RGBA',(128,32),(255,0,0,255));atlas.paste((0,0,255,255),(64,0,128,32));atlas.save(root/'images/terrain.png')
            body=Image.new('RGBA',(6,6),(0,255,0,255));body.putpixel((0,0),(255,0,255,255));body.save(root/'images/body.png')
            (root/'records/object.bin').write_bytes(struct.pack('<hh3H',2,3,6,6,2)+bytes(10))
            cells=[0]*(4*8);cells[2]=1
            raw=bytearray(36);struct.pack_into('<H',raw,2,1);struct.pack_into('<HH',raw,6,4,8)
            struct.pack_into('<H',raw,14,1);struct.pack_into('<I',raw,20,36+len(cells)*4)
            raw.extend(struct.pack('<32I',*cells));raw.extend(struct.pack('<3H2B',2,4,3,0,0));(root/'maps/test.map').write_bytes(raw)
            entries={1:dict(id=1,type=1,editable='images/terrain.png',image=dict(tile_width=64,tile_height=32,width=128,height=32,tile_count=2)),
                2:dict(id=2,type=1,editable='images/body.png',image=dict(tile_width=6,tile_height=6,width=6,height=6,tile_count=1)),
                3:dict(id=3,type=4,editable='records/object.bin')}
            entry=dict(id=4,type=3,editable='maps/test.map');image,record=compose_overview(root,entries,entry,max_edge=160)
            self.assertEqual(image.size,(160,96));self.assertEqual(record['static_bodies'],1)
            self.assertEqual(image.getpixel((90,10))[:3],(0,0,255))
            # Tile(2,4) -> world(96,40), anchor(2,3), preserving keyed top-left.
            self.assertEqual(image.getpixel((95,38))[:3],(0,255,0))
            self.assertNotEqual(image.getpixel((94,37))[:3],(255,0,255))
            self.assertEqual(record['map_hash'],map_fingerprint(cells))

    def test_dynamic_occupancy_ignored_but_terrain_changes_invalidate(self):
        self.assertEqual(map_fingerprint([1,2,3]),map_fingerprint([1,0x20000002,3]))
        self.assertNotEqual(map_fingerprint([1,2,3]),map_fingerprint([1,4,3]))

    def test_bound_bgra_pack_and_dimension_rejection(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);png=root/'map.png';Image.new('RGBA',(2,3),(11,22,33,255)).save(png)
            record=dict(map_id=742,terrain_id=741,columns=100,rows=250,map_hash=123,
                world_width=3232,world_height=2032,width=2,height=3)
            target=root/'00742.h1mm';result=pack_minimap(png,record,target);data=target.read_bytes()
            self.assertEqual(MINIMAP_HEADER.unpack(data[:44]),(b'H1MM',1,742,741,100,250,123,3232,2032,2,3))
            self.assertEqual(data[44:],bytes([33,22,11,255])*6);self.assertEqual(result['bytes'],68)
            record['width']=4
            with self.assertRaises(ValueError):pack_minimap(png,record,target)


if __name__=='__main__':unittest.main()
