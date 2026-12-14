import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(TOOLS))
import validate_link_status as validate


class LinkInventoryTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        cfg = root / "config"
        (cfg / "54540859").mkdir(parents=True)
        self.status = cfg / "link-status.json"
        self.probe = {
            "snapshot": True, "input_source_objects": 1,
            "input_matching_functions": 2, "input_matching_code_bytes": 12,
            "map_matching_public_functions": 1, "map_matching_static_functions": 1,
        }
        self.units = [
            {"source": "a.c", "symbols": {"one": 4, "two": 8}},
            {"source": "b.c", "symbols": {"three": 12}},
        ]
        (cfg / "progress.json").write_text(json.dumps({"matching_functions": 3, "matching_bytes": 24}))
        (cfg / "54540859/objects.json").write_text(json.dumps({"swing": {"objects": {"a.c": {}, "b.c": {}}}}))
        for target, value in (("ROOT", root), ("MATCHING_UNITS", self.units[:1]),
                              ("all_units", lambda units: [*units, self.units[1]])):
            p = patch.object(validate, target, value)
            p.start()
            self.addCleanup(p.stop)

    def check(self):
        self.status.write_text(json.dumps({
            "input_sources": ["a.c"], "input_matching_functions": 2,
            "input_matching_code_bytes": 12, "forced_all_units_probe": self.probe,
        }))
        return validate.main()

    def test_both_routes_and_static_functions(self):
        self.assertEqual(self.check(), 0)

    def test_partial_snapshot_cannot_pass_as_current(self):
        self.probe["snapshot"] = False
        with self.assertRaisesRegex(SystemExit, "input_source_objects"):
            self.check()

    def test_missing_static_function(self):
        self.probe["map_matching_static_functions"] = 0
        with self.assertRaisesRegex(SystemExit, "public and static"):
            self.check()

    def test_unknown_source(self):
        self.units[1]["source"] = "missing.c"
        with self.assertRaisesRegex(SystemExit, "objects.json"):
            self.check()


class PublishedInventoryTests(unittest.TestCase):
    def test_equal_totals_cannot_conceal_a_different_function(self):
        from validate_decomp_dev_report import check_inventory
        matches = [{"symbol": "a", "source": "a.c", "matched_code_bytes": 12}]
        unit = {"name": "Swing_DLL/a.c", "functions": [{"name": "a", "size": "12"}]}
        check_inventory(matches, [unit])
        with self.assertRaisesRegex(SystemExit, "duplicate"):
            check_inventory(matches * 2, [unit])
        with self.assertRaisesRegex(SystemExit, "missing report symbol"):
            check_inventory(matches, [])
        for change in ({"symbol": "b"}, {"source": "other.c"}, {"matched_code_bytes": 8}):
            with self.subTest(change=change), self.assertRaisesRegex(SystemExit, "unexpected symbol"):
                check_inventory([{**matches[0], **change}], [unit])
