#!/usr/bin/env python3
"""Replay shot grade resolution and evaluation selection with synthetic tables."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile
import zlib

from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

START = 0x886629C8
GRADES = [zlib.crc32(name.encode()) for name in
          ('VeryGood', 'Good', 'Normal', 'Bad', 'VeryBad', 'Medium', 'Unknown')]
U = ct.c_uint32
F = ct.c_float


class Input(ct.Structure):
    _fields_ = [(n, U) for n in ('shot', 'power', 'control')]
    _fields_ += [(n, ct.c_int) for n in ('phase', 'serving', 'team', 'receiver', 'slot')]


class Resolution(ct.Structure):
    _fields_ = [('power', F*10), ('aim', F*20), ('error', F*10), ('config', U), ('ret', U)]


class Serve(ct.Structure):
    _fields_ = [('values', F*5), ('config', U)]


class Block(ct.Structure):
    _fields_ = [('serve', Serve), ('power', F*2), ('aim', F*4), ('error', F*2),
                ('config', U), ('shot', U), ('pf', F), ('cf', F)]


def machine():
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    for addr, size in [(START, 0x198), (0x8826DD20, 0x234), (0x8865AC08, 0x88),
                       (0x8856AC78, 0x70), (0x8814B910, 4)]:
        if addr != 0x8814B910:
            cpu.mem_map(addr & ~4095, 4096)
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))

    ctx, player, state, match, flow = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    team, shot, template, resolution, keys = 0x15000, 0x16000, 0x16100, 0x17000, 0x18000
    for addr, v in [(ctx, player), (ctx+4, state), (ctx+16, keys), (player+72, match),
                    (player+76, team), (match+48, flow), (team+36, team+256), (shot+4, template)]:
        word(addr, v)

    def replay(inp, stroke, serve, table, block, index):
        for addr, v in [(state+0x3B4, inp.power), (state+0x3B8, inp.control),
                        (flow+168, inp.serving), (team+40, inp.team), (team+440, inp.receiver),
                        (player+24, inp.slot), (template+136, inp.shot),
                        (shot+16, resolution if stroke else 0), (template+16, 240 if serve else -1),
                        (ctx+20, keys+4*len(table)), (ctx+256, -1)]:
            word(addr, v)
        cpu.mem_write(flow+810, bytes([inp.phase]))
        if stroke:
            cpu.mem_write(resolution, struct.pack('>40fII', *stroke.power, *stroke.aim, *stroke.error,
                                                  stroke.config, stroke.ret))
        if serve:
            cpu.mem_write(template+256, struct.pack('>5fI', *serve.values, serve.config))
        for i, key in enumerate(table):
            ptr = keys+256+32*i
            word(keys+4*i, ptr)
            word(ptr+16, key)
        before = bytearray(b'\xA5'*0x188)
        cpu.mem_write(state+0x66C, bytes(before))
        for reg, value in [(1, 0x1FF00), (3, ctx), (4, shot)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, value)
        end = 0x88662FF0
        cpu.reg_write(ppc.UC_PPC_REG_LR, end)
        cpu.emu_start(START, end, count=800)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
            raise RuntimeError('Unexpected grade exit')
        struct.pack_into('>5fI8fI', before, 0x38, *block.serve.values, block.serve.config,
                         *block.power, *block.aim, *block.error, block.config)
        struct.pack_into('>I', before, 0xA0, block.shot)
        struct.pack_into('>2f', before, 0x12C, block.pf, block.cf)
        after = cpu.mem_read(state+0x66C, len(before))
        selected, = struct.unpack('>I', cpu.mem_read(ctx+256, 4))
        if before != after or selected != (0 if index < 0 else keys+256+index*32):
            raise AssertionError((inp.power, inp.control, index, selected,
                                  [hex(i) for i in range(len(before)) if before[i] != after[i]]))
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'grades.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/shot_select.c'), '-lm', '-o', str(path)], check=True)
        fill = ct.CDLL(str(path)).ts4_fill_shot
        fill.argtypes = [ct.POINTER(Block), ct.POINTER(Input), ct.POINTER(Resolution),
                         ct.POINTER(Serve), ct.POINTER(U), ct.c_int]
        stroke = Resolution(tuple(range(1, 11)), tuple(range(11, 31)), tuple(range(31, 41)), 1, 2)
        serve = Serve((1, 2, 3, 4, 5), 3)
        cases = 0
        for power, control, phase, team, slot, table in product(
                GRADES, GRADES, range(2), range(2), range(2), [(), (4,), (2, 1, 2, 3, 1, 0xA5A5A5A5)]):
            inp = Input(0x12345678, power, control, phase, 0, team, 1, slot)
            for row, special in [(stroke, None), (None, serve), (None, None)]:
                block = Block()
                ct.memset(ct.byref(block), 0xA5, ct.sizeof(block))
                idx = fill(block, inp, row, special, (U*len(table))(*table), len(table))
                replay(inp, row, special, table, block, idx)
                cases += 1
        print(f'{cases} shot blocks and evaluation pointers matched')


if __name__ == '__main__':
    main()
