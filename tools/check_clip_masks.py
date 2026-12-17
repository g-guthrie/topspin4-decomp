#!/usr/bin/env python3
"""Compare Swing mask packing and cache invalidation with scripted callbacks."""
import ctypes as ct
import hashlib
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from check_swing_signal import SHA256
from decomp_survey import Image

START, END = 0x886CF518, 0x886CFFF0
CALLBACK, RESIZE, COPY = 0x30000, 0x881609C8, 0x88562DC0


class Bits(ct.Structure):
    _fields_ = [('include', ct.c_uint8), ('exclude', ct.c_uint8)]


class Level(ct.Structure):
    _fields_ = [('values', ct.POINTER(Bits)), ('count', ct.c_int), ('special', Bits)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    for page in [0x886CF000, 0x886C9000, 0x8856A000, 0x88D45000, CALLBACK,
                 RESIZE & ~4095, COPY & ~4095]:
        cpu.mem_map(page, 4096)
    for start, size in [(START, 0xDC), (0x886C98E8, 0x17C), (0x8856AC4C, 0x9C)]:
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, size)))
    layout, cache, desc, slot, words = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    word(layout, layout+128)
    word(layout+4, 2)
    word(cache, words)
    word(desc+8, 128-8)
    word(slot+4, slot+128)
    word(0x88D45B1C, 0x15000)
    word(0x1527C, 99)
    for level, column in enumerate((2, 0)):
        word(layout+128+8*level, column)
        word(slot+128+4*level, CALLBACK)
    calls = []
    answers = []

    def service(cpu, address, size, data):
        a, b, c, d = [cpu.reg_read(ppc.UC_PPC_REG_3+i) for i in range(4)]
        if address == CALLBACK:
            answer = answers[len(calls)]
            calls.append(b)
            cpu.mem_write(c, bytes([answer.include]))
            cpu.mem_write(d, bytes([answer.exclude]))
        elif address == RESIZE:
            if (a, b) != (cache, 4):
                raise ValueError((a, b))
        else:
            cpu.mem_write(a, bytes(cpu.mem_read(b, c)))
        cpu.reg_write(ppc.UC_PPC_REG_PC, cpu.reg_read(ppc.UC_PPC_REG_LR))

    for address in (CALLBACK, RESIZE, COPY):
        cpu.hook_add(uc.UC_HOOK_CODE, service, None, address, address)

    def replay(levels, old):
        calls.clear()
        answers.clear()
        expected = []
        for i, col in enumerate((2, 0)):
            entry = desc+128+col*16
            ptr = desc+256+i*256
            row = levels[i]
            word(entry, ptr-entry if row.count else -1)
            word(entry+4, row.count)
            for j in range(row.count):
                key = 1000+i*100+j
                word(ptr+4*j, key)
                answers.append(row.values[j])
                expected.append(key)
            answers.append(row.special)
            expected.append(99)
        cpu.mem_write(words, struct.pack('>4I', *old))
        for reg, val in [(1, 0x1FF00), (3, layout), (4, cache), (5, desc), (6, slot)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        cpu.reg_write(ppc.UC_PPC_REG_LR, END)
        cpu.emu_start(START, END, count=5000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END or calls != expected:
            raise AssertionError((calls, expected))
        return cpu.reg_read(ppc.UC_PPC_REG_3), tuple(struct.unpack('>4I', cpu.mem_read(words, 16)))
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'masks.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/anim_select.c'), '-lm', '-o', str(path)], check=True)
        update = ct.CDLL(str(path)).as_update_masks
        update.argtypes = [ct.POINTER(Level), ct.c_int, ct.POINTER(ct.c_uint32)]
        cases = 0
        for n, m, yes, no in itertools.product([0, 1, 2, 31, 32, 33], [0, 3, 32], [0, 2], [0, 255]):
            levels = (Level*2)()
            for i, count in enumerate((n, m)):
                bits = (Bits*count)(*(Bits(j%3, (i+j)%2) for j in range(count)))
                levels[i] = Level(bits, count, Bits(yes, no) if i == 0 else Bits(no, yes))
            old = (ct.c_uint32*4)()
            for change in [None, None, 0, 1, 2, 3]:
                if change is not None:
                    old[change] ^= 1
                expected = replay(levels, old)
                actual = update(levels, 2, old), tuple(old)
                if expected != actual:
                    raise AssertionError((n, m, yes, no, change, expected, actual))
                cases += 1
        print(f'{cases} mask and cache comparisons matched')


if __name__ == '__main__':
    main()
