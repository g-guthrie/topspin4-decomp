#!/usr/bin/env python3
"""Replay the Swing contact builder on synthetic trajectories and events."""
import ctypes as ct
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_grid import Span
from check_clip_sweep import ROOT, Vec, sweep_cpu

Pair = Vec * 2
START, END = 0x886C9AD4, 0x886C9EF4


class Strip(ct.Structure):
    _fields_ = [('points', ct.POINTER(Vec)), ('count', ct.c_int)]


class Event(ct.Structure):
    _fields_ = [('enabled', ct.c_int), ('count', ct.c_int), ('motion', ct.POINTER(Pair))]


class Inputs(ct.Structure):
    _fields_ = [('contact', Vec), ('contact_scale', Vec), ('motion_scale', Vec),
                ('down', ct.c_float), ('up', ct.c_float), ('mirror', ct.c_int), ('first', ct.c_int)]


class Slot(ct.Structure):
    _fields_ = [('event', ct.c_int), ('sample', ct.c_int), ('segment', Pair),
                ('offsets', Pair), ('box', Pair)]


def machine():
    cpu, vectors, word = sweep_cpu([(START, END), (0x886C42D0, 0x886C4360),
                                    (0x88263380, 0x88263460), (0x8856AC40, 0x8856ACE8),
                                    (0x8890D868, 0x8890D918), (0x88179B48, 0x88179C64),
                                    (0x88179C68, 0x88179D84)])
    grid, item, cfg, path = 0x10000, 0x10100, 0x10200, 0x10300
    owner, state, tune, bank = 0x11000, 0x11400, 0x11800, 0x12000
    record, events, contact, motion = 0x13000, 0x14000, 0x15000, 0x16000
    spans, lists, points = 0x17000, 0x17400, 0x17800
    pairs, segments, offsets, boxes = 0x18000, 0x19000, 0x1A000, 0x1B000
    for addr, value in [(grid+4, owner), (grid+8, spans), (owner+20, state),
                        (owner+24, tune), (owner+28, bank-8), (bank, bank),
                        (bank+80, record-3*140-bank-80), (bank+144, contact-bank-144),
                        (record+112, events-record-112), (record+116, 3),
                        (tune+64, tune+256), (tune+76, tune+272), (cfg+52, cfg+128),
                        (cfg+136, motion), (cfg+140, cfg+256), (path+16, lists),
                        (item, item+64), (item+4, item+68), (grid+60, boxes)]:
        word(addr, value)
    cpu.mem_write(grid+56, struct.pack('>H', 2))
    cpu.mem_write(item+64, struct.pack('>HH', 3, 3))
    cpu.mem_write(cfg+256, bytes([0, 1, 2]))

    def service(cpu, address, size, data):
        if address == 0x886C9B54:
            for reg, vec in [(4, data[0].contact_scale), (5, data[0].motion_scale)]:
                cpu.mem_write(cpu.reg_read(ppc.UC_PPC_REG_0+reg), struct.pack('>4f', *vec))
            cpu.reg_write(ppc.UC_PPC_REG_3, grid)
        else:
            if cpu.reg_read(ppc.UC_PPC_REG_4) > 32:
                raise ValueError('Box storage exceeded')
        cpu.reg_write(ppc.UC_PPC_REG_PC, address+4)

    params = []
    for addr in (0x886C9B54, 0x886C9EE0):
        cpu.hook_add(uc.UC_HOOK_CODE, service, params, addr, addr)

    def replay(x, strips, rows, absent, cached, missing):
        params[:] = [x]
        vectors.vr.clear()
        vectors.vr.update({i: bytes(16) for i in range(119, 128)})
        for off, base in [(20, pairs), (32, segments), (44, offsets)]:
            cpu.mem_write(grid+off, struct.pack('>III', base, base, base+1024))
        word(state+136, x.mirror)
        word(spans+4, 0 if cached else -1)
        cpu.mem_write(record+12, struct.pack('>h', -1 if missing else 0))
        cpu.mem_write(contact, struct.pack('>4f', *x.contact))
        cpu.mem_write(tune+260, struct.pack('>f', x.up))
        cpu.mem_write(tune+276, struct.pack('>f', x.down))
        for i, row in enumerate(rows):
            ev = events+40*i
            desc = events+256+16*i
            cpu.mem_write(ev+36, bytes([row.enabled]))
            word(ev, -1 if absent and i == 0 else desc-ev)
            word(desc, 512)
            word(desc+4, row.count)
            for j in range(row.count):
                p = row.motion[j]
                cpu.mem_write(motion+32*(i+j), struct.pack('>8f', *p[0], *p[1]))
        word(path+24, lists+x.first*8)
        word(path+28, lists+len(strips)*8)
        for i, strip in enumerate(strips):
            addr = points+128*i
            cpu.mem_write(lists+8*i, struct.pack('>II', addr, addr+16*strip.count))
            for j in range(strip.count):
                cpu.mem_write(addr+j*16, struct.pack('>4f', *strip.points[j]))
        for reg, val in [(1, 0x1F000), (3, grid), (4, item), (5, cfg), (6, path)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        cpu.emu_start(START, END, count=8000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != END:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        first, n = struct.unpack('>HH', cpu.mem_read(spans+4, 4))
        if first or n > 32:
            raise AssertionError((first, n))
        result = []
        for i in range(n):
            clip, ptr, event, sample = struct.unpack('>IIHH', cpu.mem_read(pairs+12*i, 12))
            if clip != 3 or ptr != events+40*event:
                raise AssertionError((clip, ptr, event))
            result.append((event, sample, *(struct.unpack('>8f', cpu.mem_read(base+32*i, 32))
                                              for base in (segments, offsets, boxes))))
        return result
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'slots.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(path)], check=True)
        run = ct.CDLL(str(path)).sc_contact_slots
        run.argtypes = [ct.POINTER(Inputs), ct.POINTER(Strip), ct.c_int, ct.POINTER(Event),
                        ct.c_int, ct.POINTER(Slot), ct.c_int, ct.c_int, ct.POINTER(Span)]
        points = (Vec*5)(*(Vec(i, y, 2*i, 4*i) for i, y in enumerate([0, 2, 4, 2, 0])))
        strips = (Strip*2)(Strip(points, 3), Strip(ct.cast(ct.byref(points, 32), ct.POINTER(Vec)), 3))
        motion = (Pair*4)(*(Pair(Vec(i, 2, 3, 0), Vec(3, 1, i, 1)) for i in range(4)))
        cases = total = 0
        for mirror, first, y, absent, enabled, status, band in itertools.product(
                range(2), range(2), [-1, 0, 1, 2, 3, 4, 5], range(2), range(2), [0, 1, 2], [(1, 1), (0.5, 2)]):
            x = Inputs(Vec(2, y, 1, 7), Vec(2, 1, 3, 1), Vec(1, 2, 3, 1), *band, mirror, first)
            rows = (Event*3)(Event(1, absent, motion), Event(0, 0, None),
                             Event(enabled, 2, ct.cast(ct.byref(motion, 64), ct.POINTER(Pair))))
            expected = replay(x, strips, rows, absent, status == 1, status == 2)
            out = (Slot*16)()
            span = Span(0, 0) if status == 1 else Span(-1, -1)
            n = 0
            for _ in range(2):  # two copies of the ID in the PPC list
                n = run(None if status == 2 else x, ct.pointer(strips[first]), 2-first,
                        rows, 3, out, len(out), n, span)
                if (span.begin, span.end) != (0, n):
                    raise AssertionError((span.begin, span.end, n))
            actual = [(s.event, s.sample, *(tuple(p[0])+tuple(p[1]) for p in
                                            (s.segment, s.offsets, s.box))) for s in out[:n]]
            if n != len(expected) or actual != expected:
                raise AssertionError((mirror, first, y, absent, enabled, actual[:1], expected[:1]))
            total += n
            cases += 1
        print(f'{cases} contact builds matched, {total} slots')


if __name__ == '__main__':
    main()
