#!/usr/bin/env python3
"""Compare the original sampler, Xbox draft, portable C and inline autoswing delay."""
import ctypes as ct
import hashlib
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import ppc_const as ppc

from check_clip_decision import Candidate, ENTRIES, HOST, KEYS, PLAYER, ROOT, TABLE
from check_movement_miss import setup
from check_swing_signal import SHA256
from decomp_survey import Image
from fn_check import compile_candidate
from xcoff import read_coff

SAMPLE, DRAFT, INLINE, CONVERT = 0x886C5998, 0x30000, 0x886DAAB0, 0x886DAB0C


def main():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    source = ROOT / 'src/xbox360/drafts/me_886C5998_nearmiss.c'
    obj = read_coff(compile_candidate(source, [], 60))
    code, refs = obj.function('ts4_clip_event_delay_886C5998')
    if refs:
        raise RuntimeError('Sampler requires relocation')
    cpu.mem_map(DRAFT, 4096)
    cpu.mem_write(DRAFT, code)
    for start, length in [(SAMPLE, 84), (INLINE, CONVERT-INLINE)]:
        cpu.mem_map(start & ~4095, 4096)
        cpu.mem_write(start, b''.join(struct.pack('>I', w) for w in image.words(start, length)))
    word(PLAYER, HOST)
    word(PLAYER+8, TABLE)
    word(TABLE+8, KEYS)
    for ch in range(2):
        word(PLAYER+0x30+4*ch, ENTRIES+64*ch)

    def sample(start, channel):
        output = 0x1D000
        cpu.mem_write(output, bytes.fromhex('7fc00000'))
        for i, val in [(1, 0x1F000), (3, PLAYER), (4, channel), (5, output),
                       (29, 5), (31, PLAYER)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+i, val)
        stop = CONVERT if start == INLINE else DRAFT+4092
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(start, stop, count=64)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError('Unexpected sample exit')
        if start == INLINE:
            bits = cpu.reg_read(ppc.UC_PPC_REG_FPR0+5)
            return struct.pack('>f', struct.unpack('>d', struct.pack('>Q', bits))[0])
        return bytes(cpu.mem_read(output, 4))

    with tempfile.TemporaryDirectory() as tmp:
        lib = Path(tmp) / 'delay.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(lib)], check=True)
        delay = ct.CDLL(str(lib)).sc_clip_event_delay
        delay.argtypes = [ct.POINTER(Candidate)]
        delay.restype = ct.c_float
        cases = 0
        for channel, key, bounds, blend, base in itertools.product(
                range(2), (0, 1, 7), [(1, 21), (21, 1), (-2, -2), (-9.1, 2.3)],
                [-0.25, 0, 0.49999997, 0.5, 0.50000006, 0.51, 1, 1.25], [-6, 0, 6]):
            c = Candidate(1, 1, *bounds, blend, base, 99)
            cpu.mem_write(HOST+72, struct.pack('>f', base))
            cpu.mem_write(ENTRIES+64*channel+12, struct.pack('>HHf', key, 3, blend))
            cpu.mem_write(KEYS+24*key+12, struct.pack('>ff', *bounds))
            results = [sample(SAMPLE, channel), sample(DRAFT, channel), struct.pack('>f', delay(c))]
            if channel == 1:
                results.append(sample(INLINE, channel))
            if len(set(results)) != 1:
                raise AssertionError((channel, key, bounds, blend, base, results))
            cases += 1
        print(f'{cases} sampler outputs matched, including {cases//2} inline autoswing comparisons')


if __name__ == '__main__':
    main()
