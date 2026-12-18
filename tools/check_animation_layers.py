#!/usr/bin/env python3
"""Replay the shared layer fallback and the paired writer's empty-stack path."""
from itertools import product
import struct

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

QUEUE, HOST, LIST, ITEMS, OUT, KIND, TREE, DATA = range(0x10000, 0x18000, 4096)
FALLBACK, SINGLE, PAIR, EXIT = 0x886E0328, 0x886E08E8, 0x886E4B70, 0x886E5FF0


def check():
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    for page in [0x886E0000, 0x886E4000, 0x886E5000, 0x8856A000, 0x88265000]:
        cpu.mem_map(page, 4096)
    for addr, size in [(FALLBACK, 0x118), (SINGLE, 0x35C), (PAIR, 0x498),
                       (0x8856AC5C, 0x88), (0x88265938, 0x78)]:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))

    def read(addr):
        return struct.unpack('>I', cpu.mem_read(addr, 4))[0]

    def run(start, *args):
        trace.clear()
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1F000)
        for i, arg in enumerate(args, 3):
            cpu.reg_write(ppc.UC_PPC_REG_0+i, arg)
        cpu.reg_write(ppc.UC_PPC_REG_LR, EXIT)
        cpu.emu_start(start, EXIT, count=1500)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != EXIT:
            raise RuntimeError('Unexpected layer writer exit')

    trace = []

    def observe(cpu, addr, size, count):
        args = [cpu.reg_read(ppc.UC_PPC_REG_0+i) for i in range(3, 3+count)]
        if addr == 0x886E03D8:
            args[1] = read(args[1])
        trace.append((addr, *args))
        if addr != SINGLE:
            cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    for addr, count in [(0x886E03D8, 2), (0x886E03EC, 2), (0x886E0414, 2),
                        (0x886E0434, 7), (SINGLE, 4)]:
        cpu.hook_add(uc.UC_HOOK_CODE, observe, count, addr, addr)
    word(QUEUE+0x2C, HOST)
    word(HOST+0x5C, LIST)
    cpu.mem_write(HOST+0x18, struct.pack('>f', 5))
    cases = 0
    for depth in range(5):
        for layers in product([(4, 0xFFFF), (5, 0xFFFF), (6, 0xFFFF), (6, 27)], repeat=depth):
            word(HOST+0x60, LIST+4*depth)
            for i, (time, clip) in enumerate(layers):
                item = ITEMS+256*i
                word(LIST+4*i, item)
                word(item+4, item+128)
                word(item+136, item+160)
                cpu.mem_write(item+172, struct.pack('>H', clip))
                cpu.mem_write(item+36, struct.pack('>f', time))
                word(item+108, OUT+48*i)
            run(FALLBACK, QUEUE, OUT, KIND, 3, DATA+20, DATA+24, 77)
            expected = []
            left = depth
            while left and layers[left-1] == (6, 0xFFFF):
                left -= 1
                expected.extend([(0x886E03D8, QUEUE+60, OUT+48*left),
                                 (0x886E03EC, HOST, ITEMS+256*left)])
            expected.extend([(0x886E0414, HOST, 77),
                             (0x886E0434, QUEUE, OUT, KIND, 3, DATA+20, DATA+24, 0)])
            if trace != expected or read(HOST+0x60) != LIST+4*left:
                raise AssertionError((layers, trace, expected))
            cases += 1
    print(f'{cases} layer suffixes, release orders and fallback calls matched')

    # Run both writers and the real group lookup with an empty group table.
    word(HOST+0x60, LIST)
    word(QUEUE+0x28, DATA)
    word(QUEUE+0x34, TREE)
    word(TREE+24, KIND)
    word(KIND+0x74, 0)
    cpu.mem_write(OUT, b'\xA5'*96)
    run(PAIR, QUEUE, KIND, 3, OUT, OUT+48)
    if trace != [(SINGLE, QUEUE, KIND, 3, OUT)] or read(QUEUE+56) != 0:
        raise AssertionError(trace)
    for slot in (OUT, OUT+48):
        if cpu.mem_read(slot+44, 2) != bytes(2):
            raise AssertionError('Stale output flags')
    print('Empty stack delegated to single writer and missing group left both slots invalid')


if __name__ == '__main__':
    check()
