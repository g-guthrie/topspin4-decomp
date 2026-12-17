#!/usr/bin/env python3
"""Replay Swing's recursive qualifier index with preallocated vectors."""
import ctypes as ct
import hashlib
from pathlib import Path
import random
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from check_swing_signal import SHA256
from decomp_survey import Image

BUILD = 0x886D9AB8
QUERY = 0x886CF1E0
BLOCKS = [(QUERY, 0x31C), (BUILD, 0xDC), (0x886C4058, 0x5C), (0x886D7DB8, 0x268),
          (0x886C9808, 0xE0), (0x882630A0, 0x60), (0x88263730, 0xF4),
          (0x88265FD0, 0xF0), (0x882678F8, 0x150), (0x88269028, 0xB4),
          (0x882690E0, 0xE4), (0x882691C8, 0x148), (0x88269310, 0x110),
          (0x8856AC4C, 0x9C)]


class Clip(ct.Structure):
    _fields_ = [('id', ct.c_uint32), ('q', ct.c_uint32 * 46), ('frames', ct.c_float),
                ('phase', ct.c_float), ('mirror', ct.c_uint8), ('max_count', ct.c_int)]


class Run(ct.Structure):
    _fields_ = [('value', ct.c_uint32), ('first', ct.c_uint16), ('end', ct.c_uint16)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    pages = {page for addr, n in BLOCKS for page in range(addr & ~4095, addr+n, 4096)}
    for page in pages | {0x88262000, 0x88D45000, 0x88613000, 0x88562000, 0x88565000}:
        cpu.mem_map(page, 4096)
    for addr, n in BLOCKS:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, n)))

    buffers = []
    result, output = 0x10500, 0x1C000

    def service(cpu, address, size, data):
        a, b, c = [cpu.reg_read(ppc.UC_PPC_REG_3+i) for i in range(3)]
        if address == 0x88613570:
            if b > 1024 or c not in (2, 4):
                raise ValueError((b, c))
            cpu.reg_write(ppc.UC_PPC_REG_3, 0x18000 if c == 2 else 0x19000)
        elif address == 0x88265380:  # reserve the two temporary range vectors
            base = buffers.pop()
            cpu.mem_write(a, struct.pack('>III', base, base, base+4096))
        elif address == 0x88262F70:  # resize the preallocated ID output
            if a != result or b > 1024:
                raise ValueError((a, b))
            word(result+4, output+2*b)
        elif address == 0x88562DC0:
            cpu.mem_write(a, bytes(cpu.mem_read(b, c)))
        cpu.reg_write(ppc.UC_PPC_REG_PC, cpu.reg_read(ppc.UC_PPC_REG_LR))

    for address in (0x88613570, 0x88562DC0, 0x885651F8, 0x88265380, 0x88262F70):
        cpu.hook_add(uc.UC_HOOK_CODE, service, None, address, address)

    heap_calls = []

    def record_heap(cpu, address, size, data):
        heap_calls.append(address)

    cpu.hook_add(uc.UC_HOOK_CODE, record_heap, None, 0x882690E0, 0x882690E0)
    obj, table, root, levels, scratch = 0x10000, 0x10100, 0x10200, 0x10300, 0x10400
    values, spans, ids, rows = 0x11000, 0x12000, 0x13000, 0x14000
    for address, value in [(obj, levels), (obj+48, ids), (scratch, 0x16000),
                           (scratch+12, 0x17000), (table+12, 3), (table+132, rows-table-132)]:
        word(address, value)

    def replay(data, cols):
        n = len(data)
        word(obj+4, len(cols))
        for i, col in enumerate(cols):
            word(levels+8*i, col)
        for off, base in [(24, values), (36, spans)]:
            cpu.mem_write(obj+off, struct.pack('>III', base, base, base+4096))
        for i, row in enumerate(data):
            cpu.mem_write(rows+12*i, struct.pack('>3I', *row))
            cpu.mem_write(ids+2*i, struct.pack('>H', i))
        word(root, n)
        for reg, val in [(1, 0x1FF00), (3, obj), (4, table), (5, root), (6, 0), (7, scratch)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        stop = 0x886D9FF0
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(BUILD, stop, count=2000000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))

        def read(addr, fmt):
            return struct.unpack(fmt, cpu.mem_read(addr, struct.calcsize(fmt)))

        count = (read(obj+40, '>I')[0] - spans)//4
        if read(obj+28, '>I')[0] != values+4*count:
            raise RuntimeError('Inconsistent run vectors')
        return (read(root, '>HH'), [(*read(values+4*i, '>I'), *read(spans+4*i, '>HH'))
                                    for i in range(count)], list(read(ids, f'>{n}H')) if n else [])

    def query(include, exclude):
        # The builder's caller normally puts the root range at object+0x14.
        cpu.mem_write(obj+20, bytes(cpu.mem_read(root, 4)))
        buffers[:] = [0x1A000, 0x1B000]
        cpu.mem_write(result, struct.pack('>III', output, output, output+2048))
        cpu.mem_write(0x10600, struct.pack('>3I', *include))
        cpu.mem_write(0x10700, struct.pack('>3I', *exclude))
        for reg, val in [(1, 0x1FF00), (3, obj), (4, result), (5, 0x10600), (6, 0x10700)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        stop = 0x886D9FF0
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(QUERY, stop, count=200000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop or buffers:
            raise RuntimeError('Unexpected query exit')
        end, = struct.unpack('>I', cpu.mem_read(result+4, 4))
        size = end - output
        return list(struct.unpack(f'>{size//2}H', cpu.mem_read(output, size))) if size else []

    return replay, query, heap_calls


def skewed_rows(n):
    # Force the median pivot to be the second smallest remaining value.
    order = list(range(n))
    keys = list(range(n))
    first = 0
    while n-first > 16:
        mid = (first+n)//2
        keys[order[first]] = first
        keys[order[mid]] = first+1
        order[first+1], order[mid] = order[mid], order[first+1]
        first += 2
    for j in range(first, n):
        keys[order[j]] = j
    return [(k, 0, 0) for k in keys]


def main():
    replay, query, heap_calls = machine()
    rng = random.Random(BUILD)
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'index.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/anim_select.c'), '-lm', '-o', str(lib)], check=True)
        dll = ct.CDLL(str(lib))
        build = dll.as_build_index
        lookup = dll.as_query_index
        lookup.argtypes = [ct.POINTER(Run), ct.c_int, ct.c_int, ct.POINTER(ct.c_uint16), ct.c_int,
                           ct.POINTER(ct.c_uint32), ct.POINTER(ct.c_uint32), ct.c_int,
                           ct.POINTER(ct.c_uint16)]
        masks = [(0, 0, 0), (1, 2, 4), (3, 0, 1), (0x80000000, 3, 0xFFFFFFFF)]
        queries = 0
        build.argtypes = [ct.POINTER(Clip), ct.c_int, ct.POINTER(ct.c_int), ct.c_int,
                          ct.POINTER(ct.c_uint16), ct.POINTER(Run), ct.c_int, ct.POINTER(ct.c_int)]
        cases = 0
        for n in (0, 1, 2, 8, 15, 16, 17, 18, 31, 32, 33, 64, 127):
            samples = [[(1, 1, 1)]*n, [(n-i, i, i%4) for i in range(n)],
                         [(i%2, i%3, i%5) for i in range(n)],
                         [tuple(rng.choice([0, 1, 2, 0x80000000, 0xFFFFFFFF]) for _ in range(3))
                          for i in range(n)]]
            if n == 127:
                samples.append(skewed_rows(n))
            for data in samples:
                clips = (Clip*n)()
                for i, row in enumerate(data):
                    clips[i].q[:3] = row
                for cols in [(0,), (2, 0), (1, 0, 2)]:
                    expected = replay(data, cols)
                    runs, ids = (Run*1024)(), (ct.c_uint16*n)()
                    root = ct.c_int()
                    count = build(clips, n, (ct.c_int*len(cols))(*cols), len(cols), ids,
                                  runs, len(runs), root)
                    actual = ((0, root.value), [(r.value, r.first, r.end) for r in runs[:count]], list(ids))
                    if actual != expected:
                        raise AssertionError((cases, cols, actual, expected))
                    cases += 1
                    for include in masks:
                        for exclude in masks:
                            selected = query(include, exclude)
                            words = ct.c_uint32 * 3
                            out = (ct.c_uint16*n)()
                            size = lookup(runs, count, root.value, ids, n, words(*include),
                                          words(*exclude), len(cols), out)
                            if size != len(selected) or list(out[:size]) != selected:
                                raise AssertionError((cases, include, exclude, selected, size, list(out)))
                            queries += 1
        if not heap_calls:
            raise AssertionError('Heap fallback not reached')
        print(f'{queries} ordered qualifier queries matched')
        print(f'{cases} qualifier indexes and clip permutations matched, {len(heap_calls)} heap calls')


if __name__ == '__main__':
    main()
