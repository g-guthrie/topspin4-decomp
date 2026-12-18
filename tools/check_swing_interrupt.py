#!/usr/bin/env python3
"""Replay Swing's stop predicate and interrupt with synthetic controller records."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

GATE, STOP = 0x8866BAE0, 0x886B3AE8
ZONE, NOTIFY, COPY, PLAN, CHECK, RELEASE = (0x886B3B70, 0x886B3B94, 0x886B3C44,
                                           0x886B3C4C, 0x886B3C68, 0x886B3C84)


class Swing(ct.Structure):
    _fields_ = [('state', ct.c_uint32), ('frames', ct.c_int), ('latched', ct.c_int),
                ('committed', ct.c_int), ('risk', ct.c_int), ('timing', ct.c_float),
                ('press', ct.c_float), ('release', ct.c_float), ('pending', ct.c_uint8*2),
                ('grade', ct.c_uint32)]


class Actions(ct.Structure):
    _fields_ = [(n, ct.c_int) for n in ('receiver', 'zone', 'notify', 'copy', 'plan', 'release', 'clear')]


def check(lib):
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    for addr, length in [(GATE, 0x98), (STOP, 0x20C)]:
        cpu.mem_map(addr & ~4095, 4096)
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, length)))
    ctrl, player, match, team, state = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    flow, info, other, anim, table = 0x15000, 0x16000, 0x17000, 0x18000, 0x19000
    grade = info+0x800+0x140+0xB4
    channels = [anim+0x800, anim+0x900]
    for a, v in [(ctrl+28, player), (ctrl+32, ctrl+0x800), (player+72, match),
                 (player+76, team), (player+116, state), (player+88, player+256),
                 (player+256+204, player), (player+20, 1), (player+96, anim),
                 (anim+40, anim+256), (match+48, flow), (match+92, match+256),
                 (match+288, match+512), (match+68, info), (match+108, 42),
                 (info+260, 0x800-260), (team+16, table), (other+132, other+256),
                 (player+132, player+512), (flow+784, 100)]:
        word(a, v)
    for i, channel in enumerate(channels):
        word(anim+256+0x420+4*i, channel)

    def byte(a, v):
        cpu.mem_write(a, bytes([v]))

    def run(start, arg):
        for i, v in [(1, 0x1FF00), (3, ctrl), (4, arg)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+i, v)
        end = start+0x500
        cpu.reg_write(ppc.UC_PPC_REG_LR, end)
        cpu.emu_start(start, end, count=300)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
            raise RuntimeError('Unexpected interrupt exit')
        return cpu.reg_read(ppc.UC_PPC_REG_3)

    cases = 0
    for busy, tick, doubles, slot, playing in product(range(2), [99, 100, 101], range(2), range(2), range(2)):
        byte(flow+0x328, busy)
        word(match+512+232, tick)
        word(team+44, 2 if doubles else 1)
        word(player+24, slot)
        word(table+4*slot, player)
        word(table+4*(1-slot), other)
        byte(other+256+20, playing)
        byte(player+512+20, 1-playing)
        if run(GATE, 0) != lib.ts4_stop_selected(busy, 100, tick, doubles, playing):
            raise AssertionError((busy, tick, doubles, slot, playing))
        cases += 1
    print(f'{cases} controller stop predicates matched')

    calls = []

    def hook(cpu, addr, size, _):
        calls.append(addr)
        a, b, c = [cpu.reg_read(ppc.UC_PPC_REG_3+i) for i in range(3)]
        if addr == ZONE:
            if cpu.mem_read(state+0xFBC, 1) != b'\x01':
                raise AssertionError('Missing zone flag before callback')
            byte(state+0xFBC, after_zone)
        if addr == NOTIFY and (a, b, c) != (42, player, 0):
            raise AssertionError('Unexpected notification')
        if addr in (CHECK, RELEASE):
            if cpu.mem_read(b, 4) != struct.pack('>I', 0x470600F5):
                raise AssertionError('Wrong Aiming key')
            if addr == CHECK:
                cpu.reg_write(ppc.UC_PPC_REG_3, aiming)
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    for addr in (ZONE, NOTIFY, COPY, PLAN, CHECK, RELEASE):
        cpu.hook_add(uc.UC_HOOK_CODE, hook, None, addr, addr)
    interrupt = lib.ts4_swing_interrupt
    interrupt.argtypes = [ct.POINTER(Swing), *([ct.c_int]*5), ct.c_float, ct.c_int]
    interrupt.restype = Actions
    cases = 0
    states = [0x658B2E11, 0xA1903341, 0x35649982, 0xAFAF1093, 0xF6EB6636, 0x029EAAF4]
    for key, busy, selected, doubles, after_zone, human, committed, aiming in product(states, *([range(2)]*7)):
        calls.clear()
        byte(flow+0x328, busy)
        word(team+44, 2 if doubles else 1)
        byte(player+16, human)
        byte(ctrl+0x58C, committed)
        word(ctrl+0xC20, key)
        word(grade, 123)
        cpu.mem_write(state+0xD08, struct.pack('>f', -0.25))
        cpu.mem_write(state+0x544, struct.pack('>f', 0.5))
        cpu.mem_write(state+0xFBA, bytes([7, 8, 9]))
        for channel in channels:
            cpu.mem_write(channel+36, bytes([5])*8)
        run(STOP, selected)
        s = Swing(key, 12, 1, committed, 3, 0.5, grade=123)
        a = interrupt(s, busy, selected, doubles, after_zone, human, -0.25, aiming)
        expected = [addr for addr, active in [(ZONE, a.zone), (NOTIFY, a.notify), (COPY, a.copy),
                                              (PLAN, a.plan), (CHECK, a.plan), (RELEASE, a.release)] if active]
        if (calls != expected or cpu.mem_read(state+0xFBA, 3) != bytes([a.receiver, 8, a.notify])
                or cpu.mem_read(ctrl+0x58C, 1) != bytes([s.committed])
                or cpu.mem_read(grade, 4) != struct.pack('>I', s.grade)
                or cpu.mem_read(state+0x544, 4) != struct.pack('>f', s.timing)
                or any(cpu.mem_read(ch+36, 8) != bytes([0 if a.clear else 5])*8 for ch in channels)):
            raise AssertionError((key, busy, selected, doubles, after_zone, human, committed, aiming, calls, expected))
        cases += 1
    print(f'{cases} interrupt traces and state writes matched')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'interrupt.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/shot_select.c'), '-lm', '-o', str(path)], check=True)
        check(ct.CDLL(str(path)))
