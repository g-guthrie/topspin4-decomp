from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import check_batch  # noqa: E402


class BatchTests(unittest.TestCase):
    def test_selects_requested_sources_once_in_order(self):
        a, b, c = ({"source": name} for name in ("a.c", "b.cpp", "c.c"))
        self.assertEqual(check_batch.select_units(["c.c", "a.c", "c.c"], [a, b, c]), [c, a])

    def test_unknown_source_does_not_silently_reduce_scope(self):
        with self.assertRaisesRegex(SystemExit, "missing.c"):
            check_batch.select_units(["a.c", "missing.c"], [{"source": "a.c"}])
