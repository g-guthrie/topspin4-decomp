"""Synthetic tests for the pre-build gates (no project compiler, no game data):
tools/rename_gate.py, tools/header_guard.py, tools/ltcg_precheck.py, tools/prebuild_gate.py,
the seed handling of tools/integrate_match.py and the scratch removal of tools/fn_check_ltcg.py."""

import json
import shutil
import sys
import tempfile
import unittest
from collections import namedtuple
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import fn_check_ltcg  # noqa: E402
import header_guard as H  # noqa: E402
import integrate_match  # noqa: E402
import ltcg_precheck as P  # noqa: E402
import prebuild_gate as G  # noqa: E402
import rename_gate as R  # noqa: E402
from xcoff import Coff, Reloc, Section, Symbol  # noqa: E402

SYMBOLS = """\
ts4_caller = .text:0x88001000; // type:function size:0x20
fn_88001800 = .text:0x88001800; // type:function size:0x10
fn_88002000 = .text:0x88002000; // type:function size:0x28
_blkmov = .text:0x88003000; // type:function size:0x28
lbl_88100000 = .rdata:0x88100000; // type:object size:0x4
"""
SEED = """\
# seed
ts4_caller = .text:0x88001000; // type:function size:0x20
"""


class RenameGateTest(unittest.TestCase):
    def test_parse_renames(self):
        out = "MATCH a vs fn_1 @ 88001000 size 0x20 (ltcg)\n  POOL x\nRENAME fn_88002000 -> _blkmov\n" \
              "RENAME lbl_88100000 -> ??_7Foo@@6B@\n"
        self.assertEqual(R.parse_renames(out), {"fn_88002000": "_blkmov", "lbl_88100000": "??_7Foo@@6B@"})
        self.assertEqual(R.parse_renames("  STALE fn_1 is x now\nMATCH"), {})

    def test_check_command_follows_the_route(self):
        plain = R.check_command({"source": "src/xbox360/a.c", "flags": ["/GS-"],
                                 "functions": {"ts4_a": "0x88001000"}})
        self.assertEqual(plain[1:], ["tools/fn_check.py", "src/xbox360/a.c", "ts4_a=0x88001000",
                                     "--flags", "/GS-"])
        ltcg = R.check_command({"source": "src/xbox360/b.c", "route": "ltcg", "flags": ["/Oc"],
                                "context": ["flags(/Ob1):src/xbox360/c.c"], "include": ["ts4_x"],
                                "no_include": True, "functions": {"ts4_b": "0x88002000"}})
        self.assertEqual(ltcg[1:], ["tools/fn_check_ltcg.py", "src/xbox360/b.c", "ts4_b=0x88002000",
                                    "--quiet", "--context", "flags(/Ob1):src/xbox360/c.c",
                                    "--include", "ts4_x", "--no-include", "--flags", "/Oc"])
        self.assertIsNone(R.check_command({"source": "x.c", "route": "equiv", "functions": {}}))

    def cover(self, printed, renames=None, functions=None, symbols=SYMBOLS, seed=SEED):
        return R.uncovered(printed, renames or {}, functions or {}, R.read_names(symbols),
                           R.read_names(seed))

    def test_rename_in_spec_is_covered(self):
        self.assertEqual(self.cover({"fn_88002000": "ts4_copy"}, {"fn_88002000": "ts4_copy"}), [])

    def test_rename_missing_from_spec_is_rejected(self):
        problems = self.cover({"fn_88002000": "ts4_copy"})
        self.assertEqual(len(problems), 1)
        self.assertIn('"fn_88002000": "ts4_copy"', problems[0])

    def test_spec_renaming_to_another_name_is_rejected(self):
        problems = self.cover({"fn_88002000": "ts4_copy"}, {"fn_88002000": "ts4_other"})
        self.assertIn("ts4_other", problems[0])

    def test_function_of_the_batch_covers_its_placeholder(self):
        self.assertEqual(self.cover({"fn_88002000": "ts4_copy"}, functions={0x88002000: {"ts4_copy"}}), [])
        self.assertTrue(self.cover({"fn_88002000": "ts4_copy"}, functions={0x88002004: {"ts4_copy"}}))

    def test_applied_rename_needs_the_seed_too(self):
        # b247: `_blkmov` was in symbols.txt and not in the seed, and a stale split still
        # printed the RENAME.
        problems = self.cover({"fn_88003000": "_blkmov"})
        self.assertEqual(len(problems), 1)
        self.assertIn("not in symbols.seed.txt", problems[0])
        seed = SEED + "_blkmov = .text:0x88003000; // type:function size:0x28\n"
        self.assertEqual(self.cover({"fn_88003000": "_blkmov"}, seed=seed), [])

    def specs(self, tmp, *specs):
        paths = []
        for index, spec in enumerate(specs):
            path = Path(tmp) / f"s{index}.json"
            path.write_text(json.dumps(spec))
            paths.append(path)
        return paths

    def test_check_specs_rejects_uncovered_rename_and_failed_check(self):
        outputs = {
            "src/xbox360/a.c": (0, "MATCH ts4_a vs fn_88001000\nRENAME fn_88002000 -> ts4_copy\n"),
            "src/xbox360/b.c": (1, "FAIL ts4_b vs fn_88001100: 2 differing instruction(s)\n"),
            "src/xbox360/c.c": (0, "MATCH ts4_c\n"),
        }
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.specs(
                tmp,
                {"source": "src/xbox360/a.c", "functions": {"ts4_a": "0x88001000"}, "renames": {}},
                {"source": "src/xbox360/b.c", "functions": {"ts4_b": "0x88001100"}, "renames": {}},
                {"source": "src/xbox360/c.c", "functions": {"ts4_c": "0x88001200"}, "renames": {}},
                {"source": "src/xbox360/e.c", "route": "equiv", "functions": {"ts4_e": "0x88001300"}})
            paths.append(Path(tmp) / "missing.json")
            lines = []
            failures = R.check_specs(paths, runner=lambda cmd: outputs[cmd[2]], symbols_text=SYMBOLS,
                                     seed_text=SEED, out=lines.append)
        self.assertEqual(len(failures), 3)  # all three reported, not only the first
        self.assertTrue(any("missing.json" in f and "unreadable" in f for f in failures))
        self.assertTrue(any("s0.json" in f and "RENAME fn_88002000 -> ts4_copy" in f for f in failures))
        self.assertTrue(any("s1.json" in f and "check exits 1" in f for f in failures))
        self.assertTrue(any(l.startswith("ok") and "s2.json" in l for l in lines))
        self.assertTrue(any(l.startswith("skip") and "s3.json" in l for l in lines))

    def test_check_specs_accepts_rename_carried_by_another_spec_of_the_run(self):
        output = (0, "MATCH\nRENAME fn_88002000 -> ts4_copy\n")
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.specs(
                tmp,
                {"source": "src/xbox360/a.c", "functions": {"ts4_a": "0x88001000"}, "renames": {}},
                {"source": "src/xbox360/d.c", "functions": {"ts4_copy": "0x88002000"},
                 "renames": {"fn_88002000": "ts4_copy"}})
            self.assertEqual(R.check_specs(paths, runner=lambda cmd: output, symbols_text=SYMBOLS,
                                           seed_text=SEED, out=lambda *_: None), [])

    def test_placeholder_aliases_make_fix_refs_output_resolvable(self):
        # b251: fix_refs.py made the source call ts4_caller/_blkmov by name while the last
        # build's split still names those relocations fn_88001000/fn_88003000. With both
        # names at one address in the symbols the check tools read, that is one target.
        aliases = R.placeholder_aliases(SYMBOLS + "ts4_table = .rdata:0x88100010; // type:object size:0x8\n"
                                        "jumptable_88004000 = .text:0x88004000; // type:object size:0x10\n")
        self.assertEqual(aliases, ["fn_88001000 = .text:0x88001000; // type:function size:0x20",
                                   "fn_88003000 = .text:0x88003000; // type:function size:0x28",
                                   "lbl_88100010 = .rdata:0x88100010; // type:object size:0x8"])
        # No alias for a placeholder that exists, so an unnamed callee still prints RENAME.
        self.assertFalse(any(a.startswith("fn_88002000") for a in aliases))

    def test_merged_symbols_order(self):
        build = "fn_88001000 = .text:0x88001000; // type:function size:0x20\n"
        lines = R.merged_symbols(SYMBOLS, build).splitlines()
        named = {}
        for line in lines:  # the check tools keep the last name of an address
            match = R.SYMBOL.match(line)
            named[int(match.group(3), 16)] = match.group(1)
        self.assertEqual(named[0x88001000], "fn_88001000")   # the split's own name of the function
        self.assertEqual(named[0x88003000], "_blkmov")
        names = R.read_names("\n".join(lines))
        self.assertEqual(names["ts4_caller"], names["fn_88001000"])
        self.assertEqual(names["_blkmov"], names["fn_88003000"])
        self.assertNotIn("ts4_copy", names)
        self.assertEqual(R.merged_symbols(SYMBOLS, None).count("ts4_caller ="), 1)

    def test_matching_view(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "build" / "split" / "obj").mkdir(parents=True)
            (root / "build" / "analysis").mkdir()
            (root / "build" / "analysis" / "symbols.txt").write_text(
                "fn_88001000 = .text:0x88001000; // type:function size:0x20\n")
            (root / "symbols.txt").write_text(SYMBOLS)
            for start in ({"TS4_MATCHING_DIR": str(root / "build")}, {}):
                environ = dict(start)
                with mock.patch.object(R, "SYMBOLS", root / "symbols.txt"), \
                        mock.patch.object(R, "ROOT", root), R.matching_view(environ) as view:
                    self.assertEqual(environ["TS4_MATCHING_DIR"], str(view))
                    text = (view / "analysis" / "symbols.txt").read_text()
                    self.assertIn("fn_88003000 = .text:0x88003000;", text)
                    self.assertIn("_blkmov = .text:0x88003000;", text)
                    if start:
                        self.assertTrue((view / "split" / "obj").is_dir())
                        self.assertTrue(text.rstrip().endswith("fn_88001000 = .text:0x88001000; // type:function size:0x20"))
                self.assertEqual(environ, start)
                self.assertFalse(view.exists())

    def test_default_runner_checks_inside_the_view(self):
        seen = []

        def fake(cmd):
            seen.append(R.os.environ.get("TS4_MATCHING_DIR"))
            return 0, "MATCH\n"
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(R, "run_check", fake), \
                mock.patch.dict(R.os.environ, {"TS4_MATCHING_DIR": tmp}):
            (Path(tmp) / "split").mkdir()
            (Path(tmp) / "symbols.txt").write_text(SYMBOLS)
            paths = self.specs(tmp, {"source": "src/xbox360/a.c", "functions": {"ts4_a": "0x88001000"}})
            with mock.patch.object(R, "SYMBOLS", Path(tmp) / "symbols.txt"):
                self.assertEqual(R.check_specs(paths, symbols_text=SYMBOLS, seed_text=SEED, out=lambda *_: None), [])
            self.assertEqual(R.os.environ["TS4_MATCHING_DIR"], tmp)
        self.assertEqual(len(seen), 1)
        self.assertIn("renamegate-", seen[0])

    def test_seed_gaps(self):
        base = SYMBOLS.replace("_blkmov =", "fn_88003000 =")
        self.assertEqual(R.seed_gaps(base, SYMBOLS, SEED),
                         ["_blkmov (0x88003000) is in symbols.txt and not in symbols.seed.txt"])
        seed = SEED + "_blkmov = .text:0x88003000; // type:function size:0x28\n"
        self.assertEqual(R.seed_gaps(base, SYMBOLS, seed), [])
        moved = SEED + "_blkmov = .text:0x88003004; // type:function size:0x28\n"
        self.assertIn("0x88003004", R.seed_gaps(base, SYMBOLS, moved)[0])
        # Names the base already had are not this batch's problem; placeholders never are.
        self.assertEqual(R.seed_gaps(SYMBOLS, SYMBOLS, SEED), [])


class IntegrateSeedTest(unittest.TestCase):
    """integrate_match.py against a throw-away configuration."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        (root / "src").mkdir()
        (root / "src" / "a.c").write_text("void ts4_new(void) {}\n")
        self.files = {name: root / name for name in
                      ("symbols.txt", "seed.txt", "splits.txt", "objects.json", "aliases.json", "matching.py")}
        self.files["symbols.txt"].write_text(SYMBOLS)
        self.files["seed.txt"].write_text(SEED)
        self.files["splits.txt"].write_text("Sections:\n")
        self.files["objects.json"].write_text(json.dumps({"swing": {"objects": {}}}))
        self.files["matching.py"].write_text("MATCHING_UNITS = (\n)\n\n\ndef sha256():\n    pass\n")
        self.spec = root / "spec.json"
        patches = {"ROOT": root, "SYMBOLS": self.files["symbols.txt"], "SEED": self.files["seed.txt"],
                   "SPLITS": self.files["splits.txt"], "OBJECTS": self.files["objects.json"],
                   "ALIASES": self.files["aliases.json"], "MATCHING": self.files["matching.py"]}
        self.patchers = [mock.patch.object(integrate_match, k, v) for k, v in patches.items()]
        self.patchers.append(mock.patch.object(integrate_match, "pdata_map", lambda: {}))
        for patcher in self.patchers:
            patcher.start()

    def tearDown(self):
        for patcher in self.patchers:
            patcher.stop()
        self.tmp.cleanup()

    def integrate(self, spec, gate=None, extra=()):
        self.spec.write_text(json.dumps(spec))
        gate = gate or (lambda paths: [])
        with mock.patch.object(integrate_match.rename_gate, "check_specs", gate), \
                mock.patch.object(sys, "argv", ["integrate_match.py", *extra, str(self.spec)]), \
                mock.patch("builtins.print"):
            return integrate_match.main()

    def test_callee_rename_lands_in_both_symbol_files(self):
        self.integrate({"source": "src/a.c", "functions": {"ts4_new": "0x88001800"},
                        "renames": {"fn_88002000": "ts4_copy"}})
        self.assertIn("ts4_copy = .text:0x88002000;", self.files["symbols.txt"].read_text())
        self.assertIn("ts4_copy = .text:0x88002000;", self.files["seed.txt"].read_text())

    def test_rename_already_in_symbols_still_reaches_the_seed(self):
        # symbols.txt was edited by hand (fn_88003000 is `_blkmov` there), the seed was not.
        self.integrate({"source": "src/a.c", "functions": {"ts4_new": "0x88001800"},
                        "renames": {"fn_88003000": "_blkmov"}})
        self.assertIn("_blkmov = .text:0x88003000;", self.files["seed.txt"].read_text())
        self.assertEqual(R.seed_gaps(SYMBOLS, self.files["symbols.txt"].read_text(),
                                     self.files["seed.txt"].read_text()), [])

    def test_gate_failure_integrates_nothing(self):
        before = {k: p.read_text() for k, p in self.files.items() if p.is_file()}
        with self.assertRaises(SystemExit) as raised:
            self.integrate({"source": "src/a.c", "functions": {"ts4_new": "0x88001800"}, "renames": {}},
                           gate=lambda paths: ["spec.json: RENAME fn_88002000 -> ts4_copy"])
        self.assertIn("nothing was integrated", str(raised.exception))
        self.assertEqual(before, {k: p.read_text() for k, p in self.files.items() if p.is_file()})

    def test_skip_flag_does_not_run_the_gate(self):
        def gate(paths):
            raise AssertionError("gate ran")
        self.integrate({"source": "src/a.c", "functions": {"ts4_new": "0x88001800"}, "renames": {}},
                       gate=gate, extra=["--skip-rename-gate"])
        self.assertIn("ts4_new = .text:0x88001800;", self.files["symbols.txt"].read_text())


HEADER = """\
#ifndef TS4_RENDER_H
#define TS4_RENDER_H
/* struct InComment { int x; }; */
typedef unsigned int u32, *pu32;
typedef struct Ts4Batch { u32 count; struct Ts4Batch *next; } Ts4Batch;
struct Ts4Forward;                     // declaration only
typedef struct Ts4Forward Ts4ForwardT;
typedef void (*Ts4Callback)(int, void *);
typedef int Ts4Row[4];
enum Ts4Mode { TS4_A, TS4_B };
union Ts4Bits { u32 u; float f; };
#ifdef __cplusplus
class Ts4Thing : public Ts4Base { public: int a; };
#endif
#endif
"""


class HeaderGuardTest(unittest.TestCase):
    def test_type_names(self):
        tags, typedefs = H.type_names(HEADER)
        self.assertEqual(tags, {"Ts4Batch", "Ts4Mode", "Ts4Bits", "Ts4Thing"})
        self.assertEqual(typedefs, {"u32", "pu32", "Ts4Batch", "Ts4ForwardT", "Ts4Callback", "Ts4Row"})

    def test_type_names_ignores_uses_and_strings(self):
        tags, typedefs = H.type_names('struct A *f(struct B *b) { const char *s = "struct C {"; '
                                      "struct D local; return (struct A *)b; }\n")
        self.assertEqual((tags, typedefs), (set(), set()))

    def test_clashes_by_kind(self):
        # The b247 case: the header gains a typedef with the name of a private type.
        source = 'struct Ts4Batch { int mine; };\ntypedef struct Private { int a; } Ts4Row;\nstruct Other { int b; };\n'
        self.assertEqual(H.clashes(HEADER, source, cxx=False), ["Ts4Batch", "Ts4Row"])
        # C keeps tags and typedef names apart; C++ does not.
        source = "struct Ts4Row { int a; };\n"
        self.assertEqual(H.clashes(HEADER, source, cxx=False), [])
        self.assertEqual(H.clashes(HEADER, source, cxx=True), ["Ts4Row"])
        self.assertEqual(H.clashes(HEADER, "struct Mine { int a; };\n", cxx=True), [])

    def tree(self, root):
        ts4 = root / H.HEADERS
        ts4.mkdir(parents=True)
        (root / H.SRC / "drafts").mkdir()
        (ts4 / "base.h").write_text("#ifndef B_H\n#define B_H\ntypedef unsigned int u32;\n#endif\n")
        (ts4 / "render.h").write_text('#ifndef R_H\n#define R_H\n#include "base.h"\n'
                                      "typedef struct Ts4Batch { u32 n; } Ts4Batch;\n#endif\n")
        (ts4 / "ts4.h").write_text('#include "base.h"\n')
        src = root / H.SRC
        (src / "local.h").write_text('#include "include/ts4/render.h"\n')
        (src / "direct.c").write_text('#include "include/ts4/render.h"\nu32 direct(Ts4Batch *b) { return b->n; }\n')
        (src / "via.c").write_text('#include "local.h"\nu32 via(void) { return 1; }\n')
        (src / "other.c").write_text('#include "include/ts4/ts4.h"\nu32 other(void) { return 2; }\n')
        (src / "plain.c").write_text("int plain(void) { return 3; }\n")
        (src / "commented.c").write_text('/* #include "include/ts4/render.h" */\nint commented(void) { return 4; }\n')
        (src / "drafts" / "draft.c").write_text('#include "../include/ts4/render.h"\nthis is not C\n')
        return H.Tree(root)

    def test_includers_are_found_through_headers(self):
        with tempfile.TemporaryDirectory() as tmp:
            tree = self.tree(Path(tmp))
            render, base = f"{H.HEADERS}/render.h", f"{H.HEADERS}/base.h"
            compile_list, pairs = H.plan(tree, {render})
            self.assertEqual(compile_list, [f"{H.SRC}/direct.c", f"{H.SRC}/via.c"])
            self.assertEqual(pairs, [(render, f"{H.SRC}/direct.c"), (render, f"{H.SRC}/via.c")])
            compile_list, _pairs = H.plan(tree, {base})
            self.assertEqual(compile_list, [f"{H.SRC}/direct.c", f"{H.SRC}/other.c", f"{H.SRC}/via.c"])
            # No header changed: nothing to compile, but a new source is compared with its headers.
            compile_list, pairs = H.plan(tree, {f"{H.SRC}/other.c"})
            self.assertEqual(compile_list, [])
            self.assertEqual({h for h, _s in pairs}, {base, f"{H.HEADERS}/ts4.h"})
            self.assertEqual(len(H.plan(tree, set(), all_headers=True)[0]), 3)

    def test_baseline_hides_only_known_failures(self):
        compiled = {"src/xbox360/old.c": (False, "error: old"), "src/xbox360/new.c": (False, "error: new"),
                    "src/xbox360/fixed.c": (True, ""), "src/xbox360/fine.c": (True, "")}
        found = [("h.h", "src/xbox360/old.c", "Known"), ("h.h", "src/xbox360/new.c", "Ts4Batch")]
        baseline = {"host_compile_fails": ["src/xbox360/old.c", "src/xbox360/fixed.c"],
                    "name_clashes": [["h.h", "src/xbox360/old.c", "Known"]]}
        failures, notes = H.evaluate(compiled, found, baseline)
        self.assertEqual(failures, ["host compile: src/xbox360/new.c: error: new",
                                    "name clash: Ts4Batch is defined in h.h and again in src/xbox360/new.c"])
        self.assertEqual(len(notes), 2)
        self.assertTrue(any("fixed.c passes now" in n for n in notes))

    def test_committed_baseline_is_well_formed(self):
        baseline = H.load_baseline()
        self.assertIsInstance(baseline["host_compile_fails"], list)
        self.assertEqual(baseline["host_compile_fails"], sorted(set(baseline["host_compile_fails"])))
        for source in baseline["host_compile_fails"]:
            self.assertRegex(source, r"^src/xbox360/[^/]+\.(c|cpp)$")
        self.assertIn("src/xbox360/cl2_d.c", baseline["host_compile_fails"])
        for entry in baseline["name_clashes"]:
            self.assertEqual(len(entry), 3)

    @unittest.skipUnless(shutil.which("cc") and shutil.which("git"), "needs a host compiler and git")
    def test_run_reports_struct_growth_and_private_struct_clash(self):
        import subprocess

        def git(root, *args):
            subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid", *args],
                           cwd=root, check=True, capture_output=True)

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.tree(root)
            src = root / H.SRC
            (src / "sized.c").write_text('#include "include/ts4/render.h"\n'
                                         "_Static_assert(sizeof(Ts4Batch) == 4, \"Ts4Batch size\");\n")
            (src / "private.c").write_text('#include "include/ts4/render.h"\n'
                                           "struct Ts4Cache { int a; };\nint cache(struct Ts4Cache *c) { return c->a; }\n")
            git(root, "init", "-q")
            git(root, "add", "-A")
            git(root, "commit", "-q", "-m", "base")
            quiet = {"baseline": {}, "root": root, "out": lambda *_: None}
            self.assertEqual(H.run(**quiet)[0], [])  # nothing changed: nothing checked
            render = root / H.HEADERS / "render.h"
            render.write_text(render.read_text().replace(
                "typedef struct Ts4Batch { u32 n; } Ts4Batch;",
                "typedef struct Ts4Batch { u32 n; u32 grown; } Ts4Batch;\n"
                "typedef struct Ts4Cache { u32 k; } Ts4Cache;"))
            failures, compiled, _found = H.run(jobs=2, **quiet)
            self.assertEqual(sorted(compiled), [f"{H.SRC}/{n}.c" for n in ("direct", "private", "sized", "via")])
            self.assertTrue(any(f.startswith(f"host compile: {H.SRC}/sized.c") for f in failures), failures)
            self.assertIn(f"name clash: Ts4Cache is defined in {H.HEADERS}/render.h and again in "
                          f"{H.SRC}/private.c", failures)
            self.assertFalse(any("direct.c" in f or "via.c" in f for f in failures), failures)
            # The same failures are accepted once they are in the baseline.
            baseline = {"host_compile_fails": [s for s, (ok, _m) in compiled.items() if not ok],
                        "name_clashes": [[f"{H.HEADERS}/render.h", f"{H.SRC}/private.c", "Ts4Cache"]]}
            self.assertEqual(H.run(baseline=baseline, root=root, out=lambda *_: None)[0], [])


def unit(source, context=(), symbols=None):
    return {"source": source, "object": Path(source).stem + ".obj", "context": list(context),
            "flags": ["/Oc"], "no_include": False, "include": [], "symbols": symbols or {"ts4_f": 8}}


class LtcgPrecheckTest(unittest.TestCase):
    def test_pick(self):
        old = unit("src/xbox360/old.c", ["flags(/Ob1):src/xbox360/ctx.c"])
        quiet = unit("src/xbox360/quiet.c")
        stale = unit("src/xbox360/stale.c")
        new = unit("src/xbox360/new.c")
        edited = dict(unit("src/xbox360/edited.c"), flags=["/O1"])
        texts = {"src/xbox360/stale.c": "void f(void) { fn_88002000(); }",
                 "src/xbox360/quiet.c": "void g(void) { xfn_88002000(); fn_880020001(); }"}
        picked = P.pick([old, quiet, stale, new, edited],
                        [old, quiet, stale, unit("src/xbox360/edited.c")],
                        changed={"src/xbox360/ctx.c", "src/xbox360/new.c"}, gone={"fn_88002000"},
                        read=lambda f: texts.get(f, ""))
        reasons = {u["source"]: why for u, why in picked}
        self.assertEqual(set(reasons), {"src/xbox360/old.c", "src/xbox360/stale.c", "src/xbox360/new.c",
                                        "src/xbox360/edited.c"})
        self.assertEqual(reasons["src/xbox360/old.c"], "src/xbox360/ctx.c changed")
        self.assertIn("uses renamed fn_88002000", reasons["src/xbox360/stale.c"])
        self.assertIn("new unit", reasons["src/xbox360/new.c"])  # untracked source, new entry
        self.assertEqual(reasons["src/xbox360/edited.c"], "unit entry changed")
        everything = P.pick([old, quiet], [old, quiet], set(), set(), read=lambda f: "", every=True)
        self.assertEqual([why for _u, why in everything], ["all", "all"])

    def test_changed_files_include_untracked(self):
        answers = {"diff": "tools/a.py\nsrc/xbox360/tracked.c\n", "ls-files": "src/xbox360/untracked.c\n"}
        with mock.patch.object(P, "git", lambda *a: answers[a[0]]):
            self.assertEqual(P.changed_files("HEAD"),
                             {"tools/a.py", "src/xbox360/tracked.c", "src/xbox360/untracked.c"})

    def test_auto_text_finds_a_function_by_address(self):
        code = bytes(range(32))
        coff = Coff([Section(1, ".text", code, [Reloc(20, "fn_88009000", 6), Reloc(4, "other", 6)])],
                    [Symbol(".text", 0, 1, 3), Symbol("fn_88000100", 0, 1, 2), Symbol("fn_88000110", 16, 1, 2),
                     Symbol("fn_88009000", 0, 0, 2)])
        with tempfile.TemporaryDirectory() as tmp:
            obj = Path(tmp) / "obj"
            obj.mkdir()
            for name in ("auto_03_88000100_text.obj", "auto_03_88000400_text.obj", "auto_00_88000000_rdata.obj"):
                (obj / name).write_bytes(b"")
            with mock.patch.object(P, "read_coff", lambda path: coff):
                auto = P.AutoText(Path(tmp))
                self.assertEqual(auto.starts, [0x88000100, 0x88000400])
                got = auto.function(0x88000110, 16)
                self.assertEqual(got[0], code[16:32])
                self.assertEqual([(r.offset, r.symbol) for r in got[1]], [(4, "fn_88009000")])
                self.assertIsNone(auto.function(0x88000114, 8))    # not a function start
                self.assertIsNone(auto.function(0x88000110, 64))   # runs past the object
                self.assertIsNone(auto.function(0x87000000, 8))    # below every object

    def test_run_checks_every_unit_and_lists_all_failures(self):
        units = [unit(f"src/xbox360/u{i}.c") for i in range(4)]
        seen = []

        indexes = []

        def check(u, split_dir, symbols, *_rest):
            indexes.append(symbols)
            seen.append(u["source"])
            if u["source"].endswith("u1.c"):
                return "ts4_f: 3 differing instruction(s)"
            if u["source"].endswith("u2.c"):
                return "compile failed: u2.c"
            return None

        lines = []
        with tempfile.TemporaryDirectory() as tmp, \
                mock.patch.object(P.ltcg_route, "load_units", lambda: units), \
                mock.patch.object(P, "git", lambda *a: "[]" if a[-1].endswith("ltcg_units.json") else ""), \
                mock.patch.object(P, "changed_files", lambda base: set()), \
                mock.patch.object(P, "load_symbols", lambda path: []), \
                mock.patch.object(P, "check_unit", check), \
                mock.patch.dict(P.os.environ, {}, clear=False):
            P.os.environ.pop("TS4_LTCG_SCRATCH", None)
            failures = P.run(Path(tmp), Path("wibo"), Path("tc"), Path("img"), jobs=2, out=lines.append)
            self.assertNotIn("TS4_LTCG_SCRATCH", P.os.environ)
        self.assertIsInstance(indexes[0], fn_check_ltcg.TargetSymbols)
        self.assertTrue(all(index is indexes[0] for index in indexes))
        self.assertEqual(sorted(seen), [u["source"] for u in units])  # did not stop at the first failure
        self.assertEqual(len(failures), 2)
        self.assertIn("u1.c", failures[0])
        self.assertIn("u2.c", failures[1])
        self.assertIn("2 of 4 LTCG unit(s) match", lines)

    def test_check_unit_turns_errors_into_messages(self):
        with tempfile.TemporaryDirectory() as tmp:
            split = Path(tmp)
            target = split / "obj" / "src" / "xbox360"
            target.mkdir(parents=True)
            (target / "u.obj").write_bytes(b"")

            empty = fn_check_ltcg.TargetSymbols([])

            def explode(*_a, **_k):
                raise fn_check_ltcg.BuildError("compile failed: u.c", None,
                                               "note\nu.c(3) : error C2011: 'Ts4Cache' : 'struct' type redefinition\n")
            with mock.patch.object(P.ltcg_route, "build_units", explode):
                message = P.check_unit(unit("src/xbox360/u.c"), split, empty, None, Path("w"), Path("t"), Path("i"))
            self.assertIn("compile failed: u.c", message)
            self.assertIn("C2011", message)
            with mock.patch.object(P.ltcg_route, "build_units", lambda *a, **k: {}):
                self.assertIsNone(P.check_unit(unit("src/xbox360/u.c"), split, empty, None, Path("w"), Path("t"), Path("i")))
            # No split object: the by-address route; a function the split does not hold is a failure.
            auto = mock.Mock()
            auto.function.return_value = None
            symbols = fn_check_ltcg.TargetSymbols([("ts4_f", ".text", 0x88000100, 8)])
            verify = lambda source, ctx, flags, pairs, find_target, *a, **k: find_target(pairs[0][1])  # noqa: E731
            with mock.patch.object(fn_check_ltcg, "verify", verify):
                message = P.check_unit(unit("src/xbox360/new.c"), split, symbols, auto, Path("w"), Path("t"), Path("i"))
            self.assertIn("no 0x8-byte function at 0x88000100", message)
            self.assertIn("not in symbols.txt", P.check_unit(unit("src/xbox360/new.c"), split, empty, auto,
                                                             Path("w"), Path("t"), Path("i")))

    def test_new_unit_is_compared_with_the_bytes_at_its_address(self):
        Result = namedtuple("Result", "ok problems renames")
        Checked = namedtuple("Checked", "candidate result")
        auto = mock.Mock()
        auto.function.return_value = (b"\0" * 8, [])
        symbols = fn_check_ltcg.TargetSymbols([("ts4_f", ".text", 0x88000100, 8)])
        calls = []

        def verify(source, ctx, flags, pairs, find_target, syms, **kwargs):
            calls.append(find_target("ts4_f"))
            return [Checked("ts4_f", self.result)], None, None, Path("scratch")

        with mock.patch.object(fn_check_ltcg, "verify", verify):
            self.result = Result(True, [], {})
            self.assertIsNone(P.check_new_unit(unit("src/xbox360/new.c"), auto, symbols, Path("w"), Path("t"), Path("i")))
            self.assertEqual(calls[0], (0x88000100, b"\0" * 8, []))
            auto.function.assert_called_with(0x88000100, 8)
            self.result = Result(True, [], {"fn_88002000": "_blkmov"})
            self.assertIn("unapplied renames", P.check_new_unit(unit("src/xbox360/new.c"), auto, symbols,
                                                                Path("w"), Path("t"), Path("i")))
            self.result = Result(False, ["2 differing instruction(s)"], {})
            self.assertIn("2 differing", P.check_new_unit(unit("src/xbox360/new.c"), auto, symbols,
                                                          Path("w"), Path("t"), Path("i")))


class ScratchTest(unittest.TestCase):
    def test_remove_scratch_deletes_every_registered_directory(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(fn_check_ltcg, "SCRATCH_DIRS", []):
            made = []
            for index in range(2):
                path = Path(tmp) / f"ltcgcheck-{index}"
                path.mkdir()
                (path / "out.map").write_text("x")
                fn_check_ltcg.SCRATCH_DIRS.append(path)
                made.append(path)
            fn_check_ltcg.SCRATCH_DIRS.append(Path(tmp) / "ltcgcheck-gone")  # already removed: no error
            fn_check_ltcg.remove_scratch()
            self.assertEqual([p.exists() for p in made], [False, False])
            self.assertEqual(fn_check_ltcg.SCRATCH_DIRS, [])

    def test_scratch_parent_follows_the_environment(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch.dict(fn_check_ltcg.os.environ,
                                                                    {"TS4_LTCG_SCRATCH": tmp + "/w1"}):
            self.assertEqual(fn_check_ltcg.scratch_parent(), Path(tmp) / "w1")
            self.assertTrue((Path(tmp) / "w1").is_dir())


class PrebuildGateTest(unittest.TestCase):
    def test_every_step_runs_and_failures_add_up(self):
        ran = []

        def step(name, result):
            def run():
                ran.append(name)
                if isinstance(result, BaseException):
                    raise result
                return result
            return name, run

        with mock.patch("builtins.print"):
            failures = G.run_steps([step("a", ["a: bad"]), step("b", SystemExit("cannot find split")),
                                    step("c", ValueError("boom")), step("d", []), step("e", ["e: 1", "e: 2"])])
        self.assertEqual(ran, ["a", "b", "c", "d", "e"])
        self.assertEqual(failures, ["a: bad", "b: cannot find split", "c: ValueError: boom", "e: 1", "e: 2"])

    def test_disk(self):
        Usage = namedtuple("Usage", "total used free")
        with mock.patch("builtins.print"):
            self.assertEqual(G.check_disk(Path("."), usage=lambda p: Usage(10, 1, 3 * 1024 ** 3)), [])
            low = G.check_disk(Path("."), usage=lambda p: Usage(10, 1, 1024 ** 3))
        self.assertEqual(len(low), 1)
        self.assertIn("1.0 GB free", low[0])

    def test_spec_list_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "b251.specs"
            path.write_text("work/specs/Q5S/a.json\n\n# note\n  work/specs/Q5S/b.json  \n")
            self.assertEqual(G.read_spec_list(path), [Path("work/specs/Q5S/a.json"), Path("work/specs/Q5S/b.json")])

    def test_main_exit_status(self):
        def run(header=(), ltcg=(), specs=(), seed=()):
            with mock.patch.object(G, "check_disk", lambda: []), \
                    mock.patch.object(G.rename_gate, "check_seed", lambda base: list(seed)), \
                    mock.patch.object(G.header_guard, "run", lambda base, jobs=1: (list(header), {}, [])), \
                    mock.patch.object(G, "check_ltcg", lambda args: list(ltcg)), \
                    mock.patch.object(G.rename_gate, "check_specs", lambda paths: list(specs)), \
                    mock.patch.object(G.os, "nice", lambda n: 0), \
                    mock.patch.dict(G.os.environ, {"TS4_MATCHING_DIR": "x"}), \
                    mock.patch("builtins.print"):
                return G.main(["spec.json"])
        self.assertEqual(run(), 0)
        self.assertEqual(run(header=["x.c: error"]), 1)
        self.assertEqual(run(ltcg=["ltcg: u.c"]), 1)
        self.assertEqual(run(specs=["s.json: RENAME"]), 1)
        self.assertEqual(run(seed=["seed: _blkmov"]), 1)


if __name__ == "__main__":
    unittest.main()
