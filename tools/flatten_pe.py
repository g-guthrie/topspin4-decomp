#!/usr/bin/env python3
"""Map the pinned Jeff-extracted Swing PE file into a private RVA-addressed image.

Provenance: adopted from the StreamyUnkle fork of this project (PR #11, git ref
`pr11`, commit faf709ba838a2579e1a25881414a0378d6ea4cf9, `tools/flatten_pe.py`).
Changes on adoption: this docstring, and `--input` defaults to main's
`orig/54540859/Swing_DLL.dll`. The mapping and both pinned hashes are unchanged.

Usage (the output is game data: keep it under ignored `work/` or a scratch
directory, never in Git; the output file must not already exist):

    python3 tools/flatten_pe.py --output work/exact-crosscheck/Swing_DLL.flat.pe
    python3 tools/flatten_pe.py --input orig/54540859/Swing_DLL.dll --output OUT

The input is the decompressed PE that Jeff extracts from `Swing_DLL.xex`
(SHA-256 a7f28b29...; `jeff xex extract`). Every initialized section is copied
to its RVA, so file offset == RVA in the output, which is what
tools/verify_exact_objects.py reads. Input and output hashes are pinned; any
other input fails. Standard library only.
"""
import argparse
import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_INPUT = ROOT / "orig" / "54540859" / "Swing_DLL.dll"
INPUT_SHA256 = "a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9"
OUTPUT_SHA256 = "d78f393eb434b283040f002cd5346b0a70732df8b1fc0798c7a0be8546f27997"


def flatten(data: bytes) -> bytes:
    if hashlib.sha256(data).hexdigest() != INPUT_SHA256:
        raise ValueError("wrong extracted Swing PE hash")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("missing PE signature")
    optional = pe + 24
    if struct.unpack_from("<H", data, optional)[0] != 0x10B:
        raise ValueError("expected PE32")
    size, headers = struct.unpack_from("<II", data, optional + 56)
    if size > 64 * 1024 * 1024 or headers > min(size, len(data)):
        raise ValueError("invalid image/header bounds")
    image = bytearray(size)
    image[:headers] = data[:headers]
    count = struct.unpack_from("<H", data, pe + 6)[0]
    table = optional + struct.unpack_from("<H", data, pe + 20)[0]
    copied = [(0, headers)]
    for i in range(count):
        _, rva, raw_size, raw = struct.unpack_from("<IIII", data, table + 40 * i + 8)
        if raw_size == 0:
            continue
        if raw == 0 or raw + raw_size > len(data) or rva + raw_size > size:
            raise ValueError("section outside file/image")
        if any(rva < end and start < rva + raw_size for start, end in copied):
            raise ValueError("overlapping initialized sections")
        image[rva:rva + raw_size] = data[raw:raw + raw_size]
        copied.append((rva, rva + raw_size))
    if hashlib.sha256(image).hexdigest() != OUTPUT_SHA256:
        raise ValueError("mapped image hash differs")
    return bytes(image)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--input", type=Path, default=DEFAULT_INPUT)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    image = flatten(args.input.read_bytes())
    with args.output.open("xb") as handle:
        handle.write(image)
    print(f"Mapped {len(image)} private bytes; SHA-256 {OUTPUT_SHA256}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
