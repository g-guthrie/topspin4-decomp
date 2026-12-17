#!/usr/bin/env python3
"""Run the original Swing category and preference loops with a scripted clip finder.

Rows are unconditional. Only the innermost query (0x886DAA48) is supplied.
Compare each query and the resulting category, preference, flags and counter.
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

from check_movement_miss import setup, PLAN, PLAYER, STATE, TUNE, MATCH, CLOCK, RALLY, RECEIVER, STACK
from check_swing_signal import SHA256
from decomp_survey import Image

ROOT = Path(__file__).resolve().parents[1]
ROWS, PANEL, OTHER = 0x1B000, 0x1C000, 0x1D000
BRIDGE = """
#include "swing_category.h"
#include <stddef.h>
void walk(int flags, ScQuery query, unsigned *out)
{
    ScInputs in = {.is_human = 1, .is_inside_out = !!(flags & 1), .flag_bd2 = !!(flags & 2),
                   .team_mode_2 = !!(flags & 4), .clip_locked = !!(flags & 8),
                   .point_ended = !!(flags & 16), .slow_down = flags & 32 ? 0.51f : 0.5f};
    ScWalkFrame frame = {.rally_active = 1, .no_clip_frames = 7, .autoswung = !!(flags & 64),
                         .preference = 42, .player_8c = 1, .partner_8c = 1};
    ScTuning tuning;
    sc_default_tuning(&tuning);
    ScRow rows[] = {{1, 2, SC_COND_NONE, 0, !!(flags & 128)}, {3, 0, SC_COND_NONE, 0, 0}};
    uint32_t levels[] = {8, 7, 6};
    ScResult r = sc_walk_step(&frame, rows, 2, &in, &tuning, !!(flags & 256),
                              !!(flags & 512), query, NULL, levels, 3);
    out[0] = r.started;
    out[1] = r.category;
    out[2] = frame.preference;
    out[3] = frame.autoswung;
    out[4] = frame.no_clip_frames;
    out[5] = frame.player_8c;
    out[6] = frame.partner_8c;
}
"""


def main():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    for start, end in [(0x8866D930, 0x8866DA00), (0x886AFE08, 0x886B01A4),
                       (0x886AC7E0, 0x886AC928), (0x8856AC6C, 0x8856ACE4)]:
        cpu.mem_map(start & ~4095, 8192)
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, end-start)))
    word(0x8814B910, image.words(0x8814B910, 4)[0])
    for addr, value in {
        PLAN+0x1c: PLAYER, MATCH+0x28: MATCH, RECEIVER+12: RECEIVER+32,
        RECEIVER+32+0x24: PLAN, PLAYER+0x80: PANEL, RALLY+0x10: RALLY+0x200,
        RALLY+0x200: PLAYER, RALLY+0x204: OTHER, OTHER+0x80: OTHER+0x100,
        ROWS: 16, ROWS+4: 2, TUNE+0x5b0: 16, TUNE+0x5b4: 3,
    }.items():
        word(addr, value)
    cpu.mem_write(PLAYER+0x10, bytes([1]))
    cpu.mem_write(ROWS+16, struct.pack('>10I', 1, 2, 0xdfa2aff1, 0, 0, 3, 0, 0xdfa2aff1, 0, 0))
    cpu.mem_write(TUNE+0x5c0, struct.pack('>3I', 8, 7, 6))
    cpu.mem_write(TUNE+0x6d0, struct.pack('>6I', 5, 8, 10, 20, 15, 20))

    def read(addr, length=4):
        return int.from_bytes(cpu.mem_read(addr, length), 'big')

    def query(user, category, level, automatic, window):
        trace.append((category, level, automatic, window))
        return answers.get((category, level), -1)

    def hook(machine, address, size, user):
        result = query(None, read(STATE+0x360), read(STATE+0x380),
                       machine.reg_read(ppc.UC_PPC_REG_4), machine.reg_read(ppc.UC_PPC_REG_5))
        machine.reg_write(ppc.UC_PPC_REG_3, result & 0xffffffff)
        machine.reg_write(ppc.UC_PPC_REG_PC, address+4)

    cpu.hook_add(uc.UC_HOOK_CODE, hook, None, 0x886AC898, 0x886AC898)

    def original(flags):
        word(CLOCK+0x318, 0x85e3e155 if flags & 16 else 0)
        word(RALLY+0x2c, 2 if flags & 4 else 1)
        word(PLAN+0x40, 7)
        word(STATE+0x380, 42)
        cpu.mem_write(STATE+0x7cc, struct.pack('>f', 0.51 if flags & 32 else 0.5))
        for addr, mask in [(STATE+0x5db, 1), (STATE+0xbd2, 2), (STATE+0xfbc, 8),
                           (PLAN+0x59c, 64), (ROWS+32, 128), (PLAN+0x58d, 512)]:
            cpu.mem_write(addr, bytes([bool(flags & mask)]))
        for addr in [PANEL+0x8c, OTHER+0x18c]:
            cpu.mem_write(addr, bytes([1]))
        cpu.reg_write(ppc.UC_PPC_REG_1, STACK-256)
        cpu.reg_write(ppc.UC_PPC_REG_3, PLAN)
        cpu.reg_write(ppc.UC_PPC_REG_4, ROWS)
        cpu.reg_write(ppc.UC_PPC_REG_5, int(bool(flags & 256)))
        cpu.emu_start(0x886AFE08, 0x8856ACA4, count=1500)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != 0x8856ACA4:
            raise RuntimeError('unexpected walk exit')
        return [cpu.reg_read(ppc.UC_PPC_REG_3), read(STATE+0x360), read(STATE+0x380),
                read(PLAN+0x59c, 1), read(PLAN+0x40), read(PANEL+0x8c, 1), read(OTHER+0x18c, 1)]

    with tempfile.TemporaryDirectory() as tmp:
        ref = ROOT / 'ref/gameplay'
        lib = Path(tmp) / 'walk.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC', '-I', str(ref),
                        str(ref / 'swing_category.c'), '-x', 'c', '-', '-lm', '-o', str(lib)],
                       input=BRIDGE, text=True, check=True)
        callback = ct.CFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_uint, ct.c_uint, ct.c_int, ct.c_int)
        walk = ct.CDLL(str(lib)).walk
        walk.argtypes = [ct.c_int, callback, ct.POINTER(ct.c_uint)]
        walk.restype = None
        cases = 0
        for flags, answers in product(range(1024), [
            {}, {(1, 8): 0}, {(2, 6): 0}, {(3, 7): 0}, {(1, 8): 20, (1, 6): 8},
            {(1, 7): 7, (2, 8): 0}, {(2, 8): 19, (3, 6): 0}, {(1, 8): 9, (1, 7): 0},
        ]):
            trace = []
            expected = original(flags), trace
            trace = []
            out = (ct.c_uint * 7)()
            walk(flags, callback(query), out)
            if (list(out), trace) != expected:
                raise SystemExit(f'{flags=} {answers=} PPC {expected} C {(list(out), trace)}')
            cases += 1
    print(f'{cases} category and preference walks matched')


if __name__ == '__main__':
    main()
