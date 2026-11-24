"""Exercise known pixel colors, tile order, RLE limits and editable archive rebuilds."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest
import wave
import hashlib
import json

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from PIL import Image
from mission_assets import archive
from mission_assets.images import HEADER, decode_image, encode_image


def known_image(depth=24):
    """Independent literal/repeated-run fixture with two adjacent tiles."""
    if depth == 24:
        first = struct.pack("<H", 0x8004) + bytes([3, 2, 1, 255, 0, 255,
                                                  6, 5, 4, 9, 8, 7])
        second = struct.pack("<H", 4) + bytes([10, 11, 12])
    else:
        first = struct.pack("<H", 0x8004) + bytes([3, 2, 1, 17, 6, 5, 4, 200,
                                                  9, 8, 7, 255, 12, 11, 10, 0])
        second = struct.pack("<H", 4) + bytes([13, 14, 15, 90])
    return HEADER.pack(2, 2, depth, 6, 2, 4, 2) + struct.pack("<II", 20, 20 + len(first)) + first + second


class ImageTests(unittest.TestCase):
    def test_known_bgr_colors_transparency_and_tile_order(self):
        image, metadata = decode_image(known_image())
        self.assertEqual(image.size, (4, 2))
        self.assertEqual(image.getpixel((0, 0)), (1, 2, 3, 255))
        self.assertEqual(image.getpixel((1, 0)), (255, 0, 255, 0))
        self.assertEqual(image.getpixel((0, 1)), (4, 5, 6, 255))
        self.assertEqual(image.getpixel((2, 0)), (12, 11, 10, 255))
        rebuilt, _ = decode_image(encode_image(image, metadata))
        self.assertEqual(rebuilt.tobytes(), image.tobytes())

    def test_bgra_alpha_is_preserved(self):
        image, metadata = decode_image(known_image(32))
        self.assertEqual(image.getpixel((0, 0)), (1, 2, 3, 17))
        self.assertEqual(image.getpixel((1, 1)), (10, 11, 12, 0))
        self.assertEqual(image.getpixel((3, 1)), (15, 14, 13, 90))
        rebuilt, _ = decode_image(encode_image(image, metadata))
        self.assertEqual(rebuilt.tobytes(), image.tobytes())

    def test_color_key_overrides_32_bit_alpha(self):
        payload = HEADER.pack(1, 1, 32, 6, 1, 1, 1) + struct.pack("<I", 16)
        payload += struct.pack("<H", 1) + bytes([255, 0, 255, 255])
        image, metadata = decode_image(payload)
        self.assertEqual(image.getpixel((0, 0)), (255, 0, 255, 0))
        rebuilt, _ = decode_image(encode_image(image, metadata))
        self.assertEqual(rebuilt.tobytes(), image.tobytes())

    def test_long_literal_and_repeated_spans(self):
        metadata = dict(tile_width=40000, tile_height=1, width=40000, height=1,
                        bits_per_pixel=32, flags=6, tile_count=1)
        for literal in (False, True):
            image = Image.new("RGBA", (40000, 1), (1, 2, 3, 255))
            if literal:
                image.putdata([(index & 255, index >> 8, 7, 255) for index in range(40000)])
            rebuilt, _ = decode_image(encode_image(image, metadata))
            self.assertEqual(rebuilt.tobytes(), image.tobytes())

    def test_invalid_stream_and_incompatible_edits_are_rejected(self):
        image, metadata = decode_image(known_image())
        with self.assertRaisesRegex(ValueError, "Truncated"):
            decode_image(known_image()[:-2])
        with self.assertRaisesRegex(ValueError, "size"):
            encode_image(image.resize((8, 4)), metadata)
        image.putpixel((0, 0), (1, 2, 3, 128))
        with self.assertRaisesRegex(ValueError, "transparency"):
            encode_image(image, metadata)


class ArchiveTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.root = Path(self.temporary.name)
        self.data = self.root / "data"
        self.assets = self.root / "assets"
        self.output = self.root / "packed"
        self.data.mkdir()
        image = known_image()
        pcm = struct.pack("<hhhh", -32768, -1, 0, 32767)
        script = b"SCRIPT\0\x01\x02\x03"
        rows = [(0x10001, 0, len(image)), (0x40002, len(image), 0),
                (0x90003, len(image), len(pcm)),
                (0x20004, len(image) + len(pcm), len(script)), (0, 0, 0), (0, 0, 0)]
        (self.data / "DataLib.dat").write_bytes(image + pcm + script)
        (self.data / "DataLibIndex.dat").write_bytes(b"".join(archive.INDEX_RECORD.pack(*row) for row in rows))
        for name in archive.SUPPORT_FILES:
            (self.data / name).write_bytes(b"fixture-" + name.encode())
        archive.unpack(self.data, self.assets, lambda *args, **kwargs: None)

    def tearDown(self):
        self.temporary.cleanup()

    def test_compact_archive_sink_keeps_base_archive_and_hd_tile_geometry(self):
        import io
        from verify_runtime_package import first_logical_bytes
        path = self.assets / 'images/00001.png'
        with Image.open(path) as image:
            image.resize((8, 4), Image.Resampling.NEAREST).save(path)
        published = []
        report = archive.pack(self.assets, self.output, compressed='compact',
                              texture_sink=lambda path, rid: published.append((rid, path.read_bytes())))
        self.assertTrue(report['original_data_matches'] and report['original_index_matches'])
        self.assertEqual([item[0] for item in published], [1])
        packed = published[0][1]
        self.assertEqual(packed[:4], b'H1IP')
        prefix, logical = first_logical_bytes(io.BytesIO(packed), len(packed))
        self.assertEqual(struct.unpack('<4s7I', prefix), (b'H1TX', 1, 2, 2, 4, 4, 2, 1))
        self.assertEqual(logical, 32+4*4*2*4)
        self.assertEqual(report['texture_storage'], dict(files=1, raw_bytes=logical, stored_bytes=len(packed)))

    def test_unchanged_rebuild_is_byte_identical(self):
        result = archive.pack(self.assets, self.output)
        self.assertTrue(result["original_data_matches"])
        self.assertTrue(result["original_index_matches"])
        self.assertEqual(result["changed_resource_ids"], [])
        self.assertEqual(archive.verify(self.assets, self.output)["result"], "byte-identical")

    def test_png_and_wav_edits_update_payloads_and_offsets(self):
        path = self.assets / "images/00001.png"
        with Image.open(path) as source:
            image = source.convert("RGBA")
        image.putpixel((0, 0), (100, 101, 102, 255))
        image.save(path)
        with wave.open(str(self.assets / "audio/00003.wav"), "wb") as output:
            output.setparams((1, 2, archive.SAMPLE_RATE, 6, "NONE", "not compressed"))
            output.writeframes(struct.pack("<hhhhhh", 10, 20, 30, 40, 50, 60))
        result = archive.pack(self.assets, self.output)
        self.assertEqual(result["changed_resource_ids"], [1, 3])
        index = list(archive.INDEX_RECORD.iter_unpack((self.output / "DataLibIndex.dat").read_bytes()))
        data = (self.output / "DataLib.dat").read_bytes()
        rebuilt, _ = decode_image(data[:index[0][2]])
        self.assertEqual(rebuilt.getpixel((0, 0)), (100, 101, 102, 255))
        self.assertEqual(index[1], (0x40002, index[0][2], 0))
        self.assertEqual(index[2][1], index[0][2])
        self.assertEqual(index[3][1], index[2][1] + index[2][2])
        self.assertEqual(data[index[3][1]:], b"SCRIPT\0\x01\x02\x03")

    def test_failed_import_preserves_existing_output_and_config(self):
        archive.pack(self.assets, self.output)
        before = (self.output / "DataLib.dat").read_bytes()
        (self.output / "LyxzConfigInf.txt").write_bytes(b"my-settings")
        archive.pack(self.assets, self.output)
        self.assertEqual((self.output / "LyxzConfigInf.txt").read_bytes(), b"my-settings")
        with Image.open(self.assets / "images/00001.png") as source:
            source.resize((7, 4)).save(self.assets / "images/00001.png")
        with self.assertRaisesRegex(ValueError, "grid"):
            archive.pack(self.assets, self.output)
        self.assertEqual((self.output / "DataLib.dat").read_bytes(), before)
        Image.new("RGBA", (8, 4), (20, 30, 40, 255)).save(self.assets / "images/00001.png")
        result = archive.pack(self.assets, self.output, resize_images=True)
        self.assertTrue(result["resized_images"])
        with Image.open(self.assets / "images/00001.png") as image:
            self.assertEqual(image.size, (8, 4))  # HD editable master was not overwritten.

    def test_native_resolution_texture_keeps_original_geometry(self):
        from mission_assets.textures import TEXTURE_HEADER
        path = self.assets / "images/00001.png"
        original = path.read_bytes()
        # Different physical x/y densities still retain the same 2-column logical grid.
        image = Image.new("RGBA", (6, 4))
        image.putdata([(x * 20, y * 30, x + y, 100 + x) for y in range(4) for x in range(6)])
        image.save(path)
        report = archive.pack(self.assets, self.output)
        self.assertEqual(report["native_texture_resource_ids"], [1])
        self.assertEqual(report["changed_resource_ids"], [1])
        self.assertTrue(report["original_data_matches"])
        data = (self.output / "textures/00001.h1tx").read_bytes()
        self.assertEqual(TEXTURE_HEADER.unpack_from(data), (b"H1TX", 1, 2, 2, 3, 4, 2, 1))
        self.assertEqual(data[32:32 + 3 * 4 * 4], image.crop((0, 0, 3, 4)).tobytes("raw", "BGRA"))
        self.assertEqual(data[32 + 3 * 4 * 4:], image.crop((3, 0, 6, 4)).tobytes("raw", "BGRA"))
        path.write_bytes(original)
        report = archive.pack(self.assets, self.output)
        self.assertEqual(report["native_texture_resource_ids"], [])
        self.assertFalse((self.output / "textures/00001.h1tx").exists())

    def test_manifest_path_cannot_escape_asset_tree(self):
        with self.assertRaisesRegex(ValueError, "escapes"):
            archive.asset_path(self.assets, "../outside")

    def test_hd_resize_keeps_frame_boundaries_separate(self):
        metadata = dict(width=2, height=1, tile_width=1, tile_height=1, bits_per_pixel=32)
        image = Image.new("RGBA", (8, 4), (255, 0, 0, 255))
        image.paste((0, 0, 255, 255), (4, 0, 8, 4))
        resized = archive.resize_logical_tiles(image, metadata)
        self.assertEqual(resized.getpixel((0, 0)), (255, 0, 0, 255))
        self.assertEqual(resized.getpixel((1, 0)), (0, 0, 255, 255))
        with self.assertRaisesRegex(ValueError, "uniform integer"):
            archive.resize_logical_tiles(image.resize((7, 4)), metadata)

    def test_hd_loading_restores_pillow_global_limit(self):
        previous = Image.MAX_IMAGE_PIXELS
        try:
            Image.MAX_IMAGE_PIXELS = 1
            image = archive.load_editable_png(self.assets / "images/00001.png", allow_hd=True)
            self.assertEqual(image.size, (4, 2))
            self.assertEqual(Image.MAX_IMAGE_PIXELS, 1)
        finally:
            Image.MAX_IMAGE_PIXELS = previous

    def create_profile(self):
        directory = self.root / "profile"
        directory.mkdir()
        Image.new("RGBA", (3, 4), (255, 0, 255, 255)).save(directory / "frame.png")
        manifest = json.loads((self.assets / "manifest.json").read_text())
        fingerprint = hashlib.sha256((self.assets / "manifest.json").read_bytes())
        for entry in manifest["entries"]:
            if entry["type"] == 1:
                fingerprint.update(hashlib.sha256((self.assets / entry["editable"]).read_bytes()).digest())
        profile = dict(format="h1-mission-texture-profile", version=1, complete=True,
                       source_sha256=fingerprint.hexdigest(), render=[2560, 1440],
                       resources=[dict(id=1, columns=2, rows=1, width=3, height=4,
                                       tiles=["frame.png", {"solid": [1, 2, 3, 4]}])])
        path = directory / "profile.json"
        path.write_text(json.dumps(profile), encoding="utf-8")
        return path, profile

    def test_per_frame_profile_streams_png_and_solid_tiles(self):
        from mission_assets.textures import TEXTURE_HEADER
        path, _ = self.create_profile()
        report = archive.pack(self.assets, self.output, profile_path=path)
        self.assertTrue(report["original_data_matches"])
        data = (self.output / "textures/00001.h1tx").read_bytes()
        self.assertEqual(TEXTURE_HEADER.unpack_from(data), (b"H1TX", 1, 2, 2, 3, 4, 2, 1))
        self.assertEqual(data[32:80], bytes([255, 0, 255, 255]) * 12)
        self.assertEqual(data[80:], bytes([3, 2, 1, 4]) * 12)
        self.assertEqual(archive.verify(self.assets, self.output)["native_texture_resource_ids"], [1])
        archive.pack(self.assets, self.output)
        self.assertFalse((self.output / "textures/00001.h1tx").exists())

    def test_profile_packages_ground_material_and_legacy_rebuild_removes_it(self):
        path, _ = self.create_profile()
        directory = path.parent / 'ground-detail'
        directory.mkdir()
        metadata = dict(format='h1-seedvr-ground-detail', version=1, width=2, height=1,
                        logical_size=[360, 192], detail_png='grass-detail.png')
        (directory / 'material.json').write_text(json.dumps(metadata), encoding='utf-8')
        Image.frombytes('I;16', (2, 1), struct.pack('<2H', 32768, 33024)).save(directory / 'grass-detail.png')
        report = archive.pack(self.assets, self.output, profile_path=path)
        material = self.output / 'terrain/grass-detail.h1td'
        self.assertEqual(struct.unpack('<2h', material.read_bytes()[28:]), (0, 256))
        self.assertEqual(report['ground_detail']['logical_size'], [360, 192])
        self.assertTrue(report['original_data_matches'])
        archive.pack(self.assets, self.output)
        self.assertFalse(material.exists())

    def test_profile_rejects_source_drift_and_path_escape(self):
        path, profile = self.create_profile()
        profile["source_sha256"] = "invalid"
        path.write_text(json.dumps(profile))
        with self.assertRaisesRegex(ValueError, "different source"):
            archive.pack(self.assets, self.output, profile_path=path)
        fingerprint = hashlib.sha256((self.assets / "manifest.json").read_bytes())
        fingerprint.update(hashlib.sha256((self.assets / "images/00001.png").read_bytes()).digest())
        profile["source_sha256"] = fingerprint.hexdigest()
        profile["resources"][0]["tiles"][0] = "../outside.png"
        path.write_text(json.dumps(profile))
        with self.assertRaisesRegex(ValueError, "escapes"):
            archive.pack(self.assets, self.output, profile_path=path)

    def test_large_2k_profile_streams_without_materializing_atlas(self):
        from mission_assets.textures import write_profile_texture
        class CounterOutput:
            def __init__(self): self.bytes = 0
            def write(self, value): self.bytes += len(value)
        output = CounterOutput()
        metadata = dict(width=5100, height=2400, tile_width=300, tile_height=300)
        resource = dict(columns=17, rows=8, width=1600, height=1588,
                        tiles=[{"solid": [0, 0, 0, 0]}] * 136)
        write_profile_texture(output, resource, metadata, self.root)
        self.assertEqual(output.bytes, 32 + 1600 * 1588 * 4 * 136)

    def test_profile_edit_keeps_shared_frames_independent(self):
        from mission_assets.textures import edit_profile_frame
        path, profile = self.create_profile()
        profile["resources"][0]["tiles"][1] = "frame.png"
        path.write_text(json.dumps(profile))
        original = (path.parent / "frame.png").read_bytes()
        edited = edit_profile_frame(path, 1, 0)
        Image.new("RGBA", (3, 4), (10, 20, 30, 255)).save(edited)
        self.assertEqual((path.parent / "frame.png").read_bytes(), original)
        modified = json.loads(path.read_text())
        self.assertNotEqual(modified["resources"][0]["tiles"][0], modified["resources"][0]["tiles"][1])
        archive.pack(self.assets, self.output, profile_path=path)
        data = (self.output / "textures/00001.h1tx").read_bytes()
        self.assertEqual(data[32:80], bytes([30, 20, 10, 255]) * 12)
        self.assertEqual(data[80:], bytes([255, 0, 255, 255]) * 12)

    def test_partial_profile_keeps_unedited_source_frame_colors_and_alpha(self):
        path, profile = self.create_profile()
        profile["resources"][0]["tiles"][1] = {"original_frame": 1}
        path.write_text(json.dumps(profile), encoding="utf-8")
        archive.pack(self.assets, self.output, profile_path=path)
        data = (self.output / "textures/00001.h1tx").read_bytes()
        self.assertEqual(data[32:80], bytes([255, 0, 255, 255]) * 12)
        self.assertEqual(data[80:], bytes([10, 11, 12, 255]) * 12)

    def test_original_fallback_can_be_isolated_for_later_editing(self):
        from mission_assets.textures import edit_profile_frame
        path, profile = self.create_profile()
        profile["resources"][0]["tiles"][1] = {"original_frame": 1}
        path.write_text(json.dumps(profile), encoding="utf-8")
        edited = edit_profile_frame(path, 1, 1, assets=self.assets)
        with Image.open(edited) as image:
            self.assertEqual(image.size, (3, 4))
            self.assertEqual(image.getpixel((0, 0)), (12, 11, 10, 255))
        self.assertIsInstance(json.loads(path.read_text())["resources"][0]["tiles"][1], str)

    def test_invalid_source_fallback_cannot_replace_an_existing_archive(self):
        archive.pack(self.assets, self.output)
        before = (self.output / "DataLib.dat").read_bytes()
        path, profile = self.create_profile()
        profile["resources"][0]["tiles"][1] = {"original_frame": 2}
        path.write_text(json.dumps(profile), encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "Invalid original frame"):
            archive.pack(self.assets, self.output, profile_path=path)
        self.assertEqual((self.output / "DataLib.dat").read_bytes(), before)

if __name__ == "__main__":
    unittest.main()
