#!/usr/bin/env python3
"""Check trimmed and untrimmed contact sweeps against Swing with binary-fraction inputs."""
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
# Start after __savegprlr_29 and stop at the branch to __restgprlr_29.
UNTRIMMED = [(0x886C8C70, 0x886C90E8), (0x886C8878, 0x886C8C48)]
Vec = ct.c_float * 4


class Sweep(ct.Structure):
    _fields_ = [('a', Vec * 2), ('b', Vec * 2), ('offsets', Vec * 2),
                ('max_x', Vec), ('min_x', Vec), ('max_z', Vec), ('min_z', Vec)]


def sweep_cpu(extra=()):
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    blocks = BLOCKS + UNTRIMMED + list(extra)
    for page in sorted({page for a, b in blocks for page in range(a & ~4095, b, 4096)}):
        cpu.mem_map(page, 4096)
    vectors = Vectors(cpu)

    def unpack_zero(cpu, address, size, regs):
        # Only this specific vupkd3d128 form, with a zero source.
        dest, source = regs
        if vectors.vr[source] != bytes(16):
            raise ValueError('Unexpected unpack input')
        vectors.vr[dest] = struct.pack('>4f', 1, 1, 1, 1)
        cpu.reg_write(ppc.UC_PPC_REG_PC, address + 4)

    for start, end in blocks:
        for addr in range(start, end, 4):
            opcode, = image.words(addr, 4)
            insn = vec_decode(opcode)
            if opcode & ~0x03E01804 == 0x1800E7F1:
                dest = ((opcode >> 21) & 31) | ((opcode & 4) << 3)
                source = 32 + ((opcode >> 11) & 31)
                cpu.hook_add(uc.UC_HOOK_CODE, unpack_zero, (dest, source), addr, addr)
            elif insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)
            word(addr, opcode)

    return cpu, vectors, word


def machine():
    cpu, vectors, _ = sweep_cpu()

    def replay(mode, sweep, full):
        start = (UNTRIMMED if full else BLOCKS)[mode][0]
        end = 0x886C90E8 if full and not mode else 0x886C5FF0
        vectors.vr.clear()
        for i, v in enumerate((sweep.max_x, sweep.min_x, sweep.max_z, sweep.min_z), 1):
            vectors.vr[i] = struct.pack('>4f', *v)
        for i, pair in enumerate((sweep.a, sweep.b, sweep.offsets), 1):
            cpu.mem_write(0x10000 + i*4096, struct.pack('>8f', *pair[0], *pair[1]))
        for i in range(1, 8):
            addr = 0x10000 + i*4096
            cpu.reg_write(ppc.UC_PPC_REG_0 + i + 2, addr)
            if i >= 4:
                cpu.mem_write(addr, struct.pack('>4f', *([-77]*4)))
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1FF00)
        cpu.reg_write(ppc.UC_PPC_REG_LR, end)
        cpu.emu_start(start, end, count=4500)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
            raise RuntimeError('Unexpected sweep exit')
        def vector(addr):
            return struct.unpack('>4f', cpu.mem_read(addr, 16))

        score = vector(0x16000 if full else 0x15000)
        first, second = vector(0x14000), vector(0x15000 if full else 0x14000)
        delta = vector(0x17000 if full else 0x16000)[3]
        if not full and first != (first[3],) * 4:
            raise AssertionError(('nonuniform trimmed fraction', first))
        return (cpu.reg_read(ppc.UC_PPC_REG_3), *score, first[3], second[3], delta)
    return replay


def check(full):
    replay = machine()
    rng = random.Random(0x886C5610)
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'sweep.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        lib = ct.CDLL(str(lib))
        run = lib.sc_untrimmed_fit if full else lib.sc_sweep_fit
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
                if full:
                    x.b[1][3] = x.b[0][3] + rng.choice([0, 4, 8, 16])
            if full and n in (4, 5):
                x = Sweep()
                x.max_x[:] = x.max_z[:] = [2]*4
                x.min_x[:] = x.min_z[:] = [-2]*4
                x.a[1][3] = 16
                if n == 4:
                    x.b[1][3] = 8
                    x.b[0][1] = x.b[1][1] = 100
                    x.b[0][0], x.b[1][0] = -1, 3
                else:
                    x.b[1][3] = x.offsets[1][3] = 16
            for mode in range(2):
                fit = Fit()
                fit.score[:] = [-77]*4
                fit.segment[:] = [-77]*2
                fit.delta = -77
                run(mode, x, fit)
                actual = (fit.accepted, *fit.score, *fit.segment, fit.delta)
                expected = replay(mode, x, full)
                if actual != expected or fit.trimmed != int(not full):
                    raise AssertionError((n, mode, actual, expected))
                hits[mode] += fit.accepted
        print('untrimmed' if full else 'trimmed', '512 sweep comparisons passed, hits per mode:', hits)


if __name__ == '__main__':
    check(False)
    check(True)
