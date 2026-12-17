#!/usr/bin/env python3
"""Compare the movement-miss decision with Swing's PPC branch paths.

Start after the register-save call and stop before the register restore.
The three helper results and VMX128 distance are inputs on both sides.
No changes are made to the original image.
"""
import ctypes as ct
import hashlib
import random
import struct
import subprocess
import tempfile
from pathlib import Path

import unicorn as uc
from unicorn import ppc_const as ppc

from check_swing_signal import SHA256
from decomp_survey import Image

ROOT = Path(__file__).resolve().parents[1]
BASE, END = 0x88698BB0, 0x886992FC
PLAN, PLAYER, STATE, TUNE = 0x10000, 0x11000, 0x12000, 0x13000
MATCH, CLOCK, RALLY, SAMPLE = 0x14000, 0x15000, 0x16000, 0x17000
FLAGS, RECEIVER, TAG, STACK = 0x18000, 0x19000, 0x1A000, 0x20000


class Inputs(ct.Structure):
    _fields_ = [(name, ct.c_int) for name in (
        'state rally_active sample_index frames_left since_launch mode last_hitter_tag '
        'near_mirrored_x reach_within_range flag30 flag64 receiver_present receiver_count human'
    ).split()] + [('stick_value', ct.c_float), ('low_input_limit', ct.c_int),
                  ('elapsed', ct.c_int), ('elapsed_limit', ct.c_int),
                  ('distance', ct.c_float), ('allowance', ct.c_float), ('speed_limit', ct.c_float)]


def setup():
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    cpu = uc.Uc(uc.UC_ARCH_PPC, uc.UC_MODE_PPC64 | uc.UC_MODE_BIG_ENDIAN)
    cpu.ctl_set_tlb_mode(uc.UC_TLB_VIRTUAL)
    # Keep effective addresses 32-bit and enable floating point.
    cpu.reg_write(ppc.UC_PPC_REG_MSR, 0x2000)
    cpu.mem_map(PLAN, STACK - PLAN)
    cpu.mem_map(BASE & ~4095, 8192)
    for address, size in [(BASE, END - BASE), (0x880D0F70, 0x300), (0x8814B440, 4)]:
        if address != BASE:
            cpu.mem_map(address & ~4095, 8192)
        cpu.mem_write(address, b''.join(struct.pack('>I', w) for w in image.words(address, size)))

    def word(addr, value):
        cpu.mem_write(addr, struct.pack('>I', value & 0xffffffff))

    # Skip only the VMX vector arithmetic/loads. The final distance is
    # supplied at the store, leaving the scalar time and speed tests intact.
    for offset in [0xe0, 0xf0, 0xfc, 0x10c, 0x130, 0x134, 0x14c, 0x164, 0x168,
                   0x16c, 0x174, 0x17c, 0x180, 0x184, 0x188, 0x18c]:
        word(0x88699000 + offset, 0x60000000)
    for addr, val in {
        PLAN+0x154: PLAYER, PLAN+0x118: FLAGS, PLAN+0x2c: FLAGS,
        PLAYER+0x74: STATE, PLAYER+0x48: MATCH, PLAYER+0x4c: RALLY,
        PLAYER+0x2c: TUNE, PLAYER+0x94: RECEIVER, PLAYER+0x98: RECEIVER+16,
        RECEIVER+8: 0xc4ceeec0, PLAYER+0x88: TAG, MATCH+4: MATCH+0x100,
        MATCH+0x100: PLAYER, MATCH+0x30: CLOCK, MATCH+0x78: MATCH+0x200,
        MATCH+0x5c: SAMPLE+0x200, SAMPLE+0x224: SAMPLE+0x300,
        SAMPLE+0x8a0: SAMPLE, CLOCK+0x310: 100, RALLY+0x24: RALLY+0x100,
    }.items():
        word(addr, val)
    return cpu, word


def original(cpu, word, x, counter):
    for addr, val in {
        PLAN+0x10: x.state, PLAN+0x298: counter, PLAN+0x20: x.elapsed,
        STATE+0xbc8: x.sample_index, SAMPLE+0x24: 100+x.frames_left,
        RALLY+0x168: 100-x.since_launch, MATCH+0x200: x.mode,
        TAG+0x84: x.last_hitter_tag, RECEIVER+12: RECEIVER if x.receiver_present else 0,
        RECEIVER+0x40: x.receiver_count, TUNE+0x6cc: x.low_input_limit,
        TUNE+0x434: x.elapsed_limit,
    }.items():
        word(addr, val)
    for addr, val in [(FLAGS+0x30, x.flag30), (FLAGS+0x64, x.flag64), (PLAYER+0x10, x.human)]:
        cpu.mem_write(addr, bytes([val]))
    for addr, val in [(STATE+0x9d4, x.stick_value), (TUNE+0x1a0, x.allowance),
                      (TUNE+0x438, x.speed_limit)]:
        cpu.mem_write(addr, struct.pack('>f', val))
    cpu.reg_write(ppc.UC_PPC_REG_1, STACK)
    cpu.reg_write(ppc.UC_PPC_REG_3, PLAN)
    cpu.emu_start(BASE, 0x8856ACCC, count=256)
    if cpu.reg_read(ppc.UC_PPC_REG_PC) != 0x8856ACCC:
        raise RuntimeError('Unexpected exit')
    return cpu.reg_read(ppc.UC_PPC_REG_3) & 255, struct.unpack('>i', cpu.mem_read(PLAN+0x298, 4))[0]


def main():
    cpu, word = setup()
    x = Inputs()

    def substitute(machine, address, size, user):
        if address == 0x88699190:
            machine.mem_write(STACK-0x30, struct.pack('>f', x.distance))
        else:
            machine.reg_write(ppc.UC_PPC_REG_3, getattr(x, user))
        machine.reg_write(ppc.UC_PPC_REG_PC, address+4)

    for address, field in [(0x88698CFC, 'near_mirrored_x'), (0x88698DB0, 'near_mirrored_x'),
                           (0x88698EC0, 'near_mirrored_x'), (0x88699024, 'near_mirrored_x'),
                           (0x88698E20, 'reach_within_range'), (0x886992C8, 'rally_active'),
                           (0x88699190, 'distance')]:
        cpu.hook_add(uc.UC_HOOK_CODE, substitute, field, address, address)
    rng = random.Random(0x88698BA8)
    bit = lambda: rng.randrange(2)
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'movement.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-fPIC', '-shared',
                        str(ROOT / 'ref/gameplay/movement.c'), str(ROOT / 'ref/gameplay/player.c'), '-lm', '-o', str(path)], check=True)
        miss = ct.CDLL(str(path)).mv_swing_miss
        miss.argtypes = [ct.POINTER(Inputs), ct.POINTER(ct.c_int)]
        for state in range(-1, 24):
            for _ in range(256):
                index = rng.choice([-1, 0, 0])
                x = Inputs(state, bit(), index, rng.choice([-21, -20, -1, 0, 1, 6]),
                           rng.choice([20, 21]), 1+bit(), rng.choice([0, 0x2c59faea]),
                           bit(), bit(), bit(), bit(), bit(), rng.choice([-1, 10, 11]), bit(),
                           rng.choice([0.24, 0.25]), 3, 10 if index == -1 else 10+bit(), 10,
                           rng.choice([0, 20, 80]), 20, rng.choice([0, 5, 6, 100]))
                start = rng.randrange(4)
                expected = original(cpu, word, x, start)
                count = ct.c_int(start)
                actual = miss(ct.byref(x), ct.byref(count)), count.value
                if actual != expected:
                    print({k: getattr(x, k) for k, _ in x._fields_})
                    raise SystemExit(f'counter={start}: PPC {expected}, C {actual}')
    print('6400 movement-miss decisions and counter updates matched')


if __name__ == '__main__':
    main()
