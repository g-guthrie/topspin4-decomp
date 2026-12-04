#!/usr/bin/env python3
"""Header guard: catch shared-header breakage on the host, before a build.

Usage: python3 tools/header_guard.py [--base HEAD] [--all] [-j 1|2] [--update-baseline]

Two b247 builds failed on edits of src/xbox360/include/ts4/render.h: a struct that grew under
an offset assert, and a new typedef with the name of a private struct in another source (cl
error C2011). Both are visible in seconds on the host. For every src/xbox360/include/ts4/*.h
that differs from --base (default HEAD; untracked headers count), this tool

1. host-compiles every source that includes the header, directly or through other headers:
     cc  -std=c11 -Wall -Wextra -Werror -Wno-deprecated-non-prototype -fsyntax-only -Isrc/xbox360  (.c)
     c++ -fsyntax-only -Isrc/xbox360                                                               (.cpp)
2. reports every struct/union/enum/class tag or typedef name that such a header defines and
   an including source defines again (same kind of name; any kind in a .cpp). This check
   also covers sources that are themselves new or changed, whatever header they include.

Only new failures count. config/host_check_baseline.json lists the sources that already fail
the host compile for reasons unrelated to the headers, and the name clashes that exist in
matched code (guarded by the preprocessor, or identical typedefs, which cl accepts). A
baseline entry that no longer fails is reported as a note. --update-baseline rewrites the
file: it host-compiles every source (a few minutes) and compares every header/source pair.
Do that only on a tree whose build passed.

--all treats every ts4 header as changed (about 180 sources, under a minute with -j 2).
src/xbox360/drafts/ is not built and not checked. Exit 0 when there is no new failure.
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = "src/xbox360"
HEADERS = f"{SRC}/include/ts4"
BASELINE = ROOT / "config" / "host_check_baseline.json"
C_FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-Wno-deprecated-non-prototype",
           "-fsyntax-only", f"-I{SRC}"]
CXX_FLAGS = ["-fsyntax-only", f"-I{SRC}"]
MAX_JOBS = 2  # the machine is shared with the solvers

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', re.M)
TAG = re.compile(r"\b(struct|union|enum|class)\s+([A-Za-z_]\w*)\s*(?::[^;{()]*)?\{")
IDENT = re.compile(r"[A-Za-z_]\w*")


def strip_comments(text: str) -> str:
    """Comments become a space, string and character literals become empty literals."""
    def replace(match):
        token = match.group(0)
        return " " if token[0] == "/" else token[0] * 2
    return TOKEN.sub(replace, text)


def _split_top(text: str) -> list[str]:
    parts, depth, start = [], 0, 0
    for index, char in enumerate(text):
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
        elif char == "," and depth == 0:
            parts.append(text[start:index])
            start = index + 1
    return parts + [text[start:]]


def _declarator_name(text: str) -> str | None:
    pointer = re.search(r"\(\s*(?:[A-Za-z_]\w*\s+)*\*\s*([A-Za-z_]\w*)", text)  # (*name)(...), (__cdecl *name)
    if pointer:
        return pointer.group(1)
    text = re.sub(r"\[[^\]]*\]", "", text)   # arrays
    text = re.sub(r"\([^()]*\)\s*$", "", text.strip())  # function type: name(args)
    names = IDENT.findall(text)
    return names[-1] if names else None


def type_names(text: str) -> tuple[set[str], set[str]]:
    """(tags, typedef names) that the text defines itself. Preprocessor conditions are ignored."""
    text = strip_comments(text)
    text = re.sub(r"^[ \t]*#(?:[^\n\\]|\\.|\\\n)*", "", text, flags=re.M)  # directives
    tags = {m.group(2) for m in TAG.finditer(text)}
    typedefs: set[str] = set()
    for match in re.finditer(r"\btypedef\b", text):
        depth, index, last_close = 0, match.end(), None
        while index < len(text):
            char = text[index]
            if char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    last_close = index
                if depth < 0:
                    break
            elif char == ";" and depth == 0:
                break
            index += 1
        else:
            continue
        if depth < 0:
            continue
        body = text[match.end():index] if last_close is None else text[last_close + 1:index]
        for part in _split_top(body):
            name = _declarator_name(part)
            if name:
                typedefs.add(name)
    return tags, typedefs


def clashes(header_text: str, source_text: str, cxx: bool) -> list[str]:
    """Names both texts define: tag with tag, typedef with typedef; in C++ any with any."""
    h_tags, h_defs = type_names(header_text)
    s_tags, s_defs = type_names(source_text)
    if cxx:
        # `typedef struct X {...} X;` is one definition there, not two.
        return sorted((h_tags | h_defs) & (s_tags | s_defs))
    return sorted((h_tags & s_tags) | (h_defs & s_defs))


class Tree:
    """The include graph of src/xbox360 (quoted includes; relative to the file, then to -I)."""

    def __init__(self, root: Path = ROOT):
        self.root = root
        self._text: dict[str, str] = {}
        self._closure: dict[str, frozenset[str]] = {}

    def text(self, rel: str) -> str:
        if rel not in self._text:
            self._text[rel] = (self.root / rel).read_text(errors="replace")
        return self._text[rel]

    def direct(self, rel: str) -> list[str]:
        out = []
        for name in INCLUDE.findall(strip_comments_keep_strings(self.text(rel))):
            for base in (Path(rel).parent, Path(SRC)):
                candidate = _normal(base / name)
                if (self.root / candidate).is_file():
                    out.append(candidate)
                    break
        return out

    def closure(self, rel: str) -> frozenset[str]:
        """Every file `rel` includes, directly or not."""
        if rel in self._closure:
            return self._closure[rel]
        seen: set[str] = set()
        stack = [rel]
        while stack:
            for child in self.direct(stack.pop()):
                if child not in seen:
                    seen.add(child)
                    stack.append(child)
        self._closure[rel] = frozenset(seen)
        return self._closure[rel]

    def sources(self) -> list[str]:
        """The build's sources: src/xbox360/*.c and *.cpp, tracked or not; no drafts."""
        return sorted(p.relative_to(self.root).as_posix() for p in (self.root / SRC).iterdir()
                      if p.suffix in (".c", ".cpp") and p.is_file())

    def headers(self) -> list[str]:
        return sorted(p.relative_to(self.root).as_posix() for p in (self.root / HEADERS).glob("*.h"))


def strip_comments_keep_strings(text: str) -> str:
    return TOKEN.sub(lambda m: " " if m.group(0)[0] == "/" else m.group(0), text)


def _normal(path: Path) -> str:
    parts: list[str] = []
    for part in path.as_posix().split("/"):
        if part == "..":
            if parts:
                parts.pop()
        elif part not in (".", ""):
            parts.append(part)
    return "/".join(parts)


def changed_paths(base: str, root: Path = ROOT) -> set[str]:
    """Files under src/xbox360 that differ from `base`, plus untracked ones."""
    def git(*args):
        result = subprocess.run(["git", *args], cwd=root, capture_output=True, text=True)
        if result.returncode:
            raise SystemExit(f"git {' '.join(args)}: {result.stderr.strip()}")
        return {line for line in result.stdout.split("\n") if line}
    return (git("diff", "--name-only", base, "--", SRC)
            | git("ls-files", "--others", "--exclude-standard", "--", SRC))


def plan(tree: Tree, changed: set[str], all_headers: bool = False) -> tuple[list[str], list[tuple[str, str]]]:
    """(sources to host-compile, (header, source) pairs to compare names of)."""
    headers = tree.headers()
    hot = set(headers) if all_headers else {h for h in headers if h in changed}
    compile_list, pairs = [], []
    for source in tree.sources():
        included = tree.closure(source)
        if included & hot:
            compile_list.append(source)
        for header in headers:
            if header in included and (header in hot or source in changed):
                pairs.append((header, source))
    return compile_list, pairs


def compile_command(source: str) -> list[str] | None:
    cxx = source.endswith(".cpp")
    compiler = shutil.which("c++" if cxx else "cc")
    if compiler is None:
        return None
    return ["nice", "-n", "10", compiler, *(CXX_FLAGS if cxx else C_FLAGS), source]


def host_compile(source: str, root: Path = ROOT) -> tuple[bool, str]:
    cmd = compile_command(source)
    if cmd is None:
        return False, "no host compiler"
    result = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace")
    errors = [l for l in result.stderr.splitlines() if "error" in l]
    return result.returncode == 0, (errors[0] if errors else result.stderr.strip()[:300])


def load_baseline(path: Path = BASELINE) -> dict:
    if not path.is_file():
        return {"host_compile_fails": [], "name_clashes": []}
    return json.loads(path.read_text())


def evaluate(compiled: dict[str, tuple[bool, str]], found: list[tuple[str, str, str]],
             baseline: dict) -> tuple[list[str], list[str]]:
    """(new failures, notes) from the compile results and (header, source, name) clashes."""
    known_fail = set(baseline.get("host_compile_fails", []))
    known_clash = {tuple(c) for c in baseline.get("name_clashes", [])}
    failures, notes = [], []
    for source, (ok, message) in sorted(compiled.items()):
        if not ok and source not in known_fail:
            failures.append(f"host compile: {source}: {message}")
        elif not ok:
            notes.append(f"known host failure (baseline): {source}")
        elif source in known_fail:
            notes.append(f"{source} passes now: remove it from the baseline")
    for header, source, name in sorted(found):
        if (header, source, name) in known_clash:
            continue
        failures.append(f"name clash: {name} is defined in {header} and again in {source}")
    return failures, notes


def run(base: str = "HEAD", all_headers: bool = False, jobs: int = 1, root: Path = ROOT,
        baseline: dict | None = None, out=print, every_source: bool = False) -> tuple[list[str], dict, list]:
    tree = Tree(root)
    changed = changed_paths(base, root)
    compile_list, pairs = plan(tree, changed, all_headers)
    if every_source:
        compile_list = tree.sources()
    hot = tree.headers() if all_headers else sorted(h for h in tree.headers() if h in changed)
    out(f"header guard: {len(hot)} changed header(s), {len(compile_list)} includer(s) to compile, "
        f"{len(pairs)} header/source pair(s) to compare")
    with ThreadPoolExecutor(max(1, min(jobs, MAX_JOBS))) as pool:
        compiled = dict(zip(compile_list, pool.map(lambda s: host_compile(s, root), compile_list)))
    found = [(header, source, name) for header, source in pairs
             for name in clashes(tree.text(header), tree.text(source), source.endswith(".cpp"))]
    failures, notes = evaluate(compiled, found, load_baseline() if baseline is None else baseline)
    for note in notes:
        out(f"note: {note}")
    for failure in failures:
        out(f"FAIL {failure}")
    return failures, compiled, found


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", default="HEAD", help="commit to compare the headers with")
    parser.add_argument("--all", action="store_true", help="treat every ts4 header as changed")
    parser.add_argument("-j", "--jobs", type=int, default=1, choices=(1, 2))
    parser.add_argument("--update-baseline", action="store_true",
                        help="record the current host failures of all sources and all clashes as known")
    args = parser.parse_args(argv)
    if args.update_baseline:
        _failures, compiled, found = run(args.base, True, args.jobs, baseline={}, out=lambda *_: None,
                                         every_source=True)
        data = {
            "comment": "Known host-check debt (tools/header_guard.py). Only failures outside this "
                       "list fail the gate. Regenerate with --update-baseline on a tree whose build passed.",
            "compiler": subprocess.run(["cc", "--version"], capture_output=True, text=True).stdout.split("\n")[0],
            "host_compile_fails": sorted(s for s, (ok, _m) in compiled.items() if not ok),
            "name_clashes": sorted([list(c) for c in found]),
        }
        BASELINE.write_text(json.dumps(data, indent=1) + "\n")
        print(f"wrote {BASELINE.relative_to(ROOT)}: {len(data['host_compile_fails'])} failing source(s), "
              f"{len(data['name_clashes'])} name clash(es)")
        return 0
    failures, _compiled, _found = run(args.base, args.all, args.jobs)
    if failures:
        print(f"header guard: {len(failures)} new failure(s)")
        return 1
    print("header guard: OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
