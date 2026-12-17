#!/usr/bin/env python3
"""CLI: translate every small unnamed function, verify, emit sources + specs.

  python3 tools/asm2c/run.py [--max-size 0x100] [--chunk 200] [--jobs 4]
        [--prefix fk] [--family K] [--work DIR] [--limit N]
        [--variants 10,20,11,21,00,01] [--flagsets ,O1]

Stages
 1. select fn_* .text symbols <= max-size minus work/gen_exclude.txt;
 2. for each compiler flag set (--flagsets: '' = base flags, O1 = /O1; many
    original modules were built with /O1) and each variant (mode,orient)
    translate still-unmatched functions, write scratch .c files of `chunk`
    functions under --work, run tools/fn_check.py once per file, keep MATCHes.
    A variant whose C text equals one already tried for that flag set is skipped;
 3. write src/xbox360/<prefix>[_<flagset>]_NNN.c with only matched functions and
    re-check each file (plus `cc -fsyntax-only`), then write
    work/specs/<family>/<stem>.json ("flags" lists the compiler flags).  Functions
    that call each other are never put in the same file (the compiler would
    inline the callee, and the integrated build would no longer match).
Prints per-category failure counts.  Results are cached in --work/state.pkl so
the run can be resumed or re-run after generator improvements (--fresh to
discard).  Does not touch git, matching.py or any other repo file.
"""
import argparse, collections, hashlib, json, os, pickle, re, struct, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import emit, frame, source, translate
from source import ROOT


# /Oc (no divide-by-zero trap): LT1 found the game project was built with it; a target with
# divw/divwu and no twllei/twi needs it, and it changes nothing for other functions
FLAGSETS = {'': [], 'O1': ['/O1'], 'Oc': ['/Oc'], 'O1Oc': ['/O1', '/Oc'],
            'VMX': ['/QVMXReserve'], 'O1VMX': ['/O1', '/QVMXReserve']}


def categorize(reason):
    return re.sub(r'(0x)?[0-9A-Fa-f]{6,}|\d+$', '', reason).strip() or 'other'


def translate_all(names, dis, env, variant):
    """variant = mode digit, orient digit, then optional letters: u = no signed-type
    inference, v = volatile stores, V = volatile loads and stores, L = volatile loads,
    R = a loop break whose exit only returns is written as that return, J = arms that return
    early still join at their shared tail block, j = join shared tails inside loops,
    P = retain multiply-add results as locals, B = retain signed carry comparison results,
    w = void returns and tail calls as statements,
    z = zero word stores (and the store after each) volatile, F = stack-frame model (frame plans
    chosen by an early frame check, see frame_select), x = without the T1 loop-exit join."""
    mode, orient, signed = int(variant[0]), int(variant[1]), 'u' not in variant
    vol = 2 if 'V' in variant else 1 if 'v' in variant else 3 if 'L' in variant else 0
    res, fails = {}, {}
    for name, addr, size in names:
        lines = dis.lines(name)
        if not lines:
            fails[addr] = 'nolookup'; continue
        try:
            res[addr] = translate.gen(lines, env, mode, orient, signed, vol, rbrk='R' in variant, cjoin='J' in variant,
                                       vret='w' in variant, volz='z' in variant, xjoin='x' not in variant,
                                       ljoin='j' in variant, products='P' in variant, carry_local='B' in variant)
        except translate.Skip as e:
            fails[addr] = str(e)
        except Exception as e:  # generator bug: keep going, report as category
            fails[addr] = 'EXC ' + type(e).__name__
    return res, fails


PLANS = ('word', 'tight', 'fill')


def frame_select(res, dis, a2name, work, tag, flags, jobs, chunk=200, stats=None):
    """Variant letter F (stack-frame model): every result with stack locals is rendered
    once per frame plan (frame.split), all plans are compiled in batches and the first
    plan whose frame size and local offsets equal the original's is kept (the unsplit text
    when it already agrees).  When no plan agrees the unsplit text is kept.  Results
    without stack locals pass."""
    cands = {}            # addr -> [(plan, result)]
    keep = {}
    for a, r in res.items():
        if is_cpp(r) or not frame.DECL.search(r['body']):
            keep[a] = r; continue
        opts, seen = [], set()
        for p in PLANS + ('-',):
            b = r['body'] if p == '-' else frame.split(r['body'], p)
            if b is not None and b not in seen:
                seen.add(b); opts.append((p, dict(r, body=b)))
        cands[a] = opts
    tl = lambda a: dis.lines(a2name[a])
    jobsl = []
    nplan = max((len(v) for v in cands.values()), default=0)
    for k in range(nplan):
        sel = sorted(a for a, v in cands.items() if len(v) > k)
        for i in range(0, len(sel), chunk):
            jobsl.append((k, sel[i:i + chunk]))
    def one(ix):
        k, grp = jobsl[ix]
        return k, frame.frame_check({a: cands[a][k][1] for a in grp}, tl, str(work / f'fr{tag}_{ix:03d}.c'), flags)
    with ThreadPoolExecutor(jobs) as ex:
        got = list(ex.map(one, range(len(jobsl))))
    ok = collections.defaultdict(dict)
    for k, fc in got:
        for a, v in fc.items():
            ok[a][k] = v
    st = collections.Counter()
    for a, opts in cands.items():
        fc = ok.get(a, {})
        good = [k for k in sorted(fc) if fc[k][0]]
        unsplit = next(k for k, (p, r) in enumerate(opts) if p == '-')
        if unsplit in good:
            keep[a] = opts[unsplit][1]; st['frame ok -'] += 1
        elif good:
            keep[a] = opts[good[0]][1]; st['frame ok ' + opts[good[0]][0]] += 1
        else:
            # no plan gives the original frame: keep the unsplit text (a near miss may differ
            # only in the stwu immediate, which permutation can still fix)
            keep[a] = opts[unsplit][1]; st['frame differs'] += 1
    if stats is not None:
        stats.update(st)
    return keep


_FLOAT_READ = re.compile(
    r'\*\((float|double) \*\)(?:lbl_([0-9A-F]{8})\b|\(\(char \*\)\(ts4_word\)\(\(ts4_word\)lbl_([0-9A-F]{8})\) \+ (\d+)\))'
    r'(?!\s*(?:=(?!=)|[+*/-]=))')


def float_literals(body, image):
    """Try exact binary32/64 literals for nonvolatile reads of aligned .rdata."""
    def replace(match):
        addr = int(match[2] or match[3], 16) + int(match[4] or 0)
        single = match[1] == 'float'
        size = 4 if single else 8
        if addr % size or not any(name == '.rdata' and base <= addr <= base + min(vs, rs) - size
                                  for name, base, vs, rs, _ in image.secs):
            return match[0]
        data = struct.pack('>I' if single else '>II', *image.words(addr, size))
        bits = int.from_bytes(data, 'big')
        # Skip nonfinite values, subnormals and negative zero.
        shift, mask = (23, 255) if single else (52, 2047)
        exponent = (bits >> shift) & mask
        if exponent == mask or (exponent == 0 and bits):
            return match[0]
        value, = struct.unpack('>f' if single else '>d', data)
        suffix = 'f' if single else ''
        return f'({value!r}{suffix})'
    return _FLOAT_READ.sub(replace, body)


def digest(r):
    """Identity of a translation result (variants that render identically are not re-checked).
    Stable across processes (it is stored in the state file), so not `hash()`."""
    key = repr((r['sig'], r['body'], sorted(r['protos'].items()), r.get('vthunk')))
    return hashlib.md5(key.encode()).hexdigest()


def is_cpp(r):
    """vcall thunks are reproduced from C++ (pointer to virtual member), so they go to .cpp files."""
    return 'vthunk' in r


def near_misses(out, n2a):
    """{addr: differing-instruction count} for FAIL lines of a fn_check run whose
    candidate has the target's size and relocation layout (permutation candidates)."""
    res = {}
    for l in out.splitlines():
        m = re.match(r'FAIL (\S+) vs .*?: (.*)$', l)
        if m and m.group(1) in n2a and 'size' not in m.group(2) and 'relocation layout' not in m.group(2):
            d = re.search(r'(\d+) differing instruction', m.group(2))
            if d:
                res[n2a[m.group(1)]] = int(d.group(1))
    return res


def check_chunks(res, addrs, work, tag, chunk, jobs, flags=(), near=None, compile_timeout=60, timed_out=None):
    """Verify addrs in files of `chunk` (C and C++ results in separate files);
    returns the set of matched addresses.  `near` (a dict) collects near misses
    {addr: differing-instruction count}."""
    groups = []
    for cpp in (False, True):
        sel = [a for a in addrs if is_cpp(res[a]) == cpp]
        groups += [(cpp, sel[i:i + chunk]) for i in range(0, len(sel), chunk)]
    def check_group(cpp, grp, key):
        path = work / f'{tag}_{key}.{"cpp" if cpp else "c"}'
        try:
            out, maps = emit.run_group(res, grp, path, flags=flags, cpp=cpp,
                                       compile_timeout=compile_timeout)
        except TimeoutError as exc:
            if len(grp) == 1:
                print(f'{exc} (0x{grp[0]:08X}, unverified)', file=sys.stderr, flush=True)
                if timed_out is not None:
                    timed_out.add(grp[0])
                return set()
            mid = len(grp) // 2
            return (check_group(cpp, grp[:mid], key + 'a') |
                    check_group(cpp, grp[mid:], key + 'b'))
        ok, _, _ = emit.parse_check(out)
        n2a = {n: a for n, a in maps}
        if near is not None:
            near.update(near_misses(out, n2a))
        return {n2a[n] for n in ok if n in n2a}
    def one(ix):
        return check_group(*groups[ix], f'{ix:03d}')

    with ThreadPoolExecutor(jobs) as ex:
        return set().union(*ex.map(one, range(len(groups)))) if groups else set()


def split_files(addrs, matched, a2name, chunk):
    """Distribute functions over files of at most `chunk` functions such that no
    function calls (or is called by) another function of the same file."""
    files = []  # [(members, own names, called names)]
    for a in addrs:
        r = matched[a]
        own = a2name.get(a)
        calls = set(r['protos'])
        for f in files:
            if len(f[0]) < chunk and not (own in f[2]) and not (f[1] & calls):
                f[0].append(a); f[2].update(calls)
                if own: f[1].add(own)
                break
        else:
            files.append(([a], {own} if own else set(), set(calls)))
    return [f[0] for f in files]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--max-size', type=lambda x: int(x, 0), default=0x100)
    ap.add_argument('--chunk', type=int, default=200)
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--prefix', default='fk')
    ap.add_argument('--family', default='K')
    ap.add_argument('--out-dir', type=Path, default=ROOT / 'src' / 'xbox360')
    ap.add_argument('--spec-dir', type=Path)
    ap.add_argument('--work', type=Path, default=Path(tempfile.gettempdir()) / 'asm2c-work')
    ap.add_argument('--limit', type=int, default=0, help='only the first N candidates (testing)')
    ap.add_argument('--variants', default='10,10v,10V,10L,20,20v,20V,11,10u', help='mode+orient digits (mode 4 prefers known direct callee arities); u = no signed-type inference, v/V/L = volatile stores / loads+stores / loads')
    ap.add_argument('--flagsets', default=',O1', help='comma list of compiler flag sets: "" (base), O1, Oc, O1Oc, VMX, O1VMX')
    ap.add_argument('--skip-addrs', default='', help='file of extra addresses (hex per line) to skip, e.g. ones already matched elsewhere')
    ap.add_argument('--only-addrs', default='', help='file of addresses (hex per line): verification passes try only these')
    ap.add_argument('--compile-timeout', type=int, default=60,
                    help='seconds per search compile before splitting a batch (0 disables)')
    ap.add_argument('--fresh', action='store_true')
    ap.add_argument('--changed-only', action='store_true',
                    help='check only translations that differ from the pre-T1 translator (variant letter x, no F)')
    ap.add_argument('--no-final', action='store_true', help='only the verification passes')
    ap.add_argument('--final-only', action='store_true', help='skip the verification passes, only write files for the cached matches')
    ap.add_argument('--float-image', type=Path,
                    help='Try read-only float literals from the matching module PE, then check compiled bytes as usual')
    a = ap.parse_args()
    image = None
    if a.float_image:
        from decomp_survey import Image
        image = Image(a.float_image)
    if a.compile_timeout < 0:
        ap.error("--compile-timeout must be nonnegative")
    spec_dir = a.spec_dir or ROOT / 'work' / 'specs' / a.family
    a.work.mkdir(parents=True, exist_ok=True)
    state_f = a.work / 'state.pkl'
    state = pickle.load(open(state_f, 'rb')) if state_f.is_file() and not a.fresh else {}
    state.setdefault('matched', {}); state.setdefault('tried', {})  # addr -> (result, flagset) / {(flagset, digest)}
    dis = source.Disasm(a.work / 'asm.pkl')
    addr2name = source.symbol_at()
    env = translate.Env(lambda s: dis.lines(s), addr2name.get)
    exclude = source.parse_exclude()
    if a.skip_addrs:
        exclude[0].update(int(x, 16) for x in Path(a.skip_addrs).read_text().split())
    cands = source.candidates(a.max_size, exclude=exclude)
    if a.limit: cands = cands[:a.limit]
    only = {int(x, 16) for x in Path(a.only_addrs).read_text().split()} if a.only_addrs else None
    print(f'{len(cands)} candidates, {sum(c[2] for c in cands):#x} bytes', flush=True)
    matched = state['matched']
    lastfail = {}
    for fs in ([] if a.final_only else a.flagsets.split(',')):
        flags = FLAGSETS[fs]
        for v in a.variants.split(','):
            todo = [c for c in cands if c[1] not in matched and (only is None or c[1] in only)]
            res, fails = translate_all(todo, dis, env, v)
            if a.changed_only and 'F' not in v:
                # only texts the pre-T1 translator (no loop-exit join, no frame model) did not produce
                leg, _ = translate_all([c for c in todo if c[1] in res], dis, env, v.replace('F', '').replace('x', '') + 'x')
                same = {ad for ad, r in res.items() if ad in leg and digest(leg[ad]) == digest(r)}
                res = {ad: r for ad, r in res.items() if ad not in same}
            if 'F' in v:
                fst = collections.Counter()
                res = frame_select(res, dis, addr2name, a.work, f'{v}{fs}', flags, a.jobs, a.chunk, fst)
                print(f'  frame check: {dict(fst)}', flush=True)
                if a.changed_only:
                    leg, _ = translate_all([c for c in todo if c[1] in res], dis, env, v.replace('F', '').replace('x', '') + 'x')
                    res = {ad: r for ad, r in res.items() if not (ad in leg and digest(leg[ad]) == digest(r))}
            lastfail.update({ad: ('translate', r) for ad, r in fails.items() if lastfail.get(ad, ('translate',))[0] == 'translate'})
            fresh = {}
            for ad, r in res.items():
                lastfail[ad] = ('nomatch', 'generated but != original')
                if image is not None and 'body' in r:
                    r = dict(r, body=float_literals(r['body'], image))
                key = (fs, digest(r))
                if key not in state['tried'].setdefault(ad, set()):
                    state['tried'][ad].add(key); fresh[ad] = r
            near = {}
            timed_out = set()
            ok = check_chunks(fresh, sorted(fresh), a.work, f'v{v}{fs}', a.chunk, a.jobs, flags, near,
                              a.compile_timeout, timed_out)
            for ad in timed_out:
                state['tried'][ad].discard((fs, digest(fresh[ad])))
                lastfail[ad] = ('timeout', 'compiler timed out')
            nm = state.setdefault('near', {})   # addr -> (differing instructions, flag set, result)
            for ad, nd in near.items():
                if ad not in nm or nd < nm[ad][0]:
                    nm[ad] = (nd, fs, fresh[ad])
            for ad in ok: matched[ad] = (fresh[ad], fs); lastfail.pop(ad, None)
            print(f'flags {fs or "base"} variant {v}: translated {len(res)}, new texts {len(fresh)}, '
                  f'matched {len(ok)} (total {len(matched)})', flush=True)
            dis.save(); pickle.dump(state, open(state_f, 'wb'))
    if not a.no_final:
        sizes = {c[1]: c[2] for c in cands}
        # functions renamed since they were matched (by other families) cannot be looked up any more
        gone = [ad for ad in matched if ad not in sizes]
        for ad in gone: del matched[ad]
        if gone: print(f'dropped {len(gone)} matches that are no longer fn_ placeholders')
        spec_dir.mkdir(parents=True, exist_ok=True)
        tot = tbytes = 0
        for fs, cpp in sorted({(f, is_cpp(r)) for r, f in matched.values()}):
            res = {ad: r for ad, (r, f) in matched.items() if f == fs and is_cpp(r) == cpp}
            pending = split_files(sorted(res), res, addr2name, a.chunk)
            for idx, group in enumerate(pending):
                tag = ('cpp_' if cpp else '') + (fs.lower() + '_' if fs else '')
                stem = f'{a.prefix}_{tag}{idx:03d}'; ext = 'cpp' if cpp else 'c'
                path = a.out_dir / f'{stem}.{ext}'
                out, maps = emit.run_group(res, group, path, flags=FLAGSETS[fs], cpp=cpp)
                ok, bad, ren = emit.parse_check(out)
                n2a = dict(maps)
                if bad or len(maps) != len(group):
                    # keep only verified functions, rebuild and re-verify
                    keep = [n2a[n] for n in ok if n in n2a]
                    out, maps = emit.run_group(res, keep, path, flags=FLAGSETS[fs], cpp=cpp)
                    ok, bad, ren = emit.parse_check(out); n2a = dict(maps)
                if not ok:
                    path.unlink(missing_ok=True); continue
                cc, err = emit.cc_ok(path)
                if not cc: print('CC FAIL', path, err[:400])
                funcs = {n: f'0x{n2a[n]:08X}' for n in ok}
                json.dump({'source': f'src/xbox360/{stem}.{ext}', 'flags': FLAGSETS[fs], 'functions': funcs, 'renames': ren},
                          open(spec_dir / f'{stem}.json', 'w'), indent=1)
                tot += len(ok); tbytes += sum(sizes[n2a[n]] for n in ok)
                print(f'{path.name}: {len(ok)}/{len(maps)} MATCH, bad {len(bad)}, cc {"ok" if cc else "FAIL"}', flush=True)
        print(f'FINAL matched {tot} functions, {tbytes} bytes')
    labels = {'timeout': 'COMPILER-TIMEOUT', 'nomatch': 'GENERATED-NOMATCH'}
    cat = collections.Counter(categorize(r) if k == 'translate' else labels[k]
                              for k, r in lastfail.values())
    print('failure categories:')
    for k, n in cat.most_common(): print(f'  {n:6d}  {k}')


if __name__ == '__main__':
    main()
