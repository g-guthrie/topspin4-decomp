#!/usr/bin/env python3
"""Replay the context gate and queue dispatch up to the clip writers and trim."""
from itertools import product
import struct

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

QUEUE, PC, STATE, KIND, CONFIG, TABLE = range(0x10000, 0x16000, 4096)
START, EXIT = 0x886BF1C0, 0x886BFFF0
EXEMPT, RUSH = 0x13F624D9, 0x550171D1
BASELINE, VOLLEY = 0x0F6FB110, 0x71198650


def check():
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    for page in [0x886BE000, 0x886BF000, 0x8866F000, 0x8856A000]:
        cpu.mem_map(page, 4096)
    for addr, size in [(START, 0x9C), (0x886BEEE8, 0x2CC), (0x8866FB60, 0xB4), (0x8856AC68, 0x7C)]:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))

    def reg(i):
        return cpu.reg_read(ppc.UC_PPC_REG_0+i)

    calls = []

    def observe(cpu, addr, size, _):
        if addr == 0x886BF224:
            calls.append(('request', reg(4)))
            return
        if addr == 0x886BEFE8:
            calls.append(('clamp', reg(5)))
        elif addr in (0x886BF094, 0x886BF168):
            slots = [reg(6)] if addr == 0x886BF094 else [reg(6), reg(7)]
            calls.append(('write', reg(5), *slots))
            for slot in slots:
                cpu.mem_write(slot+0x2D, bytes([accepted]))
        else:
            calls.append(('trim', reg(3)))
            # Simulate a context change during the update to test the final reload.
            word(STATE+0x38C, 44)
            word(STATE+0x394, BASELINE)
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    for addr in [0x886BF224, 0x886BEFE8, 0x886BF094, 0x886BF168, 0x886BF1A0]:
        cpu.hook_add(uc.UC_HOOK_CODE, observe, None, addr, addr)
    for addr, value in [(QUEUE+0x18, PC), (PC+0x74, STATE), (QUEUE+0x20, KIND),
                        (KIND+0x10, KIND+0x10-CONFIG), (CONFIG+8, 0x7653DEC8),
                        (QUEUE+0x44, TABLE), (TABLE, 16), (TABLE+4, 2), (QUEUE+0x48, TABLE+112)]:
        word(addr, value)
    cases = 0
    for kind, old, context, force, sprint, head, accepted in product(
            [EXEMPT, RUSH], [1, 2], [BASELINE, VOLLEY], [0, 1], [0, 1], [0, 19], [0, 1]):
        calls.clear()
        word(KIND, kind)
        word(QUEUE+8, old)
        word(QUEUE+12, context)
        word(STATE+0x38C, 1)
        word(STATE+0x394, VOLLEY)
        word(QUEUE+0x10, head)
        word(QUEUE+0x14, 0)
        cpu.mem_write(QUEUE+5, bytes([force]))
        cpu.mem_write(STATE+0xA2C, bytes([sprint]))
        cpu.mem_write(STATE+0xA10, struct.pack('>f', 0.75))
        cpu.mem_write(QUEUE+0x5C, bytes(20*48))
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1F000)
        cpu.reg_write(ppc.UC_PPC_REG_3, QUEUE)
        cpu.reg_write(ppc.UC_PPC_REG_LR, EXIT)
        cpu.emu_start(START, EXIT, count=600)
        request = kind != EXEMPT and (old != 1 or context != VOLLEY)
        expected = [('request', int(request))]
        if not sprint:
            expected.append(('clamp', 1))
        a, b = [QUEUE+0x5C+48*((head+i) % 20) for i in range(2)]
        if request or force:
            expected.append(('write', 1, a, b))
        else:
            if not accepted:
                b = a  # A rejected single write does not advance the cursor.
            expected.extend([('write', 1, a), ('write', 1, b)])
        expected.append(('trim', QUEUE))
        if (cpu.reg_read(ppc.UC_PPC_REG_PC) != EXIT or calls != expected
                or cpu.mem_read(QUEUE+8, 16) != struct.pack('>4I', 44, BASELINE, head, 2*accepted)
                or any(cpu.mem_read(slot+0x1C, 4) != struct.pack('>f', 0.75) for slot in (a, b))):
            raise AssertionError((kind, old, context, force, sprint, head, accepted, calls, expected))
        cases += 1
    print(f'{cases} animation queue dispatch and context reload cases matched')


if __name__ == '__main__':
    check()
