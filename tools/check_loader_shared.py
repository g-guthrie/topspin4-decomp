#!/usr/bin/env python3
"""Cross-check shared Loader function bodies and relocations after loader_matching.py."""
import argparse
import hashlib
import struct
from pathlib import Path

import ppc_exact_coff as P
from decomp_survey import Image
from loader_matching import ROOT, load_units
from verify_exact_objects import text_piece

DLL_SHA256 = "e49a53cdca2c1686e46a2514ca77f0736ff90433b477f5f171b0084c10cf5cfa"


def split_piece(obj, name, size, address, image):
    """Loader splits can include a final zero word up to the next 8-byte boundary."""
    try:
        return text_piece(obj, name, size), False
    except ValueError:
        if (address + size) % 8 != 4:
            raise
        # Require the entire longer section, including the word, to pass
        # the same extent and relocation checks before separating padding.
        code, offset, relocs = text_piece(obj, name, size + 4)
        if code[size:] != bytes(4) or image.words(address + size, 4) != (0,):
            raise ValueError("unexpected alignment data")
        if any(off >= size for off, _, _ in relocs):
            raise ValueError("relocation in alignment word")
        return (code[:size], offset, relocs), True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--work-dir", type=Path, default=ROOT / "work/loader")
    parser.add_argument("--dll", type=Path, default=ROOT / "orig/54540859/Loader_DLL.dll")
    args = parser.parse_args()
    if hashlib.sha256(args.dll.read_bytes()).hexdigest() != DLL_SHA256:
        raise SystemExit("unexpected Loader image")
    image = Image(args.dll)
    work = args.work_dir
    names, _ = P.symbols_index(work / "analysis/symbols.txt")
    count = padded = total = 0
    for unit in load_units():
        if not unit["source"].startswith("src/loader/shared_"):
            continue
        path = Path(unit["source"]).with_suffix(".obj")
        target = P.coff(work / "split/obj" / path)
        rebuilt = P.coff(work / "rebuilt" / path.name)
        for name, size in unit["symbols"].items():
            addr = names[name]
            if addr != int(name[-8:], 16):
                raise SystemExit(f"{name}: symbol address differs from its suffix")
            (data, off, rel), pad = split_piece(target, name, size, addr, image)
            if data != struct.pack(f">{size // 4}I", *image.words(addr, size)):
                raise SystemExit(f"{name}: split differs from the original image")
            code, start, refs = text_piece(rebuilt, name, size)
            a, b, _ = P.normalize(data, off, rel, target["symbols"], names, addr, True)
            x, y, _ = P.normalize(code, start, refs, rebuilt["symbols"], names, addr, False)
            if a != x or b != y:
                raise SystemExit(f"{name}: code or effective relocation differs")
            count += 1
            total += size
            padded += pad
    if not count:
        raise SystemExit("no shared Loader functions checked")
    print(f"Verified {count} Loader functions, {total} bytes, {padded} split alignment words")


if __name__ == "__main__":
    main()
