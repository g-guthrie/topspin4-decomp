"""Check Loader and launcher inventories against their separate reports."""

import json
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config" / "54540859"


class ModuleChecks:
    def setUp(self):
        cfg = CONFIG / self.directory
        self.units = json.loads((cfg / "units.json").read_text())["units"]
        self.splits = (cfg / "splits.txt").read_text()
        self.seed = (cfg / "symbols.seed.txt").read_text()
        self.summary = json.loads((cfg / "match.json").read_text())

    def test_every_unit_has_a_source_split_and_seed_names(self):
        # Index once instead of searching the whole files per unit and per name:
        # a split header is a full line "<source>:" followed by a newline, and a seed
        # name is the text before " = .text:0x" at the start of a line.
        split_headers = set(self.splits.split("\n")[:-1])
        seed_names = set(re.findall(r"(?m)^(.*?) = \.text:0x", self.seed))
        for unit in self.units:
            with self.subTest(source=unit["source"]):
                self.assertEqual(Path(unit["source"]).parent, Path("src") / self.directory)
                self.assertTrue((ROOT / unit["source"]).is_file())
                self.assertIn(f"{unit['source']}:", split_headers)
                missing = [name for name in unit["symbols"] if name not in seed_names]
                self.assertEqual(missing, [], "names missing from symbols.seed.txt")

    def test_summary_agrees_with_the_unit_table(self):
        symbols = {n: s for u in self.units for n, s in u["symbols"].items()}
        self.assertEqual(len(symbols), sum(len(u["symbols"]) for u in self.units))
        self.assertEqual(self.summary["module"], self.module)
        target = json.loads((ROOT / "config/target.json").read_text())
        expected = (target["executable_sha256"] if self.module == "default.xex"
                    else target["modules"][self.module])
        self.assertEqual(self.summary["module_sha256"], expected)
        self.assertEqual(self.summary["matched_functions"], len(symbols))
        self.assertEqual(self.summary["matched_code_bytes"], sum(symbols.values()))
        total = self.summary["module_total_code_bytes"]
        self.assertAlmostEqual(
            self.summary["module_matched_code_percent"],
            round(100.0 * sum(symbols.values()) / total, 8),
        )


class LauncherTargetTests(ModuleChecks, unittest.TestCase):
    directory = "default"
    module = "default.xex"


class LoaderTargetTests(ModuleChecks, unittest.TestCase):
    directory = "loader"
    module = "Loader_DLL.xex"

    @unittest.skipUnless(shutil.which("cc"), "needs a C compiler")
    def test_strided_xy_transform(self):
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "transform"
            subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                            str(ROOT / "tests/c/transform_xy.c"), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def test_loader_bootstrap_seed_is_present(self):
        self.assertIn("text_metadata_83517E14 = .text:0x83517E14;", self.seed)


if __name__ == "__main__":
    unittest.main()
