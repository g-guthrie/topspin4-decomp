#!/usr/bin/env python3
"""Compare resolved clip candidates with both complete Swing evaluators."""
import ctypes as ct
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import ppc_const as ppc

from check_clip_ranking import Winner
from check_clip_sweep import Fit, ROOT, Sweep, sweep_cpu

START = (0x88267A48, 0x88267F00)
EXTRA = [(0x88267A48, 0x88267F00), (0x88267F00, 0x882683B8),
         (0x8856AC60, 0x8856ACE8), (0x886C3EB8, 0x886C3F24),
         (0x886C5770, 0x886C581C), (0x886C5820, 0x886C58BC),
         (0x886C8C68, 0x886C8C70), (0x886C90E8, 0x886C90EC),
         (0x886C9110, 0x886C91F0), (0x886CE940, 0x886CEA0C)]
Row = ct.c_float * 4


class Ranges(ct.Structure):
    _fields_ = [('key_range', ct.c_float * 2), ('key_row', ct.POINTER(ct.c_float)),
                ('slot_row', ct.POINTER(ct.c_float)), ('mirror_z', ct.c_int)]


def machine():
    cpu, vectors, word = sweep_cpu(EXTRA)
    context, pair, out, best = 0x10000, 0x10100, 0x10200, 0x10300
    owner, limits, slots, keys = 0x11000, 0x12000, 0x13000, 0x14000
    key, slot = 0x15018, 0x16018
    cpu.mem_write(pair, struct.pack('>HH', 1, 2))
    for addr, value in [(context, owner), (context+4, slots), (context+8, keys),
                        (owner+16, limits), (slots+20, slot-24), (keys+8, key-24),
                        (slots+32, 0x17000), (keys+20, 0x17100), (slots+44, 0x17200),
                        (key, 0x18000), (slot, 1), (slot+4, 0x19000),
                        (0x18010, 16), (0x19010, 16)]:
        word(addr, value)
    cpu.mem_write(key+22, bytes([2]))
    cpu.mem_write(slot+10, struct.pack('>H', 3))

    def replay(mode, x, ranges):
        vectors.vr.clear()
        cpu.mem_write(owner+0x554, bytes([ranges.mirror_z]))
        cpu.mem_write(key+4, struct.pack('>2f', *ranges.key_range))
        for addr, row, index in [(0x18000, ranges.key_row, 2), (0x19000, ranges.slot_row, 3)]:
            word(addr, 16 if row else -1)
            if row:
                cpu.mem_write(addr+32+index*16, struct.pack('>4f', *row[:4]))
        for i, v in enumerate((x.max_x, x.min_x, x.max_z, x.min_z)):
            addr = 0x1A000 + i*256
            word(limits+0xC0+i*12, addr)
            cpu.mem_write(addr+16, struct.pack('>4f', *v))
        for addr, seg in [(0x17120, x.a), (0x17040, x.b), (0x17240, x.offsets)]:
            cpu.mem_write(addr, struct.pack('>8f', *seg[0], *seg[1]))
        cpu.mem_write(out, bytes(17))
        cpu.mem_write(best, struct.pack('>4I', *([0xFF7FFFFF if mode else 0x7F7FFFFF]*4)))
        for reg, value in [(1, 0x1FF00), (3, context), (4, pair), (5, out), (6, best)]:
            cpu.reg_write(ppc.UC_PPC_REG_0 + reg, value)
        end = 0x88268FF0
        cpu.reg_write(ppc.UC_PPC_REG_LR, end)
        try:
            cpu.emu_start(START[mode], end, count=5500)
        except Exception as exc:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC))) from exc
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != end:
            raise RuntimeError('Unexpected exit at ' + hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        return struct.unpack('>HHfffB', cpu.mem_read(out, 17)), struct.unpack('>4f', cpu.mem_read(best, 16))
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'candidate.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(path)], check=True)
        lib = ct.CDLL(str(path))
        evaluate = lib.sc_fit_candidate
        evaluate.argtypes = [ct.c_uint, ct.POINTER(Sweep), ct.POINTER(Ranges), ct.POINTER(Fit)]
        evaluate.restype = None
        rank = lib.sc_rank_clips
        rank.argtypes = [ct.c_uint, ct.POINTER(Fit), ct.c_int, ct.POINTER(Winner)]
        cases = hits = 0
        for mode, mask, mirror, z, start, row, key_row in itertools.product(
                range(2), range(4), range(2), [-1, 0, 1], [-32, 0, 4],
                [(0, 8, 0, 8), (0, 8, 4, 12), (9, 16, 0, 8), (0, 8, 12, 16), (0, 8, 6, 10)],
                [(0, 8, 0, 8), (0, 8, 0, 16), (2, 2, 0, 1)]):
            if mask != 3 and key_row != (0, 8, 0, 8):
                continue
            x = Sweep()
            x.max_x[:] = x.max_z[:] = [2]*4
            x.min_x[:] = x.min_z[:] = [-1]*4
            x.a[0][3], x.a[1][3] = start, start+16
            x.b[0][2] = x.b[1][2] = z
            x.b[1][3] = 8
            x.offsets[0][3], x.offsets[1][3] = 7, 23
            x.offsets[1][0] = 1
            ranges = Ranges((2, 6), Row(*key_row) if mask & 1 else None,
                            Row(*row) if mask & 2 else None, mirror)
            fit = Fit(1, 2)
            evaluate(mode, x, ranges, fit)
            w = Winner()
            rank(mode, fit, 1, w)
            expected, scores = replay(mode, x, ranges)
            actual = (w.key, w.slot, w.blend, w.second, w.playback, w.valid)
            if actual != expected or (w.valid and tuple(fit.score) != scores):
                raise AssertionError((mode, mask, mirror, z, start, row, key_row, actual, expected,
                                      tuple(fit.score), scores))
            cases += 1
            hits += w.valid
        print(f'{cases} candidate comparisons matched, {hits} selected')


if __name__ == '__main__':
    main()
