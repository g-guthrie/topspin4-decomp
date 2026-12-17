#!/usr/bin/env python3
"""Replay Swing's horizon selection, grid query, transition filter and pair writes."""
import ctypes as ct
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import ppc_const as ppc

from check_clip_sweep import ROOT, Vec, sweep_cpu
from decomp_survey import Image
from check_clip_transition import Source, Rule, START, END

BEGIN, STOP = 0x886D99A8, 0x886D99E4


class Box(ct.Structure):
    _fields_ = [('low', Vec), ('high', Vec)]


class Span(ct.Structure):
    _fields_ = [('begin', ct.c_int16), ('end', ct.c_int16)]


class Target(ct.Structure):
    _fields_ = [('column', ct.c_int), ('event', ct.c_uint16)]


class Grid(ct.Structure):
    _fields_ = [('boxes', ct.POINTER(Box)), ('targets', ct.POINTER(Target)),
                ('count', ct.c_int), ('matrix', ct.POINTER(ct.c_int16)),
                ('rows', ct.c_int), ('stride', ct.c_int), ('rules', ct.POINTER(Rule)),
                ('rule_count', ct.c_int)]


def machine():
    cpu, vectors, word = sweep_cpu([
        (BEGIN, STOP), (0x880C8FB0, 0x880C8FB4),
        (0x8856AC58, 0x8856ACE8), (0x886C9228, 0x886C93B0),
        (0x886C4190, 0x886C4278), (START, END), (0x88263730, 0x88263824)])
    image = Image(ROOT / "orig/54540859/Swing_DLL.dll")
    word(0x880D1374, image.words(0x880D1374, 4)[0])
    ctx, ids, out, pairs = 0x10000, 0x10100, 0x10200, 0x10400
    sys, grid, db, clock = 0x11000, 0x12000, 0x13000, 0x14000
    actor, rules, keys, boxes, slots = 0x15000, 0x16000, 0x17000, 0x18000, 0x19000
    stack = 0x1F000
    for addr, val in [(ctx, sys), (ctx+4, grid), (ctx+8, db), (sys+20, clock),
                      (db+8, keys), (db+12, keys+48), (db+32, boxes),
                      (grid+8, grid+256), (grid+20, slots), (grid+60, slots+256),
                      (sys+28, sys+256), (sys+264, rules), (sys+140, sys+512),
                      (sys+512, actor), (actor+108, actor+128), (actor+4, actor+256),
                      (actor+264, actor+512), (rules+20, 256-20), (rules+272, 1),
                      (rules+56, 512-56), (rules+68, 768-68), (rules+80, 1024-80),
                      (rules+512, 128), (rules+516, 0x575896F4), (out, pairs),
                      (out+8, pairs+2048), (ids, 0x1A000)]:
        word(addr, val)
    cpu.mem_write(grid+56, struct.pack('>H', 7))
    cpu.mem_write(grid+256, struct.pack('>6h', 0, 1, 1, 2, 2, 3))
    cpu.mem_write(keys+24+21, bytes([1]))
    cpu.mem_write(rules+644, bytes([5, 0]))

    def replay(mode, now, margin, key_boxes, slot_boxes, order, events):
        word(stack+80, mode)
        word(clock+0x3FC, now)
        word(out+4, pairs)
        word(ids+4, 0x1A000+2*len(order))
        cpu.mem_write(0x1A000, b''.join(struct.pack('>H', i+7) for i in order))
        cpu.mem_write(ctx+16, struct.pack('>4f', *margin))
        for addr, group in [(boxes, key_boxes), (slots+256, slot_boxes)]:
            for i, box in enumerate(group):
                cpu.mem_write(addr+32*i, struct.pack('>8f', *box.low, *box.high))
        for i, event in enumerate(events):
            cpu.mem_write(slots+12*i+8, struct.pack('>H', event))
        vectors.vr.clear()
        vectors.vr[126] = vectors.vr[127] = bytes(16)
        for reg, value in [(1, stack), (27, out), (30, ids), (31, ctx)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, value)
        cpu.emu_start(BEGIN, STOP, count=120000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != STOP:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        end, = struct.unpack('>I', cpu.mem_read(out+4, 4))
        return list(struct.iter_unpack('>HH', cpu.mem_read(pairs, end-pairs))) if end > pairs else []
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'grid.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(path)], check=True)
        collect = ct.CDLL(str(path)).sc_collect_slots
        collect.argtypes = [ct.POINTER(Grid), ct.POINTER(Span), ct.c_int, ct.POINTER(Source),
                            ct.POINTER(Box), ct.POINTER(ct.c_float), ct.c_int32, ct.c_uint32,
                            ct.POINTER(ct.c_uint16)]
        cases = 0
        samples = itertools.product(
                [0, 0x2994504E], [-1, 0, 1, 30], [0, 1], range(4), [(2, 1, 0, 2), (1, 0)])
        limits = [(0, 1, 1, 3, (0,)*256+(2,)), (0, 1, 1, 3, (1,)*255+(2, 0)),
                  (0, 1, 1, 3, (1,)*256+(2,))]
        for mode, now, pad, axis, ids in itertools.chain(samples, limits):
            keys = [Box((0, 0, 0, t), (1, 1, 1, 50)) for t in (10, 11)]
            slots = (Box*3)(*[Box((0, 0, 0, t), (1, 1, 1, t)) for t in (10, 11, 40)])
            if axis != 3:
                slots[0].low[axis] = slots[0].high[axis] = 2
            margin = Vec(*([pad]*4))
            events = (0, 1, 0)
            expected = replay(mode, now, margin, keys, slots, ids, events)
            spans = (Span*len(ids))(*(Span(i, i+1) for i in ids))
            targets = (Target*3)(*(Target(0, e) for e in events))
            grid = Grid(slots, targets, 3, (ct.c_int16*1)(0), 1, 1,
                        (Rule*1)(Rule(0x575896F4, 5, 0)), 1)
            actual = []
            for index, key in enumerate(keys):
                out = (ct.c_uint16*256)()
                src = Source(event=index)
                n = collect(grid, spans, len(ids), src, key, margin, now, mode, out)
                actual.extend((index, slot) for slot in out[:n])
            if actual != expected:
                raise AssertionError((mode, now, pad, axis, len(ids), actual[:8], expected[:8]))
            cases += 1
        print(f'{cases} ordered candidate lists matched')


if __name__ == '__main__':
    main()
