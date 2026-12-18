#!/usr/bin/env python3
"""Compare analyser reductions and interpolations with the original Swing kernels."""
import ctypes as ct
from itertools import product
from pathlib import Path
import random
import struct
import subprocess
import tempfile

from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

KERNELS = [(0x88178F60, 0xF0), (0x88179050, 0xF0), (0x88179140, 0x1A0), (0x881792E0, 0x1A0)]
BLENDS = [(0x881795F0, 0xA4), (0x88179698, 0xA8)]
GRAPH, NODE, REGS, EXIT = 0x11000, 0x12000, 0x13000, 0x88179FF0


class Graph(ct.Structure):
    _fields_ = [('pad', ct.c_char*20), ('regs', ct.POINTER(ct.c_float))]


def check(lib):
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    cpu.mem_map(0x88178000, 8192)
    cpu.mem_map(0x8856A000, 4096)
    for start, size in KERNELS + BLENDS + [(0x8856AC60, 0x88)]:
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, size)))
    word(GRAPH+20, REGS)
    rng = random.Random(0x88178F60)

    def compare(addr, record, vals):
        fn = getattr(lib, f'fn_{addr:08X}')
        fn.argtypes = [ct.POINTER(Graph), ct.c_void_p]
        fn.restype = None
        cpu.mem_write(NODE, struct.pack(f'>{len(record)}i', *record))
        cpu.mem_write(REGS, struct.pack('>16f', *vals))
        for reg, value in [(1, 0x1FF00), (3, GRAPH), (4, NODE)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, value)
        cpu.reg_write(ppc.UC_PPC_REG_LR, EXIT)
        cpu.emu_start(addr, EXIT, count=5000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != EXIT:
            raise RuntimeError('Unexpected kernel exit')
        registers = (ct.c_float*16)(*vals)
        fn(Graph(b'', registers), (ct.c_int*len(record))(*record))
        if cpu.mem_read(REGS, 64) != struct.pack('>16f', *registers):
            raise AssertionError((hex(addr), record, vals))

    cases = 0
    for (addr, _), count, trial in product(KERNELS, [*range(1, 18), 31, 32, 33, 64], range(20)):
        slots = [rng.randrange(15) for _ in range(count)]
        vals = [rng.uniform(-1.75, 1.75) for _ in range(16)]
        if trial < 2:
            vals = [0.0, -0.0]*8
            slots = [(i+trial) % 2 for i in range(count)]
        elif trial == 2 and count >= 3:
            vals[:3] = [16777216, 1, -16777216]
            slots[:3] = [0, 1, 2]
        dst = [15, slots[0], slots[-1]][trial % 3]
        # Vary both relative offsets. The second is based at the payload.
        first = 8 + 4*(trial % 4)
        second = 16 + 4*(trial % 5)
        record = [first, 0] + [0]*((first-8)//4) + [second, count, count, dst]
        record += [0]*((second-16)//4) + slots
        compare(addr, record, vals)
        cases += 1
    print(f'{cases} complete register files matched across four reduction kernels')


    cases = 0
    edges = [(0, 1, float('nan')), (1, 1, 1), (1, 1, 2), (1, 1, 0),
             (1, 0, 0.25), (-2, 2, -1), (-2, 2, 3), (0, 1, 0), (0, 1, 1)]
    for (addr, _), dst, trial in product(BLENDS, [0, 1, 2, 15], range(128)):
        vals = [rng.uniform(-2, 2) for _ in range(16)]
        if trial < len(edges):
            vals[:3] = edges[trial]
        gap = trial % 4
        compare(addr, [8 + 4*gap, 0] + [0]*gap + [0, 1, 2, dst], vals)
        cases += 1
    print(f'{cases} complete register files matched across both interpolation kernels')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'reductions.so'
        sources = [str(ROOT/'src/xbox360'/f'analyser_{kind}.c') for kind in ('reduce', 'extrema', 'interpolate')]
        subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-shared',
                        '-ffp-contract=fast', '-fPIC', *sources, '-o', str(path)], check=True)
        check(ct.CDLL(str(path)))
