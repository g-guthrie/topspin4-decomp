#!/usr/bin/env python3
"""Compare fn_886C0568's pulse handling with the portable C code.

Requires the local Swing image, a C compiler and Unicorn 2. No game data
is written. Only the straight-line/branch region after the prologue runs.
"""
import ctypes
import hashlib
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from decomp_survey import Image

ROOT = Path(__file__).resolve().parents[1]
START, END = 0x886C0578, 0x886C05B4
SHA256 = "a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9"


def main():
    image = Image(ROOT / "orig/54540859/Swing_DLL.dll")
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit("Unexpected Swing image")
    machine = uc.Uc(uc.UC_ARCH_PPC, uc.UC_MODE_PPC64 | uc.UC_MODE_BIG_ENDIAN)
    machine.ctl_set_tlb_mode(uc.UC_TLB_VIRTUAL)
    machine.mem_map(START & ~4095, 4096)
    machine.mem_write(START, b"".join(struct.pack(">I", w) for w in image.words(START, END - START)))
    owner, flags = 0x10000, 0x11000
    machine.mem_map(owner, 8192)
    machine.mem_write(owner + 0x80, struct.pack(">I", flags))
    machine.reg_write(ppc.UC_PPC_REG_3, owner)
    with tempfile.TemporaryDirectory() as directory:
        lib = Path(directory) / "shot_select.so"
        subprocess.run(["cc", "-std=c11", "-O2", "-fPIC", "-shared",
                        str(ROOT / "ref/gameplay/shot_select.c"), "-lm", "-o", str(lib)], check=True)
        tick = ctypes.CDLL(str(lib)).ts4_swing_signal_tick
        tick.argtypes = [ctypes.POINTER(ctypes.c_uint8)]
        tick.restype = None
        for value in range(65536):
            initial = value.to_bytes(2, "big")
            machine.mem_write(flags + 0xD2, initial)
            machine.emu_start(START, END, count=16)
            if machine.reg_read(ppc.UC_PPC_REG_PC) != END:
                raise SystemExit("Unexpected exit from pulse handling")
            expected = machine.mem_read(flags + 0xD2, 2)
            actual = (ctypes.c_uint8 * 2)(*initial)
            tick(actual)
            if bytes(actual) != expected:
                raise SystemExit(f"{initial.hex()}: expected {expected.hex()}, got {bytes(actual).hex()}")
    print(f"Unicorn {uc.__version__}: all 65536 signal byte pairs matched")


if __name__ == "__main__":
    main()
