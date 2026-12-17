#!/usr/bin/env python3
"""Replay the post-fit portions of both candidate evaluators with synthetic inputs."""
import ctypes as ct
import hashlib
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import setup
from check_swing_signal import SHA256
from decomp_survey import Image
from fn_equiv import Machine, vec_decode

ROOT = Path(__file__).resolve().parents[1]
SP, BEST, PAIR, OUT, KEY = 0x1B000, 0x1C000, 0x1D000, 0x1E000, 0x1F000
BLOCKS = [(0x88267DC8, 0x88267EF4), (0x88268280, 0x882683AC)]


class Fit(ct.Structure):
    _fields_ = [('key', ct.c_uint16), ('slot', ct.c_uint16),
                ('accepted', ct.c_int), ('trimmed', ct.c_int),
                ('score', ct.c_float * 4), ('segment', ct.c_float * 2),
                ('interval', ct.c_float * 4), ('base', ct.c_float), ('delta', ct.c_float)]


class Winner(ct.Structure):
    _fields_ = [('key', ct.c_uint16), ('slot', ct.c_uint16),
                ('blend', ct.c_float), ('second', ct.c_float), ('playback', ct.c_float),
                ('valid', ct.c_uint8)]


class Vectors:
    """Use the project's VMX128 interpreter for the instructions Unicorn lacks."""
    def __init__(self, cpu):
        self.vr = {}
        self.read = lambda addr, size: bytes(cpu.mem_read(addr, size))
        self._vstore = cpu.mem_write

    def execute(self, cpu, address, size, insn):
        Machine._vec(self, cpu, insn)
        cpu.reg_write(ppc.UC_PPC_REG_PC, address + 4)


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    cpu.mem_map(0x88267000, 8192)
    vectors = Vectors(cpu)
    for start, end in BLOCKS:
        for addr in range(start, end, 4):
            opcode, = image.words(addr, 4)
            insn = vec_decode(opcode)
            if insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)
            word(addr, opcode)

    def replay(mode, fits):
        start, end = BLOCKS[mode]
        initial, = image.words(0x880D0F70 + (0xec if mode else 0x50), 4)
        cpu.mem_write(BEST, struct.pack('>4I', *([initial] * 4)))
        cpu.mem_write(OUT, bytes(17))
        for fit in fits:
            cpu.mem_write(PAIR, struct.pack('>HH', fit.key, fit.slot))
            cpu.mem_write(SP+0x90, struct.pack('>4f', *fit.score))
            cpu.mem_write(SP+0xcc, struct.pack('>f', fit.segment[1]))
            cpu.mem_write(SP+0xdc, struct.pack('>f', fit.segment[0]))
            cpu.mem_write(SP+0xec, struct.pack('>f', fit.delta))
            cpu.mem_write(KEY+12, struct.pack('>f', fit.base))
            cpu.mem_write(SP+0xb0, struct.pack('>4f', *fit.interval[2:], *fit.interval[:2]))
            for reg, value in [(1, SP), (3, fit.accepted), (22, fit.trimmed),
                               (23, BEST), (24, OUT), (27, PAIR), (31, KEY)]:
                cpu.reg_write(ppc.UC_PPC_REG_0 + reg, value)
            for reg, value in [(31, 0.0), (11, fit.interval[0]), (10, fit.interval[2])]:
                cpu.reg_write(ppc.UC_PPC_REG_FPR0 + reg, struct.unpack('>Q', struct.pack('>d', value))[0])
            cpu.emu_start(start, end, count=100)
            if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
                raise RuntimeError('Unexpected ranking exit')
        return struct.unpack('>HHfffB', cpu.mem_read(OUT, 17))

    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'rank.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        rank = ct.CDLL(str(lib)).sc_rank_clips
        rank.argtypes = [ct.c_uint, ct.POINTER(Fit), ct.c_int, ct.POINTER(Winner)]
        cases = 0
        for mode, accepted, trimmed, segment, score in itertools.product(
                range(2), range(4), range(2), [(-1, 2), (0, 1), (0.25, 0.75), (1, 0)],
                itertools.product([-1, 0, 1], repeat=4)):
            fits = (Fit * 2)()
            for i in range(2):
                fits[i] = Fit(i+1, i+9, (accepted >> i) & 1, trimmed,
                              score if i else (0, 0, 0, 0), segment, (2, 6, 10, 18), 7+i, -0.25)
            expected = replay(mode, fits)
            w = Winner()
            selected = rank(mode, fits, 2, ct.byref(w))
            actual = (w.key, w.slot, w.blend, w.second, w.playback, w.valid)
            if actual != expected or selected != expected[0] - 1:
                raise SystemExit(f'{mode=} {accepted=} {trimmed=} {segment=} {score=} PPC {expected} C {actual}')
            cases += 1
    print(f'{cases} post-fit comparisons and candidate writes matched')


if __name__ == '__main__':
    main()
