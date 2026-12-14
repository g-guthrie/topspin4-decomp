"""Synthetic COFF alignment cases for the separate Loader body check."""
from pathlib import Path
import sys
import struct
import tempfile
import unittest
from unittest.mock import Mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from check_loader_shared import Image, split_piece  # noqa: E402


def object_with(tail, relocs=()):
    symbol = dict(name="sample", section=1, storage=2, type=0x20, value=0)
    return dict(symbols={0: symbol}, sections=[dict(name=".text", data=b"body" + tail, rel=relocs)])


class LoaderSharedTests(unittest.TestCase):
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
