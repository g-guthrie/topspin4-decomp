#!/usr/bin/env python3
"""Replay the original receiver update and its Xbox-compiled draft, including Idle."""
import ctypes as ct
import itertools
import math
import subprocess
from pathlib import Path
import struct
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_clip_ranking import ROOT, Vectors
from check_movement_miss import setup
from decomp_survey import Image
from fn_check_ltcg import TOOLCHAIN, WIBO, build
from fn_equiv import vec_decode

START = 0x886A4978
IDLE = 0x886C7DD8
SERVICES = {'ts4_call_with_range_endpoints_8869FCF0': 0x8869FCF0,
            'fn_8869D8D0': 0x8869D8D0, 'fn_88661B60': 0x88661B60}


class Sample(ct.Structure):
    _fields_ = [('tick', ct.c_int), ('pos', ct.c_float*3), ('vel', ct.c_float*3),
                ('bounces', ct.c_int)]


class Timing(ct.Structure):
    _fields_ = [('basis', ct.c_float*4), ('frames', ct.c_float), ('gap', ct.c_float),
                ('lower', ct.c_float), ('upper', ct.c_float), ('speed', ct.c_float),
                ('base', ct.c_int32), ('value', ct.c_float), ('ability', ct.c_float),
                ('good', ct.c_uint8)]


class Point(ct.Structure):
    _fields_ = [('x', ct.c_float), ('z', ct.c_float)]


class Space(ct.Structure):
    _fields_ = [(name, ct.c_float) for name in ('distance', 'sq', 'shifted', 'shift_sq', 'lateral')]
    _fields_ += [('nearest', ct.c_int32), ('signed_distance', ct.c_float)]


def main():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    with tempfile.TemporaryDirectory(dir=ROOT/'work') as tmp:
        draft, syms, aliases = build(ROOT/'src/xbox360/drafts/receiver_idle_886A4978.c',
                                    ['src/xbox360/pp1_pool_primer.c'], ['/Oc'], ['fn_886A4978'],
                                    TOOLCHAIN, WIBO, Path(tmp))
    symbols = {aliases.get(s.name, s.name): s.address for s in syms}
    entry = symbols['fn_886A4978']
    for name, rva, size, _ in draft.sections:
        if name in ('.text', '.rdata'):
            base = draft.base + rva
            cpu.mem_map(base & ~4095, ((base+size+4095) & ~4095) - (base & ~4095))
            cpu.mem_write(base, draft.read(base, size))

    geometry = [(0x8869FCF0, 0x7C), (0x88692670, 0xAC),
                (0x8869D8D0, 0x368), (0x88692720, 0xA0), (0x886925A8, 0xC8),
                (0x881896F8, 0x13C)]
    blocks = geometry + [(0x880FC6B0, 16), (START, 0x168), (IDLE, 0xA0), (0x886C66C0, 0x88), (0x886C48C8, 0xA4),
              (0x886C4638, 0x58), (0x8856AC6C, 0x7C), (0x88661B60, 0x180),
              (0x886600E0, 0x110), (0x8865EC70, 0x70), (0x880FC650, 16)]
    for page in {addr & ~4095 for addr, _ in blocks} | {a & ~4095 for a in SERVICES.values()}:
        cpu.mem_map(page, 4096)
    for addr, size in blocks:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, size)))
    for off in (0x764, 0x364, 0x314):
        addr = 0x880D0F70 + off
        word(addr, image.words(addr, 4)[0])
    vectors = Vectors(cpu)
    for base, size in geometry + [(START, 0x168), (entry, 0x168), (0x88661B60, 0x180), (0x8865EC70, 0x70)]:
        for addr in range(base, base+size, 4):
            insn = vec_decode(struct.unpack('>I', cpu.mem_read(addr, 4))[0])
            if insn:
                cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)

    def redirect(cpu, addr, size, target):
        cpu.reg_write(ppc.UC_PPC_REG_PC, target)

    for name, target in {'__savegprlr_28': 0x8856AC78, '__restgprlr_28': 0x8856ACC8,
                         'fn_886C7DD8': IDLE, **SERVICES}.items():
        addr = symbols[name]
        cpu.hook_add(uc.UC_HOOK_CODE, redirect, target, addr, addr)

    actor, state, side, user, stack, layer = 0x11000, 0x12000, 0x14000, 0x15000, 0x16000, 0x17000
    for addr, value in [(actor+40, side), (actor+72, side), (side+92, 123),
                        (actor+104, 456), (actor+88, 789), (actor+96, user),
                        (actor+116, state), (user+40, stack-48), (stack+32, side),
                        (side+20, side), (stack+92, stack+256), (stack+96, stack+260),
                        (stack+256, layer), (layer+4, layer+128), (layer+136, layer+256),
                        (layer+108, layer+384)]:
        word(addr, value)
    cpu.mem_write(stack+24, struct.pack('>f', 4))
    cpu.mem_write(layer+32, struct.pack('>3f', 1, 0, 32))
    calls = []
    timer, pred, samples = 0x18000, 0x19000, 0x1A000
    use_prediction = use_geometry = use_line = False
    line, ball, tuning = 0x1B000, 0x1C000, 0x1D000

    def service(cpu, addr, size, _):
        args = [cpu.reg_read(ppc.UC_PPC_REG_3)]
        if addr == 0x8869FCF0:
            args.append(cpu.reg_read(ppc.UC_PPC_REG_4))
        calls.append((addr, args, cpu.mem_read(state+0xFA5, 1)[0], cpu.mem_read(state+0xFBA, 1)[0]))
        if addr == 0x8869FCF0 and use_line:
            return
        if addr == 0x8869D8D0 and use_geometry:
            return
        if addr == 0x88661B60:
            if use_prediction:
                return
            cpu.mem_write(state+0xCF0, struct.pack('>f', delay))
        cpu.reg_write(ppc.UC_PPC_REG_PC, cpu.reg_read(ppc.UC_PPC_REG_LR))

    for addr in SERVICES.values():
        cpu.hook_add(uc.UC_HOOK_CODE, service, None, addr, addr)

    idle_calls = []

    def record_idle(cpu, addr, size, _):
        arg = cpu.reg_read(ppc.UC_PPC_REG_FPR0+1)
        idle_calls.append((cpu.reg_read(ppc.UC_PPC_REG_3), struct.unpack('>d', struct.pack('>Q', arg))[0]))

    cpu.hook_add(uc.UC_HOOK_CODE, record_idle, None, IDLE, IDLE)

    def replay(start):
        calls.clear()
        idle_calls.clear()
        vectors.vr.clear()
        if use_line:
            cpu.mem_write(line+16, bytes([0xA5])*32)
        if use_geometry:
            cpu.mem_write(state+0xC5C, bytes([0xA5])*28)
            vectors.vr.update({126: bytes(16), 127: bytes(16)})
            word(state+0xC70, 777)
        word(actor+0x3BC, 17)
        cpu.mem_write(state+0xFA5, bytes([7]))
        cpu.mem_write(state+0xFBA, bytes([7]))
        cpu.mem_write(state+0xFC0, bytes([2, 3]))
        cpu.mem_write(state+0xCE0, b'\xa5'*49)
        cpu.mem_write(state+0xCF0, struct.pack('>f', 99))
        for reg, val in [(1, 0x1FF00), (3, actor), (4, blocked)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+reg, val)
        stop = 0x886A4FF0
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(start, stop, count=3000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError('Unexpected receiver exit')
        expected = [(a, args, blocked, int(not blocked)) for a, args in
                    zip(SERVICES.values(), ([ball, line] if use_geometry else [123, 456],
                                            [actor], [timer if use_prediction else 789]))]
        if calls != expected:
            raise AssertionError((calls, expected))
        wanted = [(user, delay)] if not blocked and x > -800 and abs(y) > 200 else []
        if idle_calls != wanted:
            raise AssertionError((idle_calls, wanted))
        return bytes(cpu.mem_read(state, 4096)), bytes(cpu.mem_read(actor, 1024))

    cases = writes = queried = 0
    for blocked, tag, hand, x, y, delay in itertools.product(
            [0, 1, 255], [0, 0x7C161A2B], [0xDA554856, 0x750B5A10],
            [-801, -800, -799], [-201, -200, 0, 200, 201], [7.5, 8, 8.5]):
        word(side+12, hand)
        word(layer+384, tag)
        cpu.mem_write(state+0x8E0, struct.pack('>f', x))
        cpu.mem_write(state+0xC6C, struct.pack('>f', y))
        original = replay(START)
        if original != replay(entry):
            raise AssertionError((blocked, tag, hand, x, y, delay))
        queried += len(idle_calls)
        writes += original[0][0xFC0] != 2
        cases += 1
    print(f'{cases} receiver calls matched, {queried} Idle queries, {writes} directional updates')

    # Use the real timing update in both callers. Only the range and player
    # setup services remain supplied. Poison the whole timing block per call.
    use_prediction = True
    for addr, val in [(actor+88, timer), (timer+204, actor), (actor+180, timer),
                      (timer+136, pred), (pred+1440, samples), (actor+76, side),
                      (side+36, side), (side+48, side), (side+12, 0xDA554856),
                      (layer+384, 0x7C161A2B)]:
        word(addr, val)
    blocked, y = 0, 201
    cpu.mem_write(state+0xC6C, struct.pack('>f', y))
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp)/'timing.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/timing.c'), '-lm', '-o', str(lib)], check=True)
        timing = ct.CDLL(str(lib)).ts4_receiver_timing
        timing.argtypes = [ct.POINTER(Timing), ct.POINTER(Sample), ct.c_int, ct.c_float,
                           ct.c_float, ct.c_uint32, ct.c_int32]
        cases = writes = 0
        for n, direction, tag, x, clock, velocity in itertools.product(
                [0, 1, 5], [-1, 1], [0, 0xA2EDA1E7], [-5, -2, 0.0, -0.0, 1, 4, 6], [92, 94, 103],
                [(3, 4, 0), (2, -3, 6)]):
            data = (Sample*n)()
            word(pred+1444, samples+48*n)
            word(side+176, tag)
            word(side+784, clock)
            cpu.mem_write(state+0x8E0, struct.pack('>4f', x, 0, 7, 1))
            for i, sample in enumerate(data):
                sample.tick = 100+i
                sample.pos[:] = (direction*(2.0*i-4) if velocity[2] else direction*(2*i-4), i, 3*i)
                sample.vel[:] = tuple(i*v for v in velocity)
                cpu.mem_write(samples+48*i, struct.pack('>8fII', *sample.pos, 1, *sample.vel, 0,
                                                       0, sample.tick))
            out = Timing()
            index = timing(out, data, n, x, 7, tag, clock)
            delay = out.frames
            expected = struct.pack('>9fi2fB', *out.basis, out.frames, out.gap, out.lower, out.upper,
                                   out.speed, out.base, out.value, out.ability, out.good)
            original = replay(START)
            actual = original[0][0xCE0:0xD11]
            if actual != expected or original != replay(entry):
                raise AssertionError((n, direction, tag, x, clock, index, actual.hex(), expected.hex()))
            writes += original[0][0xFC0] != 2
            cases += 1
        print(f'{cases} prediction-driven timing blocks matched, {writes} directional updates')

        # Include the real player geometry update and both intersection calls.
        use_geometry = True
        for addr, val in [(actor+44, tuning), (actor+104, line), (line+48, actor),
                          (side+92, ball), (ball+32, ball+256), (ball+36, pred)]:
            word(addr, val)
        cpu.mem_write(tuning+0x75C, struct.pack('>f', 20))
        cpu.mem_write(ball+320, struct.pack('>4f', 10, 25, -8, 1))
        path = Path(tmp)/'movement.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/movement.c'), str(ROOT/'ref/gameplay/player.c'),
                        '-lm', '-o', str(path)], check=True)
        movement = ct.CDLL(str(path))
        move = movement.mv_receiver_update
        move.argtypes = [ct.POINTER(Space), Point, ct.c_uint32, Point, Point, ct.c_float,
                         Point, ct.POINTER(Sample), ct.c_int, ct.c_int32]

        def check_geometry(space, y, delay):
            original = replay(START)
            actual = struct.unpack('>5fif', original[0][0xC5C:0xC78])
            expected = tuple(getattr(space, field) for field, _ in Space._fields_)
            if not all(math.isclose(a, b, rel_tol=2e-6, abs_tol=2e-5)
                       for a, b in zip(actual, expected)) or original != replay(entry):
                raise AssertionError((n, tag, x, z, actual, expected))
            flags = (*original[0][0xFC0:0xFC2], *struct.unpack('>i', original[1][0x3BC:0x3C0]))
            wanted = (int(y > 200), int(y < -200), 40) if abs(y) > 200 and delay < 8 else (2, 3, 17)
            if flags != wanted or actual[5] != space.nearest:
                raise AssertionError((flags, wanted, actual[5], space.nearest))
            return original

        cases = different = writes = 0
        for n, tag, x, z, vector, origin in itertools.product(
                (0, 5), (0x317C51B7, 0xA2EDA1E7, 0), (-3, 0, 1, 15), (-201, 0, 201),
                [(1, 0), (-1, 0), (0, 1), (0.6, 0.8)], [(0, 0), (-12, 7), (1, -3)]):
            word(pred+1444, samples+48*n)
            word(side+176, tag)
            word(side+784, 94)
            cpu.mem_write(state+0x8E0, struct.pack('>4f', x, 0, z, 1))
            cpu.mem_write(line+16, struct.pack('>8f', origin[0], 0, origin[1], 0,
                                               vector[0], 0, vector[1], 0))
            data = (Sample*n)()
            for i, sample in enumerate(data):
                sample.tick = 100+i
                sample.pos[:] = (2*i-4, 0, i)
                cpu.mem_write(samples+48*i, struct.pack('>8fII', *sample.pos, 1, 3, 0, 4, 0,
                                                       0, sample.tick))
            space = Space(nearest=777)
            move(space, Point(x, z), tag, Point(*origin), Point(*vector), 20,
                 Point(10, -8), data, n, 94)
            timing(out, data, n, x, z, tag, 94)
            delay, y = out.frames, space.lateral
            original = check_geometry(space, y, delay)
            cases += 1
            different += n > 0 and space.nearest != delay
            writes += original[0][0xFC0] != 2
        print(f'{cases} geometry cases matched, {different} distinct tick choices, {writes} updates')

        # Run all three real setup services, including line construction.
        use_line = True
        word(side+784, 94)
        line_fn = movement.mv_receiver_line
        line_fn.argtypes = [ct.POINTER(Sample), ct.c_int, ct.c_int, Point, Point,
                            ct.POINTER(Point), ct.POINTER(Point)]
        start, end = Point(-2, 3), Point(6, 3)
        cpu.mem_write(ball+512, struct.pack('>8f', -2, 50, 3, 1, 6, 100, 3, 1))
        cases = writes = 0
        for n, current, tag, x, z, dx, dz in itertools.product(
                [0, 1, 5], [0, 2, 4], [0x317C51B7, 0xA2EDA1E7], [-3, 1],
                [-210, 0, 210], [-4, 0, 4], [0, 3]):
            if current >= max(n, 1):
                continue
            word(pred+1444, samples+48*n)
            word(pred+1468, current)
            word(side+176, tag)
            cpu.mem_write(state+0x8E0, struct.pack('>4f', x, 0, z, 1))
            data = (Sample*n)()
            for i, sample in enumerate(data):
                sample.tick = 100+i
                sample.pos[:] = (dx*i, 50-i*i, dz*i)
                sample.vel[:] = (3, 0, 4)
                cpu.mem_write(samples+48*i, struct.pack('>8fII', *sample.pos, 1, *sample.vel,
                                                       0, 0, sample.tick))
            point, direction = Point(), Point()
            if not line_fn(data, n, current, start, end, point, direction):
                raise AssertionError('Rejected valid line')
            space = Space(nearest=777)
            move(space, Point(x, z), tag, point, direction, 20, Point(10, -8), data, n, 94)
            timing(out, data, n, x, z, tag, 94)
            y, delay = space.lateral, out.frames
            original = check_geometry(space, y, delay)
            received = struct.unpack('>8f', cpu.mem_read(line+16, 32))
            target_line = (point.x, 0, point.z, 0, direction.x, 0, direction.z, 0)
            if not all(math.isclose(a, b, rel_tol=2e-6, abs_tol=2e-5)
                       for a, b in zip(received, target_line)):
                raise AssertionError((n, current, tag, x, z, dx, dz, received, target_line))
            writes += original[0][0xFC0] != 2
            cases += 1
        print(f'{cases} complete receiver calls matched, {writes} directional updates')


if __name__ == '__main__':
    main()
