"""Check lookup order and isolation without a retail image."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import fn_asm  # noqa: E402


class LookupTests(unittest.TestCase):
    def test_order_and_snapshot(self):
        with tempfile.TemporaryDirectory() as tmp, patch.object(fn_asm, "SPLIT", Path(tmp)):
            units = ["named.obj", "auto_03_00001000_text.obj", "auto_03_00002000_text.obj",
                     "auto_03_00001800_text.obj", "auto_03_00001900_data.obj"]
            config = {"units": [{"name": name, "code_size": 4, "object": "/old/split/" + name}
                                for name in units]}
            (Path(tmp) / "config.json").write_text(json.dumps(config))
            fn_asm.split_units.cache_clear()
            self.addCleanup(fn_asm.split_units.cache_clear)
            calls = []

            class Object:
                def __init__(self, path):
                    self.path = path

                def function(self, name, size):
                    calls.append(self.path.name)
                    if name == "absent" or (name == "fallback" and self.path.name != "named.obj"):
                        raise KeyError(name)
                    return bytes(size), []

            with patch.object(fn_asm, "coff", Object), patch.object(
                    fn_asm, "load_symbols", side_effect=AssertionError("reloaded symbols")):
                lookup = fn_asm.function_lookup([(n, ".text", 0x1900, 4)
                                                 for n in ("f", "fallback", "absent")])
                self.assertEqual(lookup("f"), (Path(tmp) / units[3], 0x1900, bytes(4), []))
                lookup("f")
                self.assertEqual(calls, [units[3]])
                calls.clear()
                self.assertEqual(lookup("fallback")[0], Path(tmp) / units[0])
                self.assertEqual(calls, [units[3], units[1], units[0]])
                with self.assertRaisesRegex(SystemExit, "not found in split objects"):
                    lookup("absent")
                with self.assertRaisesRegex(SystemExit, "unknown symbol"):
                    lookup("unknown")
                newer = fn_asm.function_lookup([("f", ".text", 0x2000, 8)])
                self.assertEqual(newer("f"), (Path(tmp) / units[2], 0x2000, bytes(8), []))
