#!/usr/bin/env python3
"""Run the Swing post-search decision and playback publisher on synthetic records.

Only the candidate search is supplied. Run the original playback publisher
and flag resolver, including relative table addressing and output writes.
"""
import ctypes as ct
import hashlib
from itertools import chain, product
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


FLAGS, COLUMNS, VALUES, WORDS, BINDS, OUTPUT = (0x19000, 0x19100, 0x19200, 0x19400, 0x19500, 0x19600)
KEYS_BY_COLUMN = [[0x3000 + 256 * column + bit for bit in range(32)] for column in range(2)]
ORDER = (1, 0)
U32 = ct.c_uint32


class Binding(ct.Structure):
    _fields_ = [('column', U32), ('values', ct.POINTER(U32)), ('output', ct.POINTER(U32))]


class Flags(ct.Structure):
    _fields_ = [('bindings', ct.POINTER(Binding)), ('count', U32), ('mode_column', U32),
                ('masks', U32 * 3), ('mode', ct.c_uint8 * 4)]


class Candidate(ct.Structure):
    _fields_ = [('enabled', ct.c_int), ('valid', ct.c_int)] + [
        (name, ct.c_float) for name in ('lo', 'hi', 'blend', 'base', 'playback')
    ] + [('slot', ct.c_int), ('left', ct.c_float), ('right', ct.c_float), ('row', ct.POINTER(U32))]


class Playback(ct.Structure):
    _fields_ = [(name, ct.c_int) for name in (
        'previous', 'last', 'channel', 'frame', 'dirty', 'slot'
    )] + [('left', ct.c_float), ('right', ct.c_float), ('flags', ct.POINTER(Flags))]


def setup_query():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    for start, end in [(0x886DAA50, 0x886DABC4), (0x886CE700, 0x886CEAC4), (0x8856AC78, 0x8856ACE4)]:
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
    # The resolver gets host->system + 0x68 and an index, not a row pointer.
    owner = HOST + 0x68
    word(owner+12, FLAGS)
    word(FLAGS+8, COLUMNS-(FLAGS+8))
    word(FLAGS+12, 3)
    word(FLAGS+0x84, WORDS-(FLAGS+0x84))
    word(owner+0x94, 2)
    word(STATE+0x280, BINDS-(STATE+0x280))
    for i, column in enumerate(ORDER):
        slot = COLUMNS + column * 16
        values = VALUES + column * 128
        word(slot, values - slot)
        cpu.mem_write(values, struct.pack('>32I', *KEYS_BY_COLUMN[column]))
        word(BINDS+8*i, column)
        word(BINDS+8*i+4, OUTPUT+4*i)
    calls = []

    def hook(machine, address, size, data):
        calls.append((address, machine.reg_read(ppc.UC_PPC_REG_4) & 0xffffffff))
        if address == 0x886DAA84:
            machine.reg_write(ppc.UC_PPC_REG_PC, address + 4)

    for address in (0x886DAA84, 0x886CEAB0):
        cpu.hook_add(uc.UC_HOOK_CODE, hook, None, address, address)

    def run(c, auto, window, suppress, p):
        calls.clear()
        flags = p.flags.contents
        word(STATE+0x284, flags.count)
        cpu.mem_write(owner+0x98, struct.pack('>3I', *flags.masks))
        cpu.mem_write(STATE+0x440, bytes(flags.mode))
        cpu.mem_write(OUTPUT, struct.pack('>2I', 101, 102))
        # Reserve a prefix row for the negative slot test.
        cpu.mem_write(WORDS+12*c.slot, struct.pack('>3I', *c.row[:3]))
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
        cpu.emu_start(0x886DAA50, 0x8856ACBC, count=900)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != 0x8856ACBC:
            raise RuntimeError('unexpected query exit')
        answer = ct.c_int(cpu.reg_read(ppc.UC_PPC_REG_3)).value
        channel, = struct.unpack('>i', cpu.mem_read(PLAYER+0x38, 4))
        frame, dirty = struct.unpack('>iB', cpu.mem_read(HOST+0x600, 5))
        slot, left, right = struct.unpack('>iff', cpu.mem_read(STATE+0x448, 12))
        outputs = struct.unpack('>2I', cpu.mem_read(OUTPUT, 8))
        modes = bytes(cpu.mem_read(STATE+0x440, 4))
        return (answer, channel, frame, dirty, slot, left, right, outputs, modes), calls

    return run


def main():
    original = setup_query()
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'decision.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        decide = ct.CDLL(str(lib)).sc_clip_decide
        decide.argtypes = [ct.POINTER(Candidate), ct.c_int, ct.c_int, ct.c_int, ct.POINTER(Playback)]
        values = [(U32 * 32)(*keys) for keys in KEYS_BY_COLUMN]
        cases = 0
        decisions = product((0, 1), (0, 1), (0, 1), (0, 1), (3, 5, 10, 15),
                            (0, 0.25, 0.5, 0.51, 0.75, 1), (-1, 0, 2),
                            ((9, 8), (8, 9), (9, 9), (10, 11)))
        # Force starts so the trigger gates can't hide any flag combinations.
        start = (1, 1, 0, 0, 3, 0, 2, (9, 8))
        sweep = ((start, args) for args in product(range(3), range(16), range(32)))
        for case, inputs in chain(((c, None) for c in decisions), sweep):
            enabled, valid, auto, suppress, window, blend, slot, history = case
            c = Candidate(enabled, valid, 1, 21, blend, 6, 9.75, slot, -0.25, 0.5)
            p = Playback(*history, -1, -42, 0, -2, -9, 9)
            outputs = [U32(101), U32(102)]
            bindings = (Binding * 2)(*(Binding(col, values[col], ct.pointer(outputs[i]))
                                      for i, col in enumerate(ORDER)))
            count, mode, bit = inputs or (cases % 3, cases % 16, cases % 32)
            flags = Flags(bindings, count, 2, (3, 4, 8), (1, 7, 8, 9))
            p.flags = ct.pointer(flags)
            c.row = (U32 * 3)(1 << bit, (0, 0x80000000, 0x80000004, 5)[cases % 4], mode)
            expected, calls = original(c, auto, window, suppress, p)
            answer = decide(ct.byref(c), auto, window, suppress, ct.byref(p))
            actual = (answer, p.channel, p.frame, p.dirty, p.slot, p.left, p.right,
                      tuple(v.value for v in outputs), bytes(flags.mode))
            wanted = [(0x886DAA84, auto)] if enabled else []
            if p.dirty:
                wanted.append((0x886CEAB0, slot & 0xffffffff))
            if actual != expected or calls != wanted:
                raise SystemExit(f'{case} {inputs=}: PPC {expected} {calls}, C {actual} {wanted}')
            cases += 1
    print(f'{cases} clip decisions, playback and flag writes matched')


if __name__ == '__main__':
    main()
