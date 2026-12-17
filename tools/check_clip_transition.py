#!/usr/bin/env python3
"""Replay the entire Swing transition filter with synthetic animation records."""
import ctypes as ct
import hashlib
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from check_swing_signal import SHA256
from decomp_survey import Image

START, END = 0x886C5A08, 0x886C5C24


class Source(ct.Structure):
    _fields_ = [(name, ct.c_int) for name in ('row', 'linked_row', 'linked_count', 'next_row')]
    _fields_ += [('next_event', ct.c_uint16), ('split', ct.c_uint8), ('event', ct.c_uint8)]


class Rule(ct.Structure):
    _fields_ = [('tag', ct.c_uint32), ('source', ct.c_uint8), ('destination', ct.c_uint8)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    cpu.mem_map(START & ~4095, 4096)
    for addr, opcode in enumerate(image.words(START, END-START)):
        word(START+4*addr, opcode)

    ref, who, query = 0x10000, 0x10100, 0x10200
    system, db, actors = 0x11000, 0x12000, 0x13000
    actor, link, partner, mode = 0x14000, 0x15000, 0x16000, 0x17000
    grid, cells, links, entries, target = 0x18000, 0x18100, 0x18200, 0x18300, 0x19000
    for addr, value in [(ref, system), (system+28, system+256), (system+264, db),
                        (system+140, actors), (actors+4, actor), (actors+8, partner),
                        (actor+108, mode), (grid+16, 4), (query, 2),
                        (links+8, target-(links+8))]:
        word(addr, value)
    for offset, ptr in [(20, grid), (56, links), (68, cells), (80, entries)]:
        word(db+offset, ptr-(db+offset))
    for row, obj in enumerate((actor, link, partner)):
        word(obj+4, obj+256)
        word(obj+264, obj+512)
        cpu.mem_write(obj+512+34, struct.pack('>h', row))
    cpu.mem_write(entries+2*140+34, struct.pack('>h', 3))

    def replay(src, event, matrix, rule):
        cpu.mem_write(who+20, bytes([1, src.event]))
        word(actor+52, link if src.linked_row >= 0 else 0)
        word(link+512+116, src.linked_count)
        cpu.mem_write(mode+42, struct.pack('>HB', src.next_event, src.split))
        cpu.mem_write(query+8, struct.pack('>H', event))
        cpu.mem_write(cells, struct.pack('>12h', *matrix))
        word(links+12, rule.tag)
        cpu.mem_write(target+4, bytes([rule.source, rule.destination]))
        for i, val in [(1, 0x1FF00), (3, ref), (4, who), (5, query)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+i, val)
        cpu.reg_write(ppc.UC_PPC_REG_LR, END)
        cpu.emu_start(START, END, count=150)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END:
            raise RuntimeError('Unexpected transition exit')
        return cpu.reg_read(ppc.UC_PPC_REG_3)
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'transition.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(path)], check=True)
        allow = ct.CDLL(str(path)).sc_transition_allowed
        allow.argtypes = [ct.POINTER(Source), ct.c_int, ct.c_uint16, ct.POINTER(ct.c_int16),
                          ct.c_int, ct.c_int, ct.POINTER(Rule), ct.c_int]
        cases = hits = 0
        for split, source, count, active, kind, dest, tag in itertools.product(
                range(2), range(8), [None, 0, 2, 3, 4], range(3), range(8),
                [0, 1, 2, 256], [0x575896F4, 0x575896F5]):
            if source != 0 and count is not None:
                continue
            src = Source(0, -1 if count is None else 1, count or 0, 2, 3, split, source)
            matrix = (ct.c_int16 * 12)(*([-1]*12))
            matrix[active*4+3] = 1
            rules = (Rule * 2)(Rule(), Rule(tag, kind, 2))
            expected = replay(src, dest, matrix, rules[1])
            actual = allow(src, 3, dest, matrix, 3, 4, rules, 2)
            if actual != expected:
                raise AssertionError((split, source, count, active, kind, dest, tag, actual, expected))
            cases += 1
            hits += actual
        print(f'{cases} transition comparisons matched, {hits} allowed')


if __name__ == '__main__':
    main()
