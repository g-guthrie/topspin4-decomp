#!/usr/bin/env python3
"""Check the movement miss predicates against the local Swing image.

Run the scalar PPC instructions, including the side branches, position
helper and range evaluator. Model the VMX128 transfers of the X lane.
The signed depth probe result is an input, not checked by this harness.
"""
import ctypes as ct
import hashlib
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import Inputs, PLAN, PLAYER, STATE, TUNE, RALLY, SAMPLE, STACK, setup
from check_swing_signal import ROOT, SHA256
from decomp_survey import Image

MIRROR = 0xA2EDA1E7
RAMP = TUNE + 0x428
KEYS = ((0, 10, 20, 40), (10, 30, 40, 50))


class Curve(ct.Structure):
    _fields_ = [('keys', ct.POINTER(ct.c_float)), ('count', ct.c_int)]


def spatial_machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    for start, end in [(0x8866BEE0, 0x8866BFB0), (0x886986D0, 0x886987C4),
                       (0x8865EC70, 0x8865ECE0), (0x881899D8, 0x88189AAC)]:
        if start != 0x886986D0:  # already mapped by the caller test
            cpu.mem_map(start & ~4095, 4096)
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, end-start)))
    # setup() loads through +0x2ff. Include the proximity threshold at +0x364.
    word(0x880D12D4, image.words(0x880D12D4, 4)[0])
    word(SAMPLE + 0x220, SAMPLE)
    word(RAMP, 16)
    word(RAMP + 4, len(KEYS))
    for i, key in enumerate(KEYS):
        cpu.mem_write(RAMP + 16 + i * 16, struct.pack('>4f', *key))

    def copy_x(machine, addr, size, spec):
        src, dst, resume = spec
        machine.mem_write(dst, bytes(machine.mem_read(src, 4)))
        machine.reg_write(ppc.UC_PPC_REG_PC, resume)

    # Relative to the incoming sp, the reach helper reserves 128 bytes.
    # Its position helper spills X at sp-16 and its negation at sp-32.
    sp = STACK - 128
    for addr, spec in [
        (0x8866BF18, (SAMPLE+0x40, STACK-32, 0x8866BF20)),
        (0x8866BF40, (STACK-48, STACK-32, 0x8866BF64)),
        (0x8866BF84, (STATE+0x8E0, STACK-16, 0x8866BF8C)),
        (0x8865EC8C, (STATE+0x8E0, sp-16, 0x8865EC94)),
        (0x8865ECB8, (sp-32, sp-16, 0x8865ECD8)),
        (0x8865ECD8, (sp-16, sp+0x50, 0x8865ECDC)),
    ]:
        cpu.hook_add(uc.UC_HOOK_CODE, copy_x, spec, addr, addr)

    def probe(machine, addr, size, user):
        bits, = struct.unpack('>Q', machine.mem_read(PLAN+0x400, 8))
        machine.reg_write(ppc.UC_PPC_REG_FPR1, bits)
        machine.reg_write(ppc.UC_PPC_REG_PC, 0x88698748)

    cpu.hook_add(uc.UC_HOOK_CODE, probe, None, 0x88698740, 0x88698740)
    return cpu, word


def run(cpu, start, stop):
    cpu.reg_write(ppc.UC_PPC_REG_1, STACK)
    cpu.reg_write(ppc.UC_PPC_REG_3, PLAN)
    cpu.reg_write(ppc.UC_PPC_REG_4, RAMP)
    cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
    cpu.emu_start(start, stop, count=256)
    if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
        raise RuntimeError('Unexpected exit from spatial predicate')
    return cpu.reg_read(ppc.UC_PPC_REG_3) & 255


def main():
    cpu, word = spatial_machine()
    data = (ct.c_float * 8)(*KEYS[0], *KEYS[1])
    curve = Curve(data, len(KEYS))
    cases = 0
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'space.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-fPIC', '-shared',
                        str(ROOT / 'ref/gameplay/movement.c'), str(ROOT / 'ref/gameplay/player.c'),
                        '-lm', '-o', str(path)], check=True)
        space = ct.CDLL(str(path)).mv_miss_space
        space.argtypes = [ct.POINTER(Inputs), ct.c_float, ct.c_float, ct.c_uint, ct.c_uint,
                          ct.c_float, ct.c_float, ct.POINTER(Curve)]
        space.restype = None
        for case in product((-150, -50, 0, 20, 40, 50, 99, 100, 150), (-100, -50, 0, 50, 100),
                            (0, MIRROR), (0, MIRROR), (199, 200, 201), (-40, -10, 0, 5, 10, 20, 40)):
            px, bx, side, team, level, depth = case
            word(STATE+0x8D0, side)
            word(RALLY+0x1B0, team)
            for addr, value in [(STATE+0x8E0, px), (SAMPLE+0x40, bx), (STATE+0xC5C, level)]:
                cpu.mem_write(addr, struct.pack('>f', value))
            cpu.mem_write(PLAN+0x400, struct.pack('>d', depth))
            expected = run(cpu, 0x8866BEE0, 0x8866BFB0), run(cpu, 0x886986D0, 0x8856ACCC)
            x = Inputs()
            space(ct.byref(x), *case, ct.byref(curve))
            actual = x.near_mirrored_x, x.reach_within_range
            if expected != actual:
                raise SystemExit(f'{case}: PPC {expected}, C {actual}')
            cases += 1
    print(f'{cases} position, side and depth combinations matched both PPC predicates')


if __name__ == '__main__':
    main()
