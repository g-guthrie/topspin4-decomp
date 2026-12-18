#!/usr/bin/env python3
"""Compare controller stops, judge priority and point-end records with Swing."""
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image

JUDGE, POST = 0x886A8170, 0x886A5718


class Inputs(ct.Structure):
    _fields_ = [(n, ct.c_int) for n in (
        'locked scheduled busy own_turn server_check server_id player_id partner_id doubles '
        'playing partner_playing allow_net clock net_tick net_argument fault_tick miss_tick extra_tick'
    ).split()] + [('ball_mode', ct.c_uint32)]


class Event(ct.Structure):
    _fields_ = [('reason', ct.c_uint32), ('argument', ct.c_int32)]


class Record(ct.Structure):
    _fields_ = [('tick', ct.c_int32), ('next_tick', ct.c_int32), ('reason', ct.c_uint32),
                ('posted', ct.c_uint8), ('animation', ct.c_uint8), ('partner', ct.c_uint8)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    for addr, length in [(JUDGE, 0x34C), (POST, 0x1D8), (0x8866E250, 0x94),
                         (0x8867BB18, 0x60), (0x8856AC70, 0x78)]:
        cpu.mem_map(addr & ~4095, 4096)
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, length)))
    cpu.mem_map(0x88D45000, 4096)  # no descriptor sink
    ctrl, player, partner, match, flow = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    team, rules, ball, info, result = 0x15000, 0x16000, 0x17000, 0x18000, 0x19000
    for a, v in [(ctrl+28, player), (player+72, match), (player+76, team),
                 (player+140, result), (match+48, flow), (match+68, rules),
                 (match+72, info), (match+92, ball+512), (ball+544, ball),
                 (match+16, team+256), (team+256, team), (team+16, team+512),
                 (team+512, player), (team+516, partner), (flow+112, 1024-112),
                 (flow+124, 0), (player+24, 0)]:
        word(a, v)
    for p in (player, partner):
        word(p+128, p+512)
        word(p+132, p+768)

    def byte(addr, value):
        cpu.mem_write(addr, bytes([value]))

    events, callbacks = [], []

    def hook(cpu, addr, size, _):
        if addr == POST:
            ptr = cpu.reg_read(ppc.UC_PPC_REG_4)
            events.append((struct.unpack('>I', cpu.mem_read(ptr, 4))[0],
                           ct.c_int32(cpu.reg_read(ppc.UC_PPC_REG_5)).value))
            return
        callbacks.append(addr)
        if addr == 0x886A57A4:
            cpu.reg_write(ppc.UC_PPC_REG_3, 123)
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    for addr in (POST, 0x886A57A4, 0x886A57C8, 0x886A57DC, 0x886A57E4):
        cpu.hook_add(uc.UC_HOOK_CODE, hook, None, addr, addr)

    def replay(x, posted, direct=None):
        events.clear()
        callbacks.clear()
        word(player+20, x.player_id)
        word(partner+20, x.partner_id)
        word(team+20, team+512+(8 if x.doubles else 4))
        word(team+40, int(not x.own_turn))
        word(team+44, 2 if x.doubles else 1)
        word(flow+784, x.clock)
        byte(flow+808, x.locked)
        byte(flow+810, x.allow_net)
        byte(flow+1024+224*x.player_id+220, x.scheduled)
        byte(flow+1024+224*x.partner_id+220, 0)
        byte(info+8, x.busy)
        byte(rules+136, x.server_check)
        word(rules+140, x.server_id)
        for off, val in [(44, x.ball_mode), (176, x.fault_tick), (184, x.extra_tick),
                         (216, x.net_tick), (224, x.net_argument), (232, x.miss_tick)]:
            word(ball+off, val)
        byte(player+788, x.playing)
        byte(partner+788, x.partner_playing)
        byte(player+652, 7)
        byte(partner+652, 8)
        cpu.mem_write(result, struct.pack('>iiIB', -3, -4, 5, posted))
        stop = 0x886A8FF0
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1FF00)
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.reg_write(ppc.UC_PPC_REG_3, player if direct else ctrl)
        if direct:
            word(ctrl+512, direct.reason)
            cpu.reg_write(ppc.UC_PPC_REG_4, ctrl+512)
            cpu.reg_write(ppc.UC_PPC_REG_5, direct.argument)
        cpu.emu_start(POST if direct else JUDGE, stop, count=800)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError('Unexpected judge exit')
        record = (*struct.unpack('>iiIB', cpu.mem_read(result, 13)),
                  cpu.mem_read(player+652, 1)[0], cpu.mem_read(partner+652, 1)[0])
        return cpu.reg_read(ppc.UC_PPC_REG_3), events, record, callbacks
    return replay


def main(lib):
    replay = machine()
    judge = lib.rules_judge_stop
    judge.argtypes = [ct.POINTER(Inputs), ct.POINTER(Event)]
    register = lib.rules_register_end
    register.argtypes = [ct.POINTER(Record), Event, ct.c_int, ct.c_int, ct.c_int]
    cases = 0
    reasons = set()

    def compare(x, posted, direct=None):
        nonlocal cases
        event = direct or Event()
        answer = None if direct else judge(x, event)
        rec = Record(-3, -4, 5, posted, 7, 8)
        changed = register(rec, event, x.locked, x.doubles, 123)
        expected = [(event.reason, event.argument)] if event.reason else []
        calls = [] if not changed else ([] if x.locked else [0x886A57A4]) + [0x886A57C8, 0x886A57DC, 0x886A57E4]
        actual, emitted, record, trace = replay(x, posted, direct)
        if ((answer is not None and answer != actual) or emitted != expected or trace != calls
                or record != tuple(getattr(rec, name) for name, _ in Record._fields_)):
            raise AssertionError((cases, answer, actual, expected, emitted, record, trace))
        reasons.add(event.reason)
        cases += 1

    for mask, scheduled in product(range(16), [0, 1]):
        compare(Inputs(mask&1, scheduled, (mask>>1)&1, (mask>>2)&1, 0, 4, 0, 1,
                       (mask>>3)&1, 0, 0, 1, 100, 100, 42, 100, 100, 100, 0x8F903DFB), 0)
    for doubles, server, playing, partner, mode, net, net_tick, fault, miss, extra in product(
            range(2), [-1, 0, 1, 2], range(2), range(2), [0, 0x8F903DFB, 0x02315629],
            range(2), [99, 100], [99, 100], [-1, 99, 100, 101, 0x7FFFFFFF], [99, 100]):
        x = Inputs(0, 0, 0, 1, server >= 0, server, 0, 1, doubles, playing, partner, net,
                   100, net_tick, 42, fault, miss, extra, mode)
        compare(x, 0)
    if reasons != {0, 0x79EE9B03, 0xC9238771, 0x5E11F1A7, 0xC222A5E0, 0x7DDEC718}:
        raise AssertionError(reasons)
    for reason, locked, posted, doubles in product(sorted(reasons-{0}), range(2), range(2), range(2)):
        compare(Inputs(locked=locked, partner_id=1, doubles=doubles), posted, Event(reason, 77))
    print(f'{cases} judge and registration cases matched, {len(reasons)-1} distinct reasons')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp)/'judge.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/rules.c'), '-o', str(lib)], check=True)
        main(ct.CDLL(str(lib)))
