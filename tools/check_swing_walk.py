#!/usr/bin/env python3
"""Compare Swing's reaction, rally and no-clip branches with the portable walk.

The actual registry search runs against a synthetic two-entry registry. Clip
availability is supplied at the row-loop boundary on both sides. Requires
Unicorn 2 and the local Xbox 360 Swing image.
"""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import setup, PLAN, PLAYER, STATE, TUNE, MATCH, CLOCK, RALLY, RECEIVER, STACK
from decomp_survey import Image

ROOT = Path(__file__).resolve().parents[1]
LET = 0x1B000
BRIDGE = """
#include "swing_category.h"
static int answer(void *value, uint32_t category, uint32_t level, int automatic, int window)
{
    return *(int *)value;
}
int walk(unsigned mode, int deadline, int now, int kind, int human,
         int elapsed, float reaction, int base, int result)
{
    ScInputs inputs = {.is_human = human};
    ScWalkFrame frame = {sc_rally_active(mode, deadline, now, kind), elapsed, reaction, base, 7, 0};
    ScTuning tuning;
    sc_default_tuning(&tuning);
    ScRow row = {1, 0, SC_COND_NONE, 0, 0};
    uint32_t level = 8;
    ScResult r = sc_walk_step(&frame, &row, 1, &inputs, &tuning, 1, 0, 5, 8,
                              answer, &result, &level, 1);
    return (r.row == 0) + 2 * frame.autoswung + 4 * frame.no_clip_frames;
}
"""


def main():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    for start, end in [(0x8866D930, 0x8866DA00), (0x886AFE08, 0x886B01A4)]:
        cpu.mem_map(start & ~4095, 8192)
        cpu.mem_write(start, b''.join(struct.pack('>I', x) for x in image.words(start, end-start)))
    for addr, value in {
        PLAN+0x1c: PLAYER, PLAYER+0x50: TUNE, TUNE+0x28: TUNE+0x200,
        MATCH+0x28: LET, RALLY+0x20: MATCH, PLAYER+0x98: RECEIVER+32,
        RECEIVER+8: 123, RECEIVER+24: 0xc4ceeec0, RECEIVER+28: RECEIVER+64,
        RECEIVER+64+0x24: PLAN,
    }.items():
        word(addr, value)

    in_tail = False

    def stop(machine, address, size, user):
        if address != 0x886B0124 or not in_tail:
            machine.emu_stop()

    for pc in (0x886AFEA4, 0x886B0124, 0x886B0150, 0x886B0198):
        cpu.hook_add(uc.UC_HOOK_CODE, stop, None, pc, pc)

    def run(start):
        nonlocal in_tail
        in_tail = start != 0x886AFE08
        cpu.emu_start(start, 0, count=160)
        return cpu.reg_read(ppc.UC_PPC_REG_PC)

    def original(mode, deadline, now, kind, human, elapsed, reaction, base, result):
        word(LET+0x42c, mode)
        word(LET+0x4d8, deadline)
        word(CLOCK+0x310, now)
        word(RALLY+0x168, now-elapsed)
        word(PLAN+0x10, kind)
        word(PLAN+0x40, 7)
        word(STATE+0xd04, base)
        cpu.mem_write(PLAYER+0x10, bytes([human]))
        cpu.mem_write(TUNE+0x3c0, struct.pack('>f', reaction))
        cpu.mem_write(PLAN+0x59c, bytes([0]))
        cpu.reg_write(ppc.UC_PPC_REG_1, STACK-256)
        cpu.reg_write(ppc.UC_PPC_REG_3, PLAN)
        pc = run(0x886AFE08)
        if pc not in (0x886AFEA4, 0x886B0124):
            raise RuntimeError(hex(pc))
        accepted = pc == 0x886AFEA4
        if accepted:
            cpu.reg_write(ppc.UC_PPC_REG_21, int(result >= 0))
            cpu.reg_write(ppc.UC_PPC_REG_23, int(0 < result < 8))
        # On rejection the first instruction of the tail resets the counter.
        end = run(0x886B0128 if accepted else 0x886B0124)
        if end not in (0x886B0150, 0x886B0198):
            raise RuntimeError(hex(end))
        due = cpu.mem_read(PLAN+0x59c, 1)[0]
        count = int.from_bytes(cpu.mem_read(PLAN+0x40, 4), 'big')
        return int(accepted) + 2 * due + 4 * count

    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'walk.so'
        ref = ROOT / 'ref/gameplay'
        subprocess.run(['cc', '-std=c11', '-O2', '-fPIC', '-shared', '-I', str(ref),
                        str(ref/'swing_category.c'), '-x', 'c', '-', '-lm', '-o', str(path)],
                       input=BRIDGE, text=True, check=True)
        walk = ct.CDLL(str(path)).walk
        walk.argtypes = [ct.c_uint] + [ct.c_int]*5 + [ct.c_float, ct.c_int, ct.c_int]
        cases = 0
        for case in product((0, 0x8f903dfb, 0x02315629), (99, 100, 101), (100,),
                            (16, 17, 18, 19), (0, 1), (1, 2, 3), (0.5, 2.0),
                            (-1, 29, 30, 31), (-1, 0, 6, 8)):
            expected = original(*case)
            actual = walk(*case)
            if expected != actual:
                raise SystemExit(f'{case}: expected {expected}, got {actual}')
            cases += 1
    print(f'{cases} swing walk gate and counter combinations matched')


if __name__ == '__main__':
    main()
