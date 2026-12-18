"""Build and run the portable reference models in ref/gameplay with the host compiler."""

import json
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REF = ROOT / "ref" / "gameplay"
MODELS = {
    "rules": ["rules.c", "test_rules.c"],
    "movement": ["movement.c", "ai_driver.c", "player.c", "test_movement.c"],
    "swing": ["stats.c", "swing_window.c", "clip_fit.c", "test_swing.c"],
    "player": ["player.c", "test_player.c"],
    "ball": ["ball.c", "test_ball.c"],
    "shot_select": ["shot_select.c", "test_shot_select.c"],
    "shot_eval": ["shot_eval.c", "timing.c", "aim.c", "ball.c", "test_shot_eval.c"],
    "player_update": ["shot_select.c", "test_player_update.c"],
    "request_step": ["test_request_step.c"],
    "running_swing": ["shot_select.c", "test_running_swing.c"],
    "locomotion": ["locomotion.c", "test_locomotion.c"],
    "anim_select": ["anim_select.c", "test_anim_select.c"],
    "swing_category": ["swing_category.c", "test_swing_category.c"],
    "aim": ["aim.c", "test_aim.c"],
    "timing_fatigue": ["timing.c", "fatigue.c", "test_timing_fatigue.c"],
    "responsiveness": ["responsiveness.c", "test_responsiveness.c"],
}


class GameplayReferenceTests(unittest.TestCase):
    def test_serve_animation_curves_match_recovered_lookup(self):
        compiler = shutil.which("cc")
        if not compiler:
            self.skipTest("no C compiler available")
        text = (ROOT / "data/gameplay/input_map.yaml").read_text()
        records = re.findall(r"serve_animation: ([0-9a-f]{8})\s+keys_x0_x1_y0_y1: (\[.*\])", text)
        self.assertEqual(len(records), 15)
        rows = []
        for animation, encoded in records:
            keys = json.loads(encoded)
            self.assertEqual(len(keys), 6)
            self.assertTrue(all(len(key) == 4 for key in keys))
            rows.append(animation + " " + " ".join(str(x) for key in keys for x in key))
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / "serve_curves"
            subprocess.run([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-O2",
                            str(REF / "shot_select.c"), str(REF / "test_serve_curves.c"),
                            "-lm", "-o", str(binary)], check=True)
            subprocess.run([str(binary)], input="\n".join(rows), text=True, check=True)

    def test_reference_models_build_and_pass_their_self_tests(self):
        compiler = shutil.which("cc")
        if compiler is None:
            self.skipTest("no C compiler available")
        with tempfile.TemporaryDirectory() as directory:
            for name, sources in MODELS.items():
                with self.subTest(model=name):
                    binary = Path(directory) / name
                    subprocess.run(
                        [compiler, "-std=c11", "-Wall", "-Wextra", "-Werror",
                         *[str(REF / source) for source in sources], "-lm", "-o", str(binary)],
                        check=True,
                    )
                    args = [str(binary)]
                    if name == "shot_select":
                        args.append(str(ROOT / "data/gameplay/shot_tree.tree"))
                    subprocess.run(args, check=True, capture_output=True)


if __name__ == "__main__":
    unittest.main()
