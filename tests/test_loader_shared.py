"""Synthetic COFF alignment cases for the separate Loader body check."""
from pathlib import Path
import sys
import struct
import tempfile
import unittest
from unittest.mock import Mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from check_loader_shared import Image, bind_float_literals, split_piece  # noqa: E402


def object_with(tail, relocs=()):
    symbol = dict(name="sample", section=1, storage=2, type=0x20, value=0)
    return dict(symbols={0: symbol}, sections=[dict(name=".text", data=b"body" + tail, rel=relocs)])


class LoaderSharedTests(unittest.TestCase):
    def test_float_literal_requires_matching_image_data_and_relocation(self):
        sym = dict(name="__real@3f800000", section=1, value=0)
        sec = dict(name=".rdata", data=bytes.fromhex("3f800000"), rel=[])
        obj = dict(symbols={3: sym}, sections=[sec])
        image = Mock()
        image.words.return_value = (0x3f800000,)
        site = dict(offset=12, kind="REFHI", symbol_va=0x830009e0, addends=[0])
        names = {}
        refs = [(12, 3, 16), (12, 0, 18)]
        bind_float_literals(obj, refs, [site], names, image)
        image.words.assert_called_once_with(0x830009e0, 4)
        self.assertEqual(names, {"__real@3f800000": 0x830009e0})
        for change in (dict(offset=16), dict(addends=[4]), dict(symbol_va=0x830009ec)):
            with self.subTest(change=change), self.assertRaises(ValueError):
                bind_float_literals(obj, refs, [dict(site, **change)], names, image)
        for change in (dict(data=bytes.fromhex("3f000000")), dict(name=".data"),
                       dict(rel=[(0, 1, 2)])):
            with self.subTest(change=change), self.assertRaises(ValueError):
                other = dict(obj, sections=[dict(sec, **change)])
                bind_float_literals(other, refs, [site], {}, image)
        image.words.return_value = (0x3f000000,)
        with self.assertRaises(ValueError):
            bind_float_literals(obj, refs, [site], {}, image)

    def test_double_literal_checks_both_words_and_symbol_width(self):
        data = struct.pack(">d", -0.75)
        symbol = dict(name="__real@" + data.hex(), section=1, value=0)
        section = dict(name=".rdata", data=data, rel=[])
        obj = dict(symbols={3: symbol}, sections=[section])
        image = Mock()
        image.words.return_value = (0xbfe80000, 0)
        sites = [dict(offset=8, kind="REFHI", symbol_va=0x83001000, addends=[0])]
        refs = [(8, 3, 16), (8, 0, 18)]
        bind_float_literals(obj, refs, sites, {}, image)
        image.words.assert_called_once_with(0x83001000, 8)
        image.words.return_value = (0xbfe80000, 1)
        with self.assertRaises(ValueError):
            bind_float_literals(obj, refs, sites, {}, image)
        image.words.return_value = (0xbfe80000,)
        section["data"] = data[:4]
        with self.assertRaises(ValueError):
            bind_float_literals(obj, refs, sites, {}, image)

    def test_flat_launcher_maps_the_rva_instead_of_the_disk_offset(self):
        image = bytearray(0x304)
        struct.pack_into("<I", image, 0x3c, 0x40)
        struct.pack_into("<H", image, 0x46, 1)
        struct.pack_into("<H", image, 0x54, 0xe0)
        struct.pack_into("<I", image, 0x40 + 24 + 28, 0x82000000)
        struct.pack_into("<8sIIII", image, 0x40 + 24 + 0xe0, b".text", 4, 0x300, 4, 0x200)
        struct.pack_into(">I", image, 0x200, 1)
        struct.pack_into(">I", image, 0x300, 2)
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "sample"
            path.write_bytes(image)
            self.assertEqual(Image(path).words(0x82000300, 4), (1,))
            self.assertEqual(Image(path, flat=True).words(0x82000300, 4), (2,))

    def test_retail_and_split_must_both_have_zero_padding(self):
        image = Mock()
        image.words.return_value = (0,)
        piece, padded = split_piece(object_with(bytes(4)), "sample", 4, 0x1000, image)
        self.assertEqual(piece, (b"body", 0, []))
        self.assertTrue(padded)
        image.words.assert_called_once_with(0x1004, 4)
        with self.assertRaisesRegex(ValueError, "alignment data"):
            split_piece(object_with(b"code"), "sample", 4, 0x1000, image)
        image.words.return_value = (1,)
        with self.assertRaisesRegex(ValueError, "alignment data"):
            split_piece(object_with(bytes(4)), "sample", 4, 0x1000, image)

    def test_invalid_boundaries_and_relocations_fail(self):
        image = Mock()
        image.words.return_value = (0,)
        with self.assertRaisesRegex(ValueError, "relocation in alignment"):
            split_piece(object_with(bytes(4), [(4, 0, 2)]), "sample", 4, 0x1000, image)
        for address, length in [(0x1004, 4), (0x1000, 8)]:
            with self.assertRaisesRegex(ValueError, "boundary"):
                split_piece(object_with(bytes(length)), "sample", 4, address, image)
