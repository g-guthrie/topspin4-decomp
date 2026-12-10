#!/usr/bin/env python3
"""Coordinator cycle for long-running solver waves (one command per stage).

Usage:
  python3 tools/q5_cycle.py prep  [--specs-dir work/specs/Q5K]   # gate, integrate, start build
  python3 tools/q5_cycle.py status                                # running build / last rc
  python3 tools/q5_cycle.py finish                                # verify, commit, push, rotate

prep:   collects specs in --specs-dir not yet listed in work/q5_cycle_done.txt, rejects any
        whose own check fails (moved to <specs-dir>/rejected/ with the log), runs
        dupcheck, fix_refs, integrate_match and prebuild_gate, then starts
        tools/matching.py --fresh-analysis into work/matching-bNNN in the background.
finish: needs rc=0; runs sync_progress, validate_decomp_dev_report, byte_exact_backlog,
        checks every function of the batch is at 100% in the objdiff report, runs
        check_no_game_data, commits and pushes the branch, points work/matching-latest at the
        new build and removes the previous build dir.
State lives in work/q5_cycle.json. Nothing here reads or writes game data.
"""
import argparse, glob, json, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
W = os.path.join(ROOT, "work")
STATE = os.path.join(W, "q5_cycle.json")
DONE = os.path.join(W, "q5_cycle_done.txt")
BRANCH = "claude/eloquent-planck-ydqo96"
TRAILER = ("Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n"
           "Claude-Session: https://claude.ai/code/session_01ErNYkMR5H4azsUPgF6WGhr")


def sh(cmd, check=True, env=None, capture=False):
    print("+", cmd, flush=True)
    r = subprocess.run(cmd, shell=True, cwd=ROOT, env=env, text=True,
                       stdout=subprocess.PIPE if capture else None,
                       stderr=subprocess.STDOUT if capture else None)
    if check and r.returncode:
        sys.exit(f"FAILED ({r.returncode}): {cmd}\n{r.stdout or ''}")
    return r


def load_state():
    return json.load(open(STATE)) if os.path.exists(STATE) else {}


def save_state(s):
    json.dump(s, open(STATE, "w"), indent=1)


def latest_build():
    """Real dir behind work/matching-latest."""
    return os.path.basename(os.path.realpath(os.path.join(W, "matching-latest")))


def next_build_no():
    nums = [int(m.group(1)) for f in os.listdir(W)
            if (m := re.fullmatch(r"b(\d+)\.(log|rc|specs)", f))]
    return max(nums) + 1


def prep(a):
    st = load_state()
    if st.get("build") and not st.get("finished"):
        sys.exit(f"build {st['build']} not finished; run finish (or status)")
    done = set(open(DONE).read().split()) if os.path.exists(DONE) else set()
    specs = sorted(p for p in glob.glob(os.path.join(a.specs_dir, "*.json"))
                   if os.path.relpath(p, ROOT) not in done and not p.endswith(".equiv.json"))
    if not specs:
        sys.exit("no new specs")
    env = dict(os.environ, TS4_MATCHING_DIR=os.path.join(W, "matching-latest"))
    rej = os.path.join(a.specs_dir, "rejected")
    good = []
    for p in specs:
        r = sh(f"python3 tools/rename_gate.py {p}", check=False, env=env, capture=True)
        d = sh(f"python3 work/dupcheck.py {p}", check=False, capture=True)
        if r.returncode or d.stdout.strip():
            os.makedirs(rej, exist_ok=True)
            shutil.move(p, rej)
            open(os.path.join(rej, os.path.basename(p) + ".log"), "w").write(r.stdout + d.stdout)
            print("REJECTED", p)
        else:
            good.append(os.path.relpath(p, ROOT))
    if not good:
        sys.exit("all specs rejected")
    n = next_build_no()
    lst = os.path.join(W, f"b{n}.specs")
    open(lst, "w").write("\n".join(good) + "\n")
    sp = " ".join(good)
    sh(f"python3 tools/fix_refs.py {sp}", env=env)
    sh(f"python3 tools/integrate_match.py {sp}", env=env)
    base = latest_build()
    sh(f"python3 tools/prebuild_gate.py -j 2 --split-dir work/{base}/split --specs {lst}", env=env)
    T = os.path.join(W, "matching-tools")
    cmd = (f"python3 tools/matching.py --fresh-analysis --jeff work/jeff/target/release/jeff "
           f"--compiler-dir {T}/compilers/X360/16.00.10224.00 --wrapper {T}/work_wibo "
           f"--objdiff {T}/objdiff-cli --work-dir work/matching-b{n} > work/b{n}.log 2>&1; "
           f"echo rc=$? > work/b{n}.rc")
    subprocess.Popen(["nohup", "sh", "-c", cmd], cwd=ROOT, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    save_state({"build": n, "base": base, "specs": good, "finished": False})
    print(f"started build b{n} with {len(good)} specs (log work/b{n}.log)")


def status(a):
    st = load_state()
    n = st.get("build")
    if not n:
        return print("no build")
    rc = os.path.join(W, f"b{n}.rc")
    log = os.path.join(W, f"b{n}.log")
    tail = open(log).read().strip().splitlines()[-1:] if os.path.exists(log) else []
    print(f"b{n}", open(rc).read().strip() if os.path.exists(rc) else "running",
          "finished" if st.get("finished") else "", tail)


def finish(a):
    st = load_state()
    n = st["build"]
    rcf = os.path.join(W, f"b{n}.rc")
    if not os.path.exists(rcf):
        sys.exit("still running")
    if open(rcf).read().strip() != "rc=0":
        sys.exit(f"build b{n} failed: see work/b{n}.log (fix, then rerun the build by hand "
                 f"or reset with: git checkout -- config/ && rm {STATE})")
    wd = f"work/matching-b{n}"
    sh(f"python3 tools/sync_progress.py --work-dir {wd}")
    sh("python3 tools/validate_decomp_dev_report.py")
    sh("python3 tools/byte_exact_backlog.py")
    rep = json.load(open(os.path.join(ROOT, wd, "objdiff-project", "report.json")))
    fm = {f["name"]: f.get("fuzzy_match_percent")
          for u in rep.get("units", []) for f in u.get("functions", [])}
    bad, srcs, nf = [], set(), 0
    for p in st["specs"]:
        d = json.load(open(os.path.join(ROOT, p)))
        srcs.add(d["source"])
        for k in d["functions"]:
            nf += 1
            if fm.get(k) != 100.0:
                bad.append((k, fm.get(k)))
    if bad:
        sys.exit(f"functions not at 100%: {bad}")
    sh("python3 tools/check_no_game_data.py")
    line = open(os.path.join(W, f"b{n}.log")).read().strip().splitlines()[-1]
    m = re.search(r"Matched (\d+) functions: (\d+)/(\d+) code bytes \(([\d.]+)%\)", line)
    sh("git add -A config/ README.md reports/ docs/ tools/ tests/ && git add -u src/ "
       "&& git add -f reports/byte_exact_backlog.md")
    sh("git add " + " ".join(sorted(srcs)))
    extra = [os.path.relpath(p, ROOT) for pat in ("src/xbox360/q5[kf]*_*.c", "src/xbox360/q5[kf]*_*.cpp",
             "src/xbox360/drafts/q5[kf]*") for p in glob.glob(os.path.join(ROOT, pat))]
    extra.append("src/xbox360/include/ts4/")
    sh("git add -f " + " ".join(extra))
    msg = (f"b{n}: +{nf} byte-exact (Haiku solver wave)\n\n"
           f"Build b{n}: {int(m.group(1)):,} functions, {int(m.group(2)):,}/{int(m.group(3)):,} "
           f"code bytes ({float(m.group(4)):.2f}%).\n\n{TRAILER}\n")
    open(os.path.join(W, "q5_cycle_msg.txt"), "w").write(msg)
    sh("git commit -q -F work/q5_cycle_msg.txt")
    for i in range(1, 5):
        r = sh(f"git fetch -q origin {BRANCH} && git rebase -q --autostash origin/{BRANCH} "
               f"&& git push -q origin HEAD:{BRANCH}", check=False)
        if r.returncode == 0:
            break
        subprocess.run(["sleep", str(i * 5)])
    else:
        sys.exit("push failed")
    old = st["base"]
    tmp = os.path.join(W, "matching-latest.tmp")
    if os.path.lexists(tmp):
        os.remove(tmp)
    os.symlink(f"matching-b{n}", tmp)
    os.replace(tmp, os.path.join(W, "matching-latest"))
    for link in ("matching-b215",):
        lp = os.path.join(W, link)
        if os.path.islink(lp):
            os.remove(lp)
            os.symlink(f"matching-b{n}", lp)
    if re.fullmatch(r"matching-b\d+", old) and old != f"matching-b{n}":
        shutil.rmtree(os.path.join(W, old), ignore_errors=True)
    with open(DONE, "a") as f:
        f.write("\n".join(st["specs"]) + "\n")
    st["finished"] = True
    save_state(st)
    print(f"b{n} committed and pushed: {line}")


ap = argparse.ArgumentParser()
ap.add_argument("stage", choices=["prep", "status", "finish"])
ap.add_argument("--specs-dir", default=os.path.join(W, "specs", "Q5K"))
a = ap.parse_args()
{"prep": prep, "status": status, "finish": finish}[a.stage](a)
