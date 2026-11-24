"""Publication safety and real image encoding contracts for the compact product."""
from pathlib import Path
import io
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch
from PIL import Image
import zstandard
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from mission_assets.image_pack import compress_image_asset, compress_generated_image, encode_image
from mission_assets.image_pack import sparse_encode, sparse_decode


class ImagePackTests(unittest.TestCase):
    def test_alpha_including_partial_pixels_is_exact(self):
        pixels=bytes(c for i in range(31*23) for c in (i%256,(i*3)%256,(i*7)%256,i%256))
        payload,_,_=encode_image(pixels,31,23,85)
        raw=zstandard.ZstdDecompressor().decompress(payload)
        magic,webp,mask,patch=struct.unpack_from('<4sIII',raw)
        self.assertEqual((magic,mask,patch),(b'WPI1',0,0))
        decoded=Image.open(io.BytesIO(raw[16:16+webp])).convert('RGBA').tobytes('raw','BGRA')
        self.assertEqual(pixels[3::4],decoded[3::4])
        self.assertNotEqual(pixels,decoded)

    def test_failed_encoder_keeps_previous_product_and_generated_input(self):
        with tempfile.TemporaryDirectory() as folder:
            source=Path(folder)/'source';product=Path(folder)/'product'
            source.write_bytes(b'original');product.write_bytes(b'complete')
            def fail(incoming,staged,*args):
                staged.write_bytes(b'incomplete');raise OSError('disk full')
            with patch('mission_assets.image_pack._encode',side_effect=fail):
                with self.assertRaises(OSError):compress_image_asset(source,product,11)
                with self.assertRaises(OSError):compress_generated_image(source,11)
            self.assertEqual(source.read_bytes(),b'original');self.assertEqual(product.read_bytes(),b'complete')
            self.assertEqual(len(list(Path(folder).iterdir())),2)

    def test_ui_invisible_rgb_is_lossless_and_terrain_edge_patch_is_exact(self):
        pixels=bytes(c for y in range(19) for x in range(23) for c in
                     (x*11,y*13,(x+y)*6,0 if x%5==0 else 127 if y%7==0 else 255))
        for lossless in (True,False):
            payload,_,_=encode_image(pixels,23,19,85,lossless,True)
            raw=zstandard.ZstdDecompressor().decompress(payload)
            _,webp,mask,patch=struct.unpack_from('<4sIII',raw)
            decoded=bytearray(Image.open(io.BytesIO(raw[16:16+webp])).convert('RGBA').tobytes('raw','BGRA'))
            bits=raw[16+webp:16+webp+mask];rgb=raw[16+webp+mask:];cursor=0
            for i in range(23*19):
                if mask and bits[i//8]&(1<<(i%8)):
                    decoded[i*4:i*4+3]=rgb[cursor:cursor+3];cursor+=3
            self.assertEqual(cursor,patch)
            for i in range(23*19):
                x,y=i%23,i//23
                if lossless or x<2 or y<2 or x>=21 or y>=17:
                    self.assertEqual(decoded[i*4:i*4+4],pixels[i*4:i*4+4])
            self.assertEqual(sparse_decode(sparse_encode(decoded),23,19)[3::4],pixels[3::4])
