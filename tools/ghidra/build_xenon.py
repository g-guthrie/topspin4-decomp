#!/usr/bin/env python3
"""Build a disposable Ghidra copy for Xenon VMX128 analysis.

Example (Ghidra 12.1.2, JDK 21):
    python3 tools/ghidra/build_xenon.py /opt/homebrew/opt/ghidra/libexec work/ghidra-xenon

Use the copy's support/analyzeHeadless with PowerPC:BE:64:A2ALT-32addr.
Use a fresh project so old instruction definitions are not reused. The overlay
covers the subset in the repeated-function survey, not all of Power ISA.
"""
import argparse
from pathlib import Path
import re
import shutil
import subprocess


# Noncontiguous high bits extend the five-bit AltiVec register selectors.
# These fields must be part of Ghidra's existing instruction token.
FIELDS = """
    xmemory=(4,10) xbhi=(0,1) xdhi=(2,3) xahi=(5,5) xatop=(10,10)
    xop=(6,9) xbit4=(4,4) xbit9=(9,9) xshift=(6,9) xc=(6,8)
    ximm=(16,20) xperm=(6,8) xrot=(6,7) xpair=(4,5) xpairhi=(9,10) xtrihi=(8,10)
    xcmp=(7,9) xrecord=(6,6)
    xd1=(21,25) xd2=(21,25) xd3=(21,25)
    xa1=(16,20) xa2=(16,20) xa3=(16,20)
    xb1=(11,15) xb2=(11,15) xb3=(11,15)
"""


def prepare(lang):
    common = lang / 'ppc_common.sinc'
    token = 'define token instr(32)'
    text = common.read_text()
    if text.count(token) != 1 or 'xmemory=' in text:
        raise ValueError('Expected an unmodified PowerPC instruction token')
    common.write_text(text.replace(token, token + FIELDS))

    # Later Power ISA variants assigned these encodings to other instructions.
    # Leaving them present silently selects the wrong instruction for some banks.
    for filename, names, count in [
        ('altivec.sinc', 'vcmpequd|vcmpne[bhw]|vcmpnez[bhw]', 14),
        ('ppc_isa.sinc', 'maddhd|maddhdu|maddld', 3),
    ]:
        path = lang / filename
        pattern = r'^:(?:' + names + r')\.?\s+[^\n]*\{[^}]*\}'
        result, removed = re.subn(pattern, '', path.read_text(), flags=re.M)
        if removed != count:
            raise ValueError(f'{filename}: expected {count} conflicts, found {removed}')
        path.write_text(result)
    shutil.copyfile(Path(__file__).with_name('xenon.sinc'), lang / 'xenon.sinc')
    spec = lang / 'ppc_64_isa_altivec_be.slaspec'
    with spec.open('a') as stream:
        stream.write('\n@include "xenon.sinc"\n')
    return spec


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('ghidra', type=Path, help='installation containing support/sleigh')
    parser.add_argument('destination', type=Path, help='new directory outside the installation')
    args = parser.parse_args()
    src, dst = args.ghidra.resolve(), args.destination.resolve()
    if not (src / 'support/sleigh').is_file() or dst.is_relative_to(src) or dst.exists():
        parser.error('Specify a Ghidra installation and a new separate destination')
    shutil.copytree(src, dst)
    spec = prepare(dst / 'Ghidra/Processors/PowerPC/data/languages')
    # A stale .sla must never stand in for a successful compile.
    output = spec.with_suffix('.sla')
    output.unlink(missing_ok=True)
    subprocess.run([dst / 'support/sleigh', spec], check=True)
    if not output.is_file() or not output.stat().st_size:
        raise RuntimeError('SLEIGH produced no decoder')
    print(output)


if __name__ == '__main__':
    main()
