#!/usr/bin/env python3
"""Run the Swing post-search decision and playback publisher on synthetic records.

The local PPC code calls the real 0x886CEA10. Hooks supply the candidate
search and observe the flag resolver without running either dependency.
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

from check_movement_miss import setup, STACK
from check_swing_signal import SHA256
from decomp_survey import Image

ROOT = Path(__file__).resolve().parents[1]
QUERY, OWNER, STATE, HOST, TABLE = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
ENTRIES, SLOTS, KEYS, BANK = 0x15000, 0x16000, 0x17000, 0x18000
PLAYER = OWNER + 0x3F0


class Candidate(ct.Structure):
    _fields_ = [('enabled', ct.c_int), ('valid', ct.c_int)] + [
        (name, ct.c_float) for name in ('lo', 'hi', 'blend', 'base', 'playback')
    ] + [('slot', ct.c_int), ('left', ct.c_float), ('right', ct.c_float)]


class Playback(ct.Structure):
    _fields_ = [(name, ct.c_int) for name in (
        'previous', 'last', 'channel', 'frame', 'dirty', 'slot'
    )] + [('left', ct.c_float), ('right', ct.c_float)]


def setup_query():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    for start, end in [(0x886DAA50, 0x886DABC4), (0x886CEA10, 0x886CEAC4)]:
        cpu.mem_map(start & ~4095, 4096)
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, end-start)))
    for addr, value in {
        QUERY+0x28: OWNER, QUERY+0x34: BANK, OWNER+0x14: STATE,
        PLAYER: HOST, PLAYER+4: TABLE, PLAYER+8: TABLE, PLAYER+12: STATE,
        PLAYER+0x30: ENTRIES, PLAYER+0x34: ENTRIES+64,
        TABLE+8: KEYS, TABLE+0x14: SLOTS, HOST+0x10: HOST,
        HOST+0x5f8: HOST+0x600, HOST+0x5fc: HOST+0x604,
        BANK+12: BANK+0x100, BANK+0x150: 0x50,
    }.items():
        word(addr, value)
    calls = []

    def hook(machine, address, size, data):
        calls.append((address, machine.reg_read(ppc.UC_PPC_REG_4) & 0xffffffff))
        machine.reg_write(ppc.UC_PPC_REG_PC, address + 4)

    for address in (0x886DAA84, 0x886CEAB0):
        cpu.hook_add(uc.UC_HOOK_CODE, hook, None, address, address)

    def run(c, auto, window, suppress, p):
        calls.clear()
        entry = ENTRIES + 64 * auto
        cpu.mem_write(STATE+0x3b5, bytes([c.enabled]))
        cpu.mem_write(STATE+0x400, struct.pack('>ii', p.last, p.previous))
        cpu.mem_write(STATE+0x448, struct.pack('>iff', p.slot, p.left, p.right))
        cpu.mem_write(HOST+0x48, struct.pack('>f', c.base))
        cpu.mem_write(HOST+0x600, struct.pack('>iB', p.frame, p.dirty))
        word(PLAYER+0x38, p.channel)
        # Nonzero, distinct range and slot indices exercise both strides.
        cpu.mem_write(entry+12, struct.pack('>HHfIfB', 2, 3, c.blend, 0, c.playback, c.valid))
        cpu.mem_write(KEYS+2*24+12, struct.pack('>ff', c.lo, c.hi))
        word(SLOTS+3*12, c.slot)
        if c.slot >= 0:
            cpu.mem_write(BANK+0x1a0+c.slot*0x8c+0x48, struct.pack('>ff', c.left, c.right))
        for reg, value in [(1, STACK), (3, QUERY), (4, auto), (5, window), (6, suppress)]:
            cpu.reg_write(ppc.UC_PPC_REG_0 + reg, value)
        cpu.emu_start(0x886DAA50, 0x8856ACBC, count=200)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != 0x8856ACBC:
            raise RuntimeError('unexpected query exit')
        answer = ct.c_int(cpu.reg_read(ppc.UC_PPC_REG_3)).value
        channel, = struct.unpack('>i', cpu.mem_read(PLAYER+0x38, 4))
        frame, dirty = struct.unpack('>iB', cpu.mem_read(HOST+0x600, 5))
        slot, left, right = struct.unpack('>iff', cpu.mem_read(STATE+0x448, 12))
        return (answer, channel, frame, dirty, slot, left, right), calls

    return run


def main():
    original = setup_query()
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'decision.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        decide = ct.CDLL(str(lib)).sc_clip_decide
        decide.argtypes = [ct.POINTER(Candidate), ct.c_int, ct.c_int, ct.c_int, ct.POINTER(Playback)]
        cases = 0
        for case in product((0, 1), (0, 1), (0, 1), (0, 1), (3, 5, 10, 15),
                            (0, 0.25, 0.5, 0.51, 0.75, 1), (-1, 0, 2),
                            ((9, 8), (8, 9), (9, 9), (10, 11))):
            enabled, valid, auto, suppress, window, blend, slot, history = case
            c = Candidate(enabled, valid, 1, 21, blend, 6, 9.75, slot, -0.25, 0.5)
            p = Playback(*history, -1, -42, 0, -2, -9, 9)
            expected, calls = original(c, auto, window, suppress, p)
            answer = decide(ct.byref(c), auto, window, suppress, ct.byref(p))
            actual = (answer, p.channel, p.frame, p.dirty, p.slot, p.left, p.right)
            wanted = [(0x886DAA84, auto)] if enabled else []
            if p.dirty:
                wanted.append((0x886CEAB0, slot & 0xffffffff))
            if actual != expected or calls != wanted:
                raise SystemExit(f'{case}: PPC {expected} {calls}, C {actual} {wanted}')
            cases += 1
    print(f'{cases} clip decisions and playback writes matched')


if __name__ == '__main__':
    main()
