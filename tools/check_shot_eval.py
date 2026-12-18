#!/usr/bin/env python3
"""Replay the evaluation body, including the four random draws and both RNG states."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_contact_inputs import Input, Output, Sample, ROOT, machine
from check_stick_flags import Flags, Skill

F, I, U = ct.c_float, ct.c_int32, ct.c_uint32
Rng = U*2


class Eval(ct.Structure):
    _fields_ = [('contact', Input), ('samples', ct.POINTER(Sample)), ('values', ct.POINTER(F)),
                ('count', I), ('x', F), ('y', F), ('radius', F), ('side', U), ('arcs', F*8),
                ('ly', F), ('lz', F), ('pos', F*3), ('frame', I), ('launch', I),
                ('mode', I), ('phase', U), ('shot', U), ('skills', ct.POINTER(Skill)),
                ('skill_count', I), ('a00', F)]


class Result(ct.Structure):
    _fields_ = [('contact', Output), ('stick', Flags), ('demand', F*2), ('poisoned', F),
                ('noise', F*6), ('copied', F), ('scratch', F*6), ('shortfall', F),
                ('deviation', F), ('d94', F), ('d98', F)]


def check(lib):
    blocks = [(0x8817B3F8, 0x108), (0x8817B500, 0x104), (0x88189630, 0xC4),
              (0x8868F0D8, 0x98), (0x8868E248, 0xD8), (0x8868E320, 0x4C),
              (0x8865EC70, 0x70), (0x8861E598, 0xB0)]
    replay, cpu, word, image = machine(blocks, 0x88695C2C)
    cpu.mem_map(0x880C8000, 4096)
    for addr, size in [(0x880C88DC, 4), (0x880C8F18, 4), (0x880D1A70, 144), (0x8814B45C, 4),
                       (0x8814B910, 4), (0x880D0F70+0x38C, 4), (0x880D0F70+0x510, 4),
                       (0x880D0F70+0x564, 4)]:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))
    ctx, pc, state, team = 0x10000, 0x11000, 0x12000, 0x13000
    match, flow, tuning, player_rng, match_rng = 0x1B000, 0x1B400, 0x1C000, 0x1D000, 0x1E000
    for a, v in [(ctx+12, tuning), (pc+72, match), (pc+68, player_rng), (match+48, flow),
                 (match+120, match+256), (match+4, match+512), (team+256+72, 1),
                 (match+516, pc), (state+0x640, 64), (state+0x644, 1)]:
        word(a, v)
    visits = []

    def analyser(cpu, addr, size, _):
        visits.append(cpu.reg_read(ppc.UC_PPC_REG_3))
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    cpu.hook_add(uc.UC_HOOK_CODE, analyser, None, 0x8868E30C, 0x8868E30C)
    evaluate = lib.ts4_evaluate_shot
    evaluate.argtypes = [ct.POINTER(Result), ct.POINTER(Eval), ct.POINTER(U), ct.POINTER(U)]
    cases = 0
    for tick, serving, side, stick, frames, shared, seed, skill_value in product(
            [101, 104], [0, 1], [0, 0xA2EDA1E7], [(0, 0), (1, 1), (0, -1)],
            [-1, 0, 60], [False, True], [(0, 0), (0x12345678, 0x9ABCDEF1), (0xFFFFFFFF, 3)], [0.5, 0.75]):
        visits.clear()
        data = (Sample*2)(Sample(100, (7, 8, 9)), Sample(101, (-900, 11, 12), (3, 4, 0)))
        values = (F*2)(1, 2)
        x = Input(tick, 125, 120, side, -500, 3, 4, serving, 0, 0, 1, 1, 1)
        skills = (Skill*1)(Skill(0x55568E39, skill_value))
        req = Eval(x, data, values, 2, *stick, 0.5, side if shared else 0, (0, 100, 90, 100, -90, 100, 180, 100),
                   0, 0, (-200, 0, 400), 100+frames, 100, 2, 0, 0xFC6F57A1, skills, 1, 0.75)
        p = Rng(*seed)
        m = p if shared else Rng(31, 73)
        other = player_rng if shared else match_rng
        word(match+28, other)
        for addr, rng in [(player_rng, p), (other, m)]:
            cpu.mem_write(addr+184, struct.pack('>II', *rng))
        for addr, v in [(state+0x8D0, req.side), (flow+784, req.frame), (team+256+104, req.launch),
                        (match+256, req.mode), (flow+792, req.phase), (team+256+96, req.shot),
                        (state+0x680, skills[0].key)]:
            word(addr, v)
        for addr, vals in [(state+0x430, stick), (state+0x8E0, (*req.pos, 1)),
                           (state+0xE30, (x.launch, req.ly, req.lz, 1)), (state+0xA00, (req.a00,)),
                           (state+0x684, (skills[0].value,)), (tuning+60, (*req.arcs, req.radius))]:
            cpu.mem_write(addr, struct.pack(f'>{len(vals)}f', *vals))
        out = Result()
        ct.memset(ct.byref(out), 0xA5, ct.sizeof(out))
        out.contact = Output((-77,)*3, -77, -77, -77, -77, -77, 0)
        cpu.mem_write(state+0x6F4, b'\xa5'*0x100)
        cpu.mem_write(state+0xD78, b'\xa5'*36)
        contact, called = replay(x, 0, data, values)
        idx = evaluate(out, req, p, m)
        c = out.contact
        if (contact != (*c.origin, c.value, c.team, c.sample, c.speed, c.elapsed, c.flag)
                or called != (idx >= 0) or visits != ([pc+0x154] if called else [])):
            raise AssertionError((cases, contact, visits, idx))
        for addr, vals in [(state+0x6F4, [getattr(out.stick, k) for k, _ in Flags._fields_]),
                           (state+0x7A0, out.demand), (state+0x7D0, [out.poisoned]),
                           (state+0x780, out.noise), (state+0x75C, [out.copied]),
                           (state+0x720, out.scratch), (state+0xD78, [out.shortfall, out.deviation]),
                           (state+0xD94, [out.d94, out.d98])]:
            raw = cpu.mem_read(addr, 4*len(vals))
            if raw != struct.pack(f'>{len(vals)}f', *vals):
                raise AssertionError((cases, hex(addr), struct.unpack(f'>{len(vals)}f', raw), list(vals)))
        for addr, rng in [(player_rng, p), (other, m)]:
            if cpu.mem_read(addr+184, 8) != struct.pack('>II', *rng):
                raise AssertionError((cases, 'RNG', hex(addr)))
        cases += 1
    print(f'{cases} shot evaluations and RNG states matched')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'eval.so'
        sources = [str(ROOT/'ref/gameplay'/f'{name}.c') for name in ('timing', 'aim', 'ball', 'shot_eval')]
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC', *sources, '-lm', '-o', str(path)], check=True)
        check(ct.CDLL(str(path)))
