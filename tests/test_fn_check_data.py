"""Symbol merging in the data relocation check."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from fn_check import target_data_size


class TargetDataSize(unittest.TestCase):
    def test_unsized_seed_does_not_hide_definition(self):
        seed = ("constant", ".rdata", 0x100, None)
        full = ("constant", ".rdata", 0x100, 4)
        for rows in ([seed, full], [full, seed], [full, full]):
            self.assertEqual(target_data_size("constant", rows), 4)

    def test_conflicts_and_missing_sizes_fail_closed(self):
        full = ("constant", ".rdata", 0x100, 4)
        for other in [("constant", ".data", 0x100, 4),
                      ("constant", ".rdata", 0x104, None),
                      ("constant", ".rdata", 0x100, 8)]:
            self.assertIsNone(target_data_size("constant", [full, other]))
        self.assertIsNone(target_data_size("constant", [("constant", ".rdata", 0x100, None)]))
