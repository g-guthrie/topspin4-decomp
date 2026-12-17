#!/usr/bin/env python3
"""Check both trimmed contact sweeps against Swing with binary-fraction inputs."""
import ctypes as ct
import hashlib
import random
import struct
import subprocess
import tempfile
from pathlib import Path

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_ranking import Fit, ROOT, Vectors
from check_movement_miss import setup
from check_swing_signal import SHA256
from decomp_survey import Image
from fn_equiv import vec_decode

BLOCKS = [(0x886C5610, 0x886C5770), (0x886C54C8, 0x886C5610)]
Vec = ct.c_float * 4


class Sweep(ct.Structure):
    _fields_ = [('a', Vec * 2), ('b', Vec * 2), ('offsets', Vec * 2),
                ('max_x', Vec), ('min_x', Vec), ('max_z', Vec), ('min_z', Vec)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    cpu.mem_map(0x886C5000, 4096)
    vectors = Vectors(cpu)

    def unpack_zero(cpu, address, size, _):
        # Only this specific vupkd3d128 form, with a zero source.
        if vectors.vr[63] != bytes(16):
            raise ValueError('Unexpected unpack input')
        vectors.vr[6] = struct.pack('>4f', 1, 1, 1, 1)
        cpu.reg_write(ppc.UC_PPC_REG_PC, address + 4)

    for start, end in BLOCKS:
        for addr in range(start, end, 4):
            opcode, = image.words(addr, 4)
            insn = vec_decode(opcode)
            if opcode == 0x18C0FFF1:
                cpu.hook_add(uc.UC_HOOK_CODE, unpack_zero, None, addr, addr)
            elif insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)
            word(addr, opcode)

    def replay(mode, sweep):
        start, end = BLOCKS[mode][0], 0x886C5FF0
        vectors.vr.clear()
        for i, v in enumerate((sweep.max_x, sweep.min_x, sweep.max_z, sweep.min_z), 1):
            vectors.vr[i] = struct.pack('>4f', *v)
        for i, pair in enumerate((sweep.a, sweep.b, sweep.offsets), 1):
            cpu.mem_write(0x10000 + i*4096, struct.pack('>8f', *pair[0], *pair[1]))
        for i in range(1, 7):
            addr = 0x10000 + i*4096
            cpu.reg_write(ppc.UC_PPC_REG_0 + i + 2, addr)
            if i >= 4:
                cpu.mem_write(addr, struct.pack('>4f', *([-77]*4)))
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1FF00)
        cpu.reg_write(ppc.UC_PPC_REG_LR, end)
        cpu.emu_start(start, end, count=1300)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
            raise RuntimeError('Unexpected sweep exit')
        return (cpu.reg_read(ppc.UC_PPC_REG_3), *struct.unpack('>4f', cpu.mem_read(0x15000, 16)),
                *struct.unpack('>4f', cpu.mem_read(0x14000, 16)),
                *struct.unpack('>f', cpu.mem_read(0x1600C, 4)))
    return replay


def main():
    replay = machine()
    rng = random.Random(0x886C5610)
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'sweep.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        run = ct.CDLL(str(lib)).sc_sweep_fit
        run.argtypes = [ct.c_uint, ct.POINTER(Sweep), ct.POINTER(Fit)]
        run.restype = None
        hits = [0, 0]
        for n in range(256):
            x = Sweep()
            for i in range(4):
                x.max_x[i] = x.max_z[i] = 2
                x.min_x[i] = x.min_z[i] = -2
            x.a[1][3] = x.offsets[1][3] = 16
            if n in (1, 2):
                x.b[0][3] = x.b[1][3] = 15 + n
            elif n == 3:
                x.a[0][3] = x.b[0][3] = x.b[1][3] = -32
                x.a[1][3] = -16
            elif n >= 4:
                for pair in (x.a, x.b, x.offsets):
                    for v in pair:
                        v[:3] = [rng.randint(-8, 8)/4 for _ in range(3)]
                x.b[0][3] = rng.randint(-8, 8)
                x.b[1][3] = x.b[0][3] + rng.choice([0, 8, 12, 24])
                x.max_x[n % 4] = 1
            for mode in range(2):
                fit = Fit()
                fit.score[:] = [-77]*4
                fit.segment[:] = [-77]*2
                fit.delta = -77
                run(mode, x, fit)
                actual = (fit.accepted, *fit.score, *fit.segment, *fit.segment, fit.delta)
                expected = replay(mode, x)
                if actual != expected:
                    raise AssertionError((n, mode, actual, expected))
                hits[mode] += fit.accepted
        print('512 sweep comparisons passed, hits per mode:', hits)


if __name__ == '__main__':
    main()
