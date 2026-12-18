#!/usr/bin/env python3
"""Replay the incoming-ball block of Swing 88695640 on synthetic predictions."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_ranking import ROOT, Vectors
from check_movement_miss import setup
from check_receiver_idle import Sample
from decomp_survey import Image
from fn_equiv import vec_decode

START, END, SKIP, CALLBACK = 0x8869565C, 0x88695898, 0x88695AC8, 0x886957AC


class Input(ct.Structure):
    _fields_ = [(n, ct.c_int32) for n in ('tick', 'clip', 'current')] + [('side', ct.c_uint32)]
    _fields_ += [(n, ct.c_float) for n in ('launch', 'value', 'team')]
    _fields_ += [(n, ct.c_uint8) for n in ('serving', 'classic', 'advanced', 'baseline', 'smash', 'playing')]


class Output(ct.Structure):
    _fields_ = [('origin', ct.c_float*3)]
    _fields_ += [(n, ct.c_float) for n in ('value', 'team', 'sample', 'speed', 'elapsed')]
    _fields_ += [('flag', ct.c_uint8)]


def machine(extra=(), stop=END):
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    vectors = Vectors(cpu)
    blocks = [(START, stop-START), (0x8866FC18, 80), (0x8865E730, 80), *extra]
    for page in {p for a, size in blocks for p in range(a & ~4095, a+size, 4096)}:
        cpu.mem_map(page, 4096)
    for base, size in blocks:
        for addr in range(base, base+size, 4):
            opcode, = image.words(addr, 4)
            word(addr, opcode)
            insn = vec_decode(opcode)
            if insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)
    for off in [0x390, 0x468]:
        addr = 0x880D0F70+off
        word(addr, image.words(addr, 4)[0])
    ctx, pc, state, team, clip = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    world, pred, ball, samples, link, obj = 0x15000, 0x16000, 0x17000, 0x18000, 0x19000, 0x1A000
    for addr, value in [(ctx, pc), (ctx+4, state), (pc+116, state), (pc+76, team),
                        (team+36, team+256), (pc+132, clip), (pc+184, link), (pc+192, obj),
                        (obj, obj+256), (world+32, ball), (world+36, pred), (pred+1440, samples),
                        (link+136, link+256), (link+256+1440, samples+512),
                        (link+256+1444, samples+608), (link+256+1468, 1)]:
        word(addr, value)
    visits = []

    def hook(cpu, addr, size, _):
        if addr == SKIP:
            cpu.reg_write(ppc.UC_PPC_REG_PC, END)
            return
        args = [cpu.reg_read(ppc.UC_PPC_REG_0+i) for i in range(3, 9)]
        visits.append(args)
        cpu.mem_write(args[3], struct.pack('>f', callback_value))
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    for a in ((CALLBACK, SKIP) if stop == END else (CALLBACK,)):
        cpu.hook_add(uc.UC_HOOK_CODE, hook, None, a, a)

    callback_value = 0

    def replay(x, flag, data, values):
        nonlocal callback_value
        callback_value = x.value
        vectors.vr.clear()
        visits.clear()
        word(pred+1444, samples+48*len(data))
        word(team+256+176, x.side)
        cpu.mem_write(team+256+100, struct.pack('>f', x.team))
        cpu.mem_write(clip+16, struct.pack('>iB', x.clip, x.playing))
        word(samples+512+48+36, x.current)
        cpu.mem_write(state+0xE30, struct.pack('>f', x.launch))
        for off, value in [(0x57D, flag), (0x5D8, x.serving), (0x407, x.classic),
                           (0x408, x.advanced), (0x574, x.baseline), (0x5DA, x.smash)]:
            cpu.mem_write(state+off, bytes([value]))
        for i, sample in enumerate(data):
            cpu.mem_write(samples+48*i, struct.pack('>9fi', *sample.pos, 1, *sample.vel, 999,
                                                  values[i], sample.tick))
        for addr, n in [(ball+0x340, 4), (state+0x764, 4), (state+0x7D8, 1)]:
            cpu.mem_write(addr, struct.pack('>f', -77)*n)
        for reg, val in [(1, 0x1F000), (3, ctx), (4, state+0x66C), (5, world), (6, x.tick)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        cpu.emu_start(START, stop, count=2500)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError('Unexpected exit')
        origin = struct.unpack('>4f', cpu.mem_read(ball+0x340, 16))
        result = (*origin[:3], *struct.unpack('>4f', cpu.mem_read(state+0x764, 16)),
                  *struct.unpack('>f', cpu.mem_read(state+0x7D8, 4)), cpu.mem_read(state+0x57D, 1)[0])
        if visits:
            i = x.tick - data[0].tick
            if visits != [[obj, samples+48*i, link, 0x1F060, state, x.tick]] or origin[3] != 1:
                raise AssertionError((visits, origin))
        return result, bool(visits)
    return replay, cpu, word, image


def main(lib):
    replay, *_ = machine()
    fill = lib.ts4_contact_inputs
    fill.argtypes = [ct.POINTER(Output), ct.POINTER(Input), ct.POINTER(Sample),
                     ct.POINTER(ct.c_float), ct.c_int]
    data = (Sample*3)(Sample(100, (-900, 8, 1), (0, 0, 0)), Sample(101, (-899, 7, 2), (3, 4, 0)),
                      Sample(102, (900, 6, 3), (2, -3, 6)))
    values = (ct.c_float*3)(-3, 5, 7)
    cases = latched = 0
    for mask, side, launch, clip, tick in product(range(128), [0, 0xA2EDA1E7], [-600, -599, -598],
                                                  [110, 120, 130], [99, 100, 101, 102, 103]):
        x = Input(tick, clip, 120, side, launch, 0.25, -0.75, *((mask >> j) & 1 for j in range(6)))
        flag = mask >> 6
        out = Output((-77,)*3, -77, -77, -77, -77, -77, flag)
        rows = data if tick != 99 or clip != 110 else (Sample*0)()
        idx = fill(out, x, rows, values, len(rows))
        expected, called = replay(x, flag, rows, values)
        actual = (*out.origin, out.value, out.team, out.sample, out.speed, out.elapsed, out.flag)
        if expected != actual or idx != (tick-100 if called else -1):
            raise AssertionError((mask, side, launch, clip, tick, expected, actual, idx))
        cases += 1
        latched += out.flag and not flag
    print(f'{cases} incoming shot comparisons matched, {latched} new flag writes')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'contact.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/timing.c'), '-lm', '-o', str(path)], check=True)
        main(ct.CDLL(str(path)))
