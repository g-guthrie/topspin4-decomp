"""Host behavior checks independent of Xbox object matching."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


class SwingSmallTests(unittest.TestCase):
    @unittest.skipUnless(shutil.which("cc"), "needs a C compiler")
    def test_field_writes_and_header_lengths(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / "check"
            for name in ("bytes_after_header", "render_state_dirty_pairs", "render_state_target_masks",
                         "render_state_scaled_half", "render_state_blend", "record_init_4c",
                         "contact_callbacks", "vmx_slots", "vmx_geometry", "vector_copy",
                         "read_resource"):
                with self.subTest(name=name):
                    src = Path(__file__).parent / "c" / (name + ".c")
                    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                                    str(src), "-o", str(exe)], check=True)
                    subprocess.run([str(exe)], check=True)

    @unittest.skipUnless(shutil.which("c++"), "needs a C++ compiler")
    def test_scaled_virtual_calls(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / "check"
            src = Path(__file__).parent / "c" / "vmx_scaled_dispatch.cpp"
            subprocess.run(["c++", "-std=c++11", "-O2", "-Wall", "-Wextra", "-Werror",
                            str(src), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
