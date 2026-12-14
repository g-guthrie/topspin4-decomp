import csv
import os
import shutil
import subprocess
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class SymbolMapTests(unittest.TestCase):
    def test_reviewed_symbols_are_unique_and_well_formed(self):
        with (ROOT / "config" / "symbols.csv").open(newline="") as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual(len(rows), 93)
        identities = {(row["module"], row["address"]) for row in rows}
        self.assertEqual(len(identities), len(rows))
        for row in rows:
            self.assertEqual(row["module"], "Swing_DLL.xex")
            self.assertRegex(row["address"], r"^[0-9a-f]{8}$")
            self.assertIn(row["confidence"], {"high", "medium"})
            self.assertTrue(row["name"])
            self.assertTrue(row["evidence"])

    def test_reconstructed_source_has_valid_c_syntax(self):
        compiler = shutil.which("cc")
        if compiler is None:
            self.skipTest("no C compiler available")
        command = [
            compiler,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            # Matching sources intentionally declare callees without
            # prototypes (MSVC accepts them); Apple clang warns about
            # that even in C11. GCC ignores the unknown option.
            "-Wno-deprecated-non-prototype",
            "-fsyntax-only",
        ]
        sources = sorted((ROOT / "src" / "xbox360").glob("*.c"))

        def check(source):
            result = subprocess.run(
                [*command, str(source)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True
            )
            return source, result.returncode, result.stdout

        # Every source is compiled (in parallel); all failures are reported, not only the first.
        with ThreadPoolExecutor(max_workers=min(4, os.cpu_count() or 1)) as pool:
            failures = [(s, out) for s, code, out in pool.map(check, sources) if code != 0]
        if failures:
            self.fail(
                f"{len(failures)} of {len(sources)} sources fail the host syntax check:\n"
                + "\n".join(f"--- {s.relative_to(ROOT)}\n{out}" for s, out in failures)
            )


if __name__ == "__main__":
    unittest.main()
