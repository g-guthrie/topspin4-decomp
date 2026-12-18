#!/usr/bin/env python3
"""Replay the Swing direction tests with the original sin, cos and acos helpers."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile
import zlib

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_ranking import ROOT, Vectors
from check_movement_miss import setup
from decomp_survey import Image
from fn_equiv import vec_decode

START, END = 0x88695898, 0x88695AC0


class Flags(ct.Structure):
    _fields_ = [(n, ct.c_float) for n in ('long', 'short', 'side', 'neutral', 'a', 'b')]


class Skill(ct.Structure):
    _fields_ = [('key', ct.c_uint32), ('value', ct.c_float)]


def machine():
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    vectors = Vectors(cpu)
    for page in [0x880C8000, 0x88695000, 0x8817B000, 0x88189000, 0x8868F000]:
        cpu.mem_map(page, 4096)
    for addr, size in [(0x880C88DC, 4), (0x880C8F18, 4), (0x880D1A70, 144), (0x8814B45C, 4), (0x8814B910, 4)]:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))
    for base, size in [(START, END-START), (0x88695AC8, 0xA4), (0x8868F0D8, 0x98), (0x8817B3F8, 0x108), (0x8817B500, 0x104), (0x88189630, 0xC4)]:
        for addr in range(base, base+size, 4):
            opcode, = image.words(addr, 4)
            word(addr, opcode)
            insn = vec_decode(opcode)
            if insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)

    ctx, player, state, tuning = 0x10000, 0x11000, 0x12000, 0x13000
    word(ctx+4, state)
    word(ctx+12, tuning)
    word(player+116, state)

    def replay(x, y, side, arcs, radius):
        vectors.vr.clear()
        vectors.vr[0] = struct.pack('>4f', *([0.5]*4))
        vectors.vr[62] = bytes(16)
        cpu.mem_write(state+0x430, struct.pack('>ff', x, y))
        word(state+0x8D0, side)
        cpu.mem_write(state+0x6F4, bytes([0xA5])*24)
        cpu.mem_write(tuning+60, struct.pack('>9f', *arcs, radius))
        for reg, v in [(1, 0x1F000), (24, 0x8814B45C), (26, 0x880D0F70),
                       (27, player), (28, ctx), (31, state+0x66C)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, v)
        cpu.reg_write(ppc.UC_PPC_REG_FPR0+27, 0x3FF0000000000000)
        cpu.reg_write(ppc.UC_PPC_REG_FPR0+31, 0)
        cpu.emu_start(START, END, count=1200)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        return struct.unpack('>6f', cpu.mem_read(state+0x6F4, 24))
    match, team, flow, other = 0x14000, 0x15000, 0x16000, 0x17000
    for addr, value in [(ctx, player), (player+72, match), (player+76, team),
                        (match+120, match+256), (match+48, flow), (match+4, match+512),
                        (team+36, team+256), (team+256+72, 1), (match+516, other),
                        (other+116, other+256)]:
        word(addr, value)

    def skill(mode, phase, shot, skills):
        word(match+256, mode)
        word(flow+792, phase)
        word(team+256+96, shot)
        table = other+256+0x640
        word(table, 64 if skills else -1)
        word(table+4, len(skills))
        for i, item in enumerate(skills):
            cpu.mem_write(table+64+8*i, struct.pack('>If', item.key, item.value))
        word(state+0x7D0, -1)
        for reg, value in [(1, 0x1F000), (28, ctx), (31, state+0x66C)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, value)
        cpu.reg_write(ppc.UC_PPC_REG_FPR0+31, 0)
        cpu.emu_start(0x88695AC8, 0x88695B6C, count=300)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != 0x88695B6C:
            raise RuntimeError('Unexpected skill exit')
        return struct.unpack('>f', cpu.mem_read(state+0x7D0, 4))[0]

    return replay, skill


def main(lib):
    replay, skill = machine()
    classify = lib.ts4_stick_flags
    classify.restype = Flags
    classify.argtypes = [ct.c_float, ct.c_float, ct.c_uint32, ct.POINTER(ct.c_float), ct.c_float]
    cases = 0
    for x, y, side, width, radius in product(
            [-1, -0.5, 0, 0.5, 1], [-1, -0.5, 0, 0.5, 1], [0, 0xA2EDA1E7],
            [0, 60, 90, 100, 180, 360], [0, 0.5, 1]):
        arcs = (ct.c_float*8)(0, width, 90, width, -90, width, 180, width)
        expected = replay(x, y, side, arcs, radius)
        flags = classify(x, y, side, arcs, radius)
        actual = tuple(getattr(flags, name) for name, _ in Flags._fields_)
        if actual != expected:
            raise AssertionError((x, y, side, width, radius, actual, expected))
        cases += 1
    for i, side in product(range(360), [0, 0xA2EDA1E7]):
        x, y = 0.6, 0.8
        arcs = (ct.c_float*8)(i, 37, i+25, 103, i-47, 88, -i, 53)
        expected = replay(x, y, side, arcs, 0.1)
        flags = classify(x, y, side, arcs, 0.1)
        actual = tuple(getattr(flags, name) for name, _ in Flags._fields_)
        if actual != expected:
            raise AssertionError((i, side, actual, expected))
        cases += 1
    print(f'{cases} stick direction flag sets matched')

    poison = lib.ts4_poisoned_slices
    poison.argtypes = [ct.c_int, ct.c_uint32, ct.c_uint32, ct.POINTER(Skill), ct.c_int]
    key = zlib.crc32(b'PoisonedSlices')
    cases = 0
    for mode, phase, shot, rows in product(
            [1, 2, 3], [0, 0x029EAAF4], [0, 0xFC6F57A1],
            [[], [(0, 1)], [(key, 0.5)], [(key, 0.50001)], [(key, 0), (0, 1), (key, 1)]]):
        skills = (Skill*len(rows))(*(Skill(*r) for r in rows))
        expected = skill(mode, phase, shot, skills)
        actual = poison(mode, phase, shot, skills, len(rows))
        if actual != expected:
            raise AssertionError((mode, phase, shot, rows, actual, expected))
        cases += 1
    print(f'{cases} PoisonedSlices comparisons matched')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'aim.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/aim.c'), '-lm', '-o', str(path)], check=True)
        main(ct.CDLL(str(path)))
