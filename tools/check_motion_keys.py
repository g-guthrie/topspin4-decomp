#!/usr/bin/env python3
"""Compare motion-key clipping, compaction, world segments and bounding boxes."""
import ctypes as ct
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_sweep import ROOT, Vec, sweep_cpu

Pair = Vec * 2
START, END = 0x886D7D08, 0x886D7FF0


class Layer(ct.Structure):
    _fields_ = [('times', ct.POINTER(ct.c_float)), ('count', ct.c_int), ('points', ct.POINTER(Vec))]


class Key(ct.Structure):
    _fields_ = [('id', ct.c_uint32), ('span', ct.c_float*2), ('time', ct.c_float*2),
                ('layer', ct.c_uint8), ('event', ct.c_uint8), ('row', ct.c_uint8), ('flags', ct.c_uint8)]


def machine():
    cpu, vectors, word = sweep_cpu([(START, START+0x60), (0x886CECE0, 0x886CEEBC),
                                    (0x886CB970, 0x886CBA80), (0x886C6920, 0x886C6AE0),
                                    (0x886C5770, 0x886C581C), (0x886C9688, 0x886C9710),
                                    (0x8856AC60, 0x8856ACE8)])
    ctx, owner, state, obj = 0x10000, 0x10100, 0x11000, 0x12000
    keys, segments, boxes, table = 0x13000, 0x14000, 0x15000, 0x16000
    for addr, value in [(ctx, owner), (ctx+8, obj), (owner+20, state), (obj+4, owner),
                        (obj+8, keys), (obj+20, segments), (obj+32, boxes),
                        (state+0x38C, table-state-0x38C)]:
        word(addr, value)
    calls = []

    def service(cpu, address, size, _):
        calls.append(address)
        if address == 0x886C96B4:
            word(obj+36, boxes+32*cpu.reg_read(ppc.UC_PPC_REG_4))
        cpu.reg_write(ppc.UC_PPC_REG_PC, address+4)

    # Supply the layer walk's key records and pre-sized vector storage.
    for addr in [0x886D7D40, 0x886CED78, 0x886C96B4]:
        cpu.hook_add(uc.UC_HOOK_CODE, service, None, addr, addr)

    def replay(data, layers, origin, frame, previous):
        calls.clear()
        vectors.vr.clear()
        word(ctx+60, previous)
        word(state+0x3FC, frame)
        word(state+0x398, len(layers))
        cpu.mem_write(state+144, struct.pack('>4f', *origin, 999))
        word(obj+12, keys+24*len(data))
        word(obj+24, segments+32*len(data))
        word(obj+36, boxes)
        cpu.mem_write(segments, bytes(32*len(data)))
        for i, k in enumerate(data):
            cpu.mem_write(keys+24*i, struct.pack('>I4f4B', k.id, *k.span, *k.time,
                                                k.layer, k.event, k.row, k.flags))
        for i, layer in enumerate(layers):
            row, pts, times = table+48*i, 0x17000+1024*i, 0x18000+256*i
            word(row, pts-row)
            word(row+4, layer.count)
            word(row+24, times-row-24)
            word(row+28, layer.count)
            for j in range(layer.count):
                cpu.mem_write(times+4*j, struct.pack('>f', layer.times[j]))
            for j in range(64):
                cpu.mem_write(pts+16*j, struct.pack('>4f', *layer.points[j]))
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1FF00)
        cpu.reg_write(ppc.UC_PPC_REG_3, ctx)
        cpu.reg_write(ppc.UC_PPC_REG_LR, END)
        cpu.emu_start(START, END, count=30000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))

        def read(addr, fmt):
            return struct.unpack(fmt, cpu.mem_read(addr, struct.calcsize(fmt)))

        if read(ctx+60, '>i')[0] != frame:
            raise AssertionError('Incorrect cached frame')
        if frame == previous:
            if calls or read(obj+36, '>I')[0] != boxes:
                raise AssertionError(('unexpected rebuild', calls))
            return None
        if calls != [0x886D7D40, 0x886CED78, 0x886C96B4]:
            raise AssertionError(('unexpected call order', calls))
        n = (read(obj+12, '>I')[0]-keys)//24
        if read(obj+24, '>I')[0] != segments+32*n or read(obj+36, '>I')[0] != boxes+32*n:
            raise AssertionError((calls, n))
        return [(read(keys+24*i, '>I4f4B'), read(segments+32*i, '>8f'), read(boxes+32*i, '>8f'))
                for i in range(n)]
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'motion.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        run = ct.CDLL(str(lib)).sc_motion_keys
        run.argtypes = [ct.POINTER(Key), ct.c_int, ct.POINTER(Layer), ct.c_int, ct.POINTER(ct.c_float),
                        ct.c_int32, ct.POINTER(Pair), ct.POINTER(Pair)]
        cases = kept = 0
        for count, frame, layer, times in itertools.product(
                (0, 1, 4, 56, 64), (-8, 0, 100), (0, 1, 255),
                [(-1, 0), (0, 8), (2, 2), (3, 7), (112, 125), (0, 180), (9, 3)]):
            layers = (Layer*2)()
            for i, size in enumerate([count, 5]):
                points = (Vec*64)(*(Vec(j+i, -j, j%3, 999) for j in range(64)))
                layers[i] = Layer((ct.c_float*size)(*(2*j+i for j in range(size))), size, points)
            origin = (ct.c_float*3)(1, -2, 4)
            data = (Key*4)(Key(1, (0, 16), times, layer, 1, 2, 3),
                           Key(2, (1, 2), (20, 21), 1), Key(3, (9, 4), (0, 4), 0),
                           Key(4, (3, 5), (1, 9), 1))
            expected = replay(data, layers, origin, frame, frame-1)
            replay(data, layers, origin, frame, frame)
            segments, boxes = (Pair*4)(), (Pair*4)()
            n = run(data, 4, layers, 2, origin, frame, segments, boxes)
            actual = [((k.id, *k.span, *k.time, k.layer, k.event, k.row, k.flags),
                       (*segments[i][0], *segments[i][1]), (*boxes[i][0], *boxes[i][1]))
                      for i, k in enumerate(data[:n])]
            if actual != expected:
                raise AssertionError((count, frame, layer, times, actual, expected))
            cases += 1
            kept += n
        print(f'{cases} motion builds, {kept} retained keys and {cases} unchanged frames matched')


if __name__ == '__main__':
    main()
