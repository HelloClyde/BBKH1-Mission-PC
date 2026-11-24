"""Verify failed-publication recovery and lossless edge cases against real byte inputs."""
from pathlib import Path
import random
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from mission_assets.compression import compress_asset, decompress_asset, encode_block, decode_block


class CompressionTests(unittest.TestCase):
    def test_failed_write_preserves_previous_output_and_input(self):
        with tempfile.TemporaryDirectory() as folder:
            source, output = Path(folder)/'source.raw', Path(folder)/'output.h1cz'
            source.write_bytes(b'original source'); output.write_bytes(b'last complete package')
            def fail(incoming, staged, *args):
                staged.write_bytes(b'partial output')
                raise OSError('disk full')
            with patch('mission_assets.compression._compress_asset_blocks', side_effect=fail):
                with self.assertRaises(OSError):
                    compress_asset(source, output)
            self.assertEqual(source.read_bytes(), b'original source')
            self.assertEqual(output.read_bytes(), b'last complete package')
            self.assertEqual(len(list(Path(folder).iterdir())), 2)

    def test_old_container_upgrade_keeps_exact_bytes(self):
        fixtures = Path(__file__).parent/'fixtures/asset-file'
        with tempfile.TemporaryDirectory() as folder:
            raw, packed, restored = (Path(folder)/name for name in ('source.raw','new.h1cz','restored.raw'))
            decompress_asset(fixtures/'packed.h1cz', raw)
            compress_asset(raw, packed, block_size=4096)
            decompress_asset(packed, restored)
            self.assertEqual(restored.read_bytes(), (fixtures/'reference.raw').read_bytes())

    def test_very_narrow_image_blocks_are_bounded_and_exact(self):
        raw = random.Random(620).randbytes(262144)
        encoded, codec = encode_block(raw, width=1, webp=True, level=9)
        self.assertEqual(decode_block(encoded, codec, len(raw)), raw)
