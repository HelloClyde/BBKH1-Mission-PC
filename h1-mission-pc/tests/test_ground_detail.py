"""Verify the material format contract and exclude tile-grid signal from SeedVR grass detail."""
from array import array
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from PIL import Image
import numpy as np

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.ground_detail import pack_ground_detail,HEADER
from prepare_ground_detail import extract_detail


class GroundDetailTests(unittest.TestCase):
    def fixture(self,root):
        source=root/'source';source.mkdir()
        metadata=dict(format='h1-seedvr-ground-detail',version=1,width=5,height=1,logical_size=[360,192],detail_png='detail.png')
        (source/'material.json').write_text(json.dumps(metadata),encoding='utf-8')
        values=array('H',[0,1,32767,32768,65535])
        if sys.byteorder!='little':values.byteswap()
        Image.frombytes('I;16',(5,1),values.tobytes()).save(source/'detail.png')
        return source,metadata

    def test_signed_luminance_and_runtime_geometry_roundtrip(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);source,_=self.fixture(root);pack_ground_detail(source,root/'out')
            data=(root/'out/grass-detail.h1td').read_bytes()
            self.assertEqual(HEADER.unpack_from(data),(b'H1TD',1,5,1,360,192,256))
            self.assertEqual(struct.unpack_from('<5h',data,HEADER.size),(-32768,-32767,-1,0,32767))
            self.assertEqual(len(data),HEADER.size+10)

    def test_missing_optional_material_keeps_legacy_package(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);self.assertIsNone(pack_ground_detail(root/'missing',root/'out'))
            self.assertFalse((root/'out').exists())

    def test_material_path_and_dimensions_cannot_escape_contract(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);source,metadata=self.fixture(root)
            metadata['detail_png']='../outside.png';(source/'material.json').write_text(json.dumps(metadata),encoding='utf-8')
            with self.assertRaisesRegex(ValueError,'escape'):pack_ground_detail(source,root/'out')
            metadata['detail_png']='detail.png';metadata['logical_size']=[0,192]
            (source/'material.json').write_text(json.dumps(metadata),encoding='utf-8')
            with self.assertRaisesRegex(ValueError,'bounds'):pack_ground_detail(source,root/'out')

    def test_color_png_is_not_mistaken_for_signed_detail(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);source,_=self.fixture(root)
            Image.new('RGB',(5,1),'green').save(source/'detail.png')
            with self.assertRaisesRegex(ValueError,'unsigned16'):pack_ground_detail(source,root/'out')

    def test_old_grid_edge_signal_is_removed_from_detail(self):
        w,h=512,256;yy,xx=np.mgrid[:h,:w];wx=(xx+.5)/4;wy=(yy+.5)/4
        u=wx/64+wy/32-.5;v=-wx/64+wy/32+.5
        distance=np.minimum(abs(u-np.rint(u)),abs(v-np.rint(v)))/np.hypot(1/256,1/128)
        shade=np.where(distance<1,70.,0.)
        rgb=np.zeros((h,w,3),np.float32)+[100,140,75];rgb+=shade[:,:,None]
        result=extract_detail(rgb,(128,64),(0,0))
        self.assertLess(float(abs(result[distance<2]).mean()),1)
        self.assertLessEqual(float(abs(result).max()),24)


if __name__=='__main__':unittest.main()
