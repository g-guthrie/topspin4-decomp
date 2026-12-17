#!/usr/bin/env python3
"""Replay layer selection, weight fallback, Idle timing and the motion layer walk."""
import ctypes as ct
import hashlib
import itertools
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from check_swing_signal import SHA256
from decomp_survey import Image


class Layer(ct.Structure):
    _fields_ = [(n, ct.c_float) for n in ('weight', 'start', 'end', 'curve')]
    _fields_ += [('tag', ct.c_uint32), ('contact', ct.c_uint16)]


def machine():
    cpu, word = setup()
    image = Image(ROOT / 'orig/54540859/Swing_DLL.dll')
    if hashlib.sha256(image.b).hexdigest() != SHA256:
        raise SystemExit('Unexpected Swing image')
    blocks = [(0x886C48C8, 0xA4), (0x886C4638, 0x58), (0x886C66C0, 0x88),
              (0x886C7C28, 0x78), (0x886C7DD8, 0xA0), (0x886D5028, 0x8C),
              (0x886C3658, 0xE0), (0x8856AC70, 0x78)]
    for page in {addr & ~4095 for addr, _ in blocks}:
        cpu.mem_map(page, 4096)
    for addr, length in blocks:
        cpu.mem_write(addr, b''.join(struct.pack('>I', w) for w in image.words(addr, length)))
    user, stack, cfg, ptrs, target = 0x10000, 0x11000, 0x12000, 0x13000, 0x14000
    for addr, val in [(user+8, cfg), (user+12, stack), (user+40, stack-48),
                      (cfg+16, cfg), (cfg+72, cfg), (stack+32, cfg), (cfg+20, cfg),
                      (stack+92, ptrs)]:
        word(addr, val)
    cpu.mem_write(cfg+320, struct.pack('>f', 0.625))
    visits = []

    def visit(cpu, addr, size, data):
        idx = cpu.reg_read(ppc.UC_PPC_REG_6)
        if cpu.mem_read(ptrs+4*idx, 4) != struct.pack('>I', cpu.reg_read(ppc.UC_PPC_REG_5)):
            raise AssertionError('Wrong layer pointer')
        visits.append(idx)
        cpu.reg_write(ppc.UC_PPC_REG_PC, addr+4)

    cpu.hook_add(uc.UC_HOOK_CODE, visit, None, 0x886D508C, 0x886D508C)

    def call(start, arg, delay):
        stop = 0x886D5FF0
        cpu.reg_write(ppc.UC_PPC_REG_1, 0x1FF00)
        cpu.reg_write(ppc.UC_PPC_REG_3, arg)
        cpu.reg_write(ppc.UC_PPC_REG_4, stack)
        cpu.reg_write(ppc.UC_PPC_REG_FPR0+1, struct.unpack('>Q', struct.pack('>d', delay))[0])
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(start, stop, count=1000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        return ct.c_int(cpu.reg_read(ppc.UC_PPC_REG_3)).value

    def replay(layers, order, now, flag, delay):
        for i, layer in enumerate(layers):
            p = 0x15000+512*i
            word(p+4, p+128)
            word(p+136, p+256)
            word(p+108, p+384)
            word(p+384, layer.tag)
            cpu.mem_write(p+32, struct.pack('>3f', layer.weight, layer.start, layer.end))
            cpu.mem_write(p+268, struct.pack('>H', layer.contact))
            cpu.mem_write(p+336, struct.pack('>f', layer.curve))
        for i, index in enumerate(order):
            word(ptrs+4*i, 0x15000+512*index)
        word(stack+96, ptrs+4*len(order))
        cpu.mem_write(stack+24, struct.pack('>f', now))
        cpu.mem_write(cfg+85, bytes([flag]))
        idx = call(0x886C66C0, stack, delay)
        idle = call(0x886C7DD8, user, delay)
        call(0x886C7C28, user, delay)
        weight, = struct.unpack('>d', struct.pack('>Q', cpu.reg_read(ppc.UC_PPC_REG_FPR0+1)))
        visits.clear()
        if idx >= 0:
            for off in (8, 20, 32):
                cpu.mem_write(target+off, struct.pack('>II', 0x18000, 0x18040))
            call(0x886D5028, target, delay)
            for off in (8, 20, 32):
                if cpu.mem_read(target+off, 4) != cpu.mem_read(target+off+4, 4):
                    raise AssertionError('Motion vectors not cleared')
        return idx, idle, struct.pack('>f', weight), visits
    return replay


def main():
    replay = machine()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'layers.so'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC',
                        str(ROOT/'ref/gameplay/swing_category.c'), '-lm', '-o', str(path)], check=True)
        lib = ct.CDLL(str(path))
        ptr = ct.POINTER(Layer)
        lib.sc_layer_index.argtypes = [ct.POINTER(ptr), ct.c_int, ct.c_float, ct.c_int]
        lib.sc_layer_walk.argtypes = [ct.POINTER(ptr), ct.c_int, ct.c_int, ct.POINTER(ct.c_int)]
        lib.sc_layer_weight.argtypes = [ptr, ct.c_float]
        lib.sc_layer_weight.restype = ct.c_float
        lib.sc_idle_before.argtypes = [ptr, ct.c_float, ct.c_float]
        cases = walks = 0
        for order, now, flag, mask, delay in itertools.product(
                [(), (0,), (0, 1, 2), (0, 1, 2, 0)], [-1, 0, 4, 8, 9, 32, 33],
                (0, 1), range(8), (0, 7.5, 8, 12)):
            layers = [Layer(w, a, b, scale, tag, i if mask & (1 << i) else 0xFFFF)
                      for i, (w, a, b, scale, tag) in enumerate(
                          [(1, 0, 8, -0.0, 0), (-1, 4, 32, 0.75, 0x7C161A2B), (0, 0, 40, -1, 0)])]
            expected = replay(layers, order, now, flag, delay)
            arr = (ptr*len(order))(*(ct.pointer(layers[i]) for i in order))
            idx = lib.sc_layer_index(arr, len(order), now, flag)
            selected = arr[idx] if idx >= 0 else None
            weight = lib.sc_layer_weight(selected, 0.625)
            idle = lib.sc_idle_before(selected, now, delay)
            visits = (ct.c_int*len(order))()
            n = lib.sc_layer_walk(arr, len(order), idx, visits)
            actual = idx, idle, struct.pack('>f', weight), list(visits[:n])
            if actual != expected:
                raise AssertionError((order, now, flag, mask, delay, actual, expected))
            cases += 1
            walks += idx >= 0
        print(f'{cases} layer selections, weights and Idle tests matched, {walks} walks')


if __name__ == '__main__':
    main()
