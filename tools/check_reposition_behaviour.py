#!/usr/bin/env python3
"""Replay the singles behaviour switch, supplying only the speed graph result."""
from itertools import product
import struct

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_ranking import ROOT, Vectors
from check_movement_miss import setup
from decomp_survey import Image
from fn_equiv import vec_decode

START, END = 0x8868C220, 0x8868C38C  # Inside register save/restore.
REPOS, PC, STATE, SETTINGS = 0x10000, 0x11000, 0x12000, 0x13000
MATCH, FLOW, WORLD, ANIM = 0x14000, 0x15000, 0x16000, 0x17000


def check():
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    vectors = Vectors(cpu)
    cpu.mem_map(START & ~4095, 4096)
    for addr in range(START, END, 4):
        opcode, = image.words(addr, 4)
        word(addr, opcode)
        insn = vec_decode(opcode)
        if insn:
            cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)

    visits = []

    def graph(cpu, addr, size, _):
        visits.append(cpu.reg_read(ppc.UC_PPC_REG_3))
        cpu.mem_write(STATE+0x39C, struct.pack('>f', 1.15))
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    cpu.hook_add(uc.UC_HOOK_CODE, graph, None, 0x8868C2A4, 0x8868C2A4)
    for addr, value in [(REPOS+0x1C, PC), (PC+0x44, WORLD), (WORLD+0x6C, SETTINGS),
                        (PC+0x48, MATCH), (MATCH+0x30, FLOW), (PC+0x74, STATE), (PC+0x78, ANIM)]:
        word(addr, value)
    cpu.mem_write(SETTINGS+0xA74, struct.pack('>f', 500))
    cases = 0
    for x, fast, mode, old, delay, elapsed in product(
            [-501, -500, -499], [0, 1], [0, 1, 2, 3], [0, 1, 2], [0, 4.5, 5], [0, 4, 5, 6]):
        visits.clear()
        cpu.mem_write(STATE+0x8E0, struct.pack('>4f', x, 0, 0, 1))
        cpu.mem_write(STATE+0x4E2, bytes([fast]))
        cpu.mem_write(SETTINGS+0xA68, struct.pack('>f', delay))
        word(STATE+0x39C, 0)
        word(ANIM+0x41C, 0)
        word(REPOS+0x44, old)
        word(REPOS+0x48, 100)
        word(FLOW+0x310, 100+elapsed)
        flags = bytearray([0xA5 if old == 1 else 0] * 30)
        cpu.mem_write(STATE+0xFA0, bytes(flags))
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1F000)
        cpu.reg_write(ppc.UC_PPC_REG_3, REPOS)
        cpu.reg_write(ppc.UC_PPC_REG_4, mode)
        cpu.emu_start(START, END, count=120)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END:
            raise RuntimeError('Unexpected behaviour exit')

        boosted = x > -500 and fast
        target = 2 if x <= -500 and mode == 2 else 0
        changed = target != old and elapsed > delay
        if changed:
            flags[29 if target == 2 else 0] = 1
        expected = (target, 100+elapsed) if changed else (old, 100)
        if (visits != ([REPOS+0x128] if boosted else [])
                or cpu.mem_read(ANIM+0x41C, 4) != struct.pack('>f', 1.15 if boosted else 1)
                or cpu.mem_read(REPOS+0x44, 8) != struct.pack('>II', *expected)
                or cpu.mem_read(STATE+0xFA0, 30) != flags):
            raise AssertionError((x, fast, mode, old, delay, elapsed, visits, expected))
        cases += 1
    print(f'{cases} behaviour transitions, speed scales and flag ranges matched')


if __name__ == '__main__':
    check()
