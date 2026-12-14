"""The Loader report must show the claimed bytes in the claimed source."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from loader_matching import check_units  # noqa: E402


class LoaderReportTests(unittest.TestCase):
    def setUp(self):
        self.units = [{"source": "sample.c", "symbols": {"sample": 12}}]
        self.entry = {
            "metadata": {"source_path": "sample.c"},
            "functions": [{"name": "sample", "size": "12", "fuzzy_match_percent": 100.0}],
        }
        self.report = {"units": [self.entry], "measures": {"matched_functions": 1, "matched_code": "12"}}

    def test_only_exact_result_in_the_right_source_counts(self):
        self.assertEqual(check_units(self.report, self.units), [])
        self.entry["metadata"]["source_path"] = "unrelated.c"
        self.assertIn("sample: missing from the report", check_units(self.report, self.units))
        self.entry["metadata"]["source_path"] = "sample.c"
        self.entry["functions"][0]["fuzzy_match_percent"] = 99.75
        self.assertIn("sample: 99.75%", check_units(self.report, self.units))

    def test_duplicate_result_and_inconsistent_totals_are_rejected(self):
        self.report["units"].append(self.entry)
        self.assertIn("sample.c: duplicate result for sample", check_units(self.report, self.units))
        self.report["units"].pop()
        for field, bad in (("matched_code", "8"), ("matched_functions", 0)):
            original = self.report["measures"][field]
            self.report["measures"][field] = bad
            self.assertTrue(check_units(self.report, self.units))
            self.report["measures"][field] = original
