# Q5 approach review (2026-12-01, after build B250)

Scope: the byte-exact decompilation of the gameplay and renderer call graph of `Swing_DLL.xex`
(Xbox 360, MSVC 16.00.10224). Numbers come from `python3 tools/q5_status.py`, `git log`,
`work/q5/nearmiss_inventory.tsv` and the build logs `work/b*.log` / `work/b*.rc` (git-ignored).

## 1. Where we are

| Measure | Value |
|---|---|
| Whole module, matched functions | 34,545 (36.01% of code bytes) |
| Q5 scope (call-graph worklist) | 7,949 functions |
| Q5 matched | 5,816 |
| Q5 equivalent tier (byte-exact still owed) | 73 |
| Q5 left | 2,133 functions, 1,286,420 bytes |
| Ready pool (all in-scope callees matched) | 915 |
| Open near-miss drafts in the inventory | 565 at the start of this session (81 at 1-3 off, 66 at 4-10, 63 at 11-30, 71 at 31+, 284 never measured) |

## 2. Yield per round

Batches committed on 2026-12-01 between 14:25 and 18:44 (4.3 hours of wall clock, several solvers in
parallel; the number of solvers per round is not recorded in git, so a per-solver-hour figure cannot be
derived from the history):

| Batch | Functions | Kind of work |
|---|---|---|
| b232, b233 | 20, 21 | ready pool, round 3 |
| b234 | 24 | renderer ready pool |
| b235 to b238 | 31, 14, 13, 6 | ready pool by subsystem |
| b239 | 49 | renderer and engine core |
| b240 to b243 | 8, 5, 14, 22 | camera, glue, containers |
| b244 to b246 | 43, 20, 32 | renderer, engine core, shot, rules |
| B250 (this batch) | 81 | renderer batch and salvaged solver work 73, near-miss 8 |

That is 322 functions in 15 batches: 21 per batch on average, about 75 per wall-clock hour for the whole
fleet. Earlier rounds for comparison: b226 "near-miss round" +102 (2026-11-24, the first pass over the
drafts, when most of them had never been retried with the parameter-order rule), b230 +66, b231 +53.

Near-miss work since then:

- Last parallel near-miss round (six solvers, slices of 40, 41, 66, 63, 142 and 142 drafts): 74 functions
  were claimed before the stop and 8 matched (11%). All 8 were at 1 to 4 off. The 11-30 slice gave
  0 matches in 5 serious attempts.
- This consolidation session, one solver, at most 25 minutes per function: 7 attempted, 1 matched
  (0x887C7BD0, 1 off), 1 improved (0x886F8F18, 18 to 14 off), 5 unchanged
  (0x8876DCB8, 0x88703D18, 0x88701E80, 0x887011A8, 0x886F1A70). About 0.5 matches per hour.

The fleet figure cannot be divided per solver, but with any plausible solver count the ready pool pays several times better per solver-hour than the near-miss residue. The residue
is hard for a reason: every draft at 1-3 off has already had 2 or 3 solver passes and a permuter run.

## 3. Where the time went

- **Build failures.** One batch (b247, committed as b250) needed six builds before one passed: two failed on `include/ts4/render.h` edits
  made by solvers (a struct enlarged under an offset assert; a new typedef that collided with a private
  struct in another source), one was killed by the stop, and two failed in the LTCG phase because a matched unit
  needed the rename `fn_8856AAF8 -> _blkmov` that its spec did not carry (`fn_check_ltcg` printed
  `MATCH` plus a `RENAME` line; nobody acted on the second line), and then because the rename was in
  `symbols.txt` but not in `symbols.seed.txt`, which is what a fresh analysis starts from. A build is 14
  to 25 minutes; the LTCG units are verified last, so each of those failures cost a full build.
- **`ltcg_precheck.py` does not cover new work.** It selects units with `git diff --name-only HEAD`, which
  omits untracked files, and it stops with "missing split object" on any unit added since the split it
  is given. New units are exactly what a batch adds, so the pre-check passes over the risky part.
- **Near-miss rounds with no new lever.** Re-running the same levers (statement order, locals, C++ member
  form, pads, permuter) on the same drafts gives almost nothing. Matches came when a new rule was found
  and then applied across the inventory (parameter order in b226; "read the global chain again at the
  use" for the name-map lookups in this batch).
- **Scratch growth.** `work/` holds 27,000 `ltcgcheck-*` scratch directories and the disk was 98% full
  at the start of this session. A full disk would fail a build in a way that looks like a compiler error.

## 4. Recommendation for the next phase

**Mix.** Put about 85% of solver time on the ready pool (915 functions, smallest and lowest call
level first) and 15% on near-misses. Limit near-miss work to the 1-10 band, 25 minutes per function, and
only start a near-miss pass when there is a new lever to sweep with. Do not assign the 11-30 and 31+
bands as near-misses at all: treat them as fresh functions when their callees are matched. First spend
one cheap automated pass measuring the 284 unmeasured drafts (a script that runs each draft's own check
command); some of them are probably matches or 1-3 off already.

**Solvers.** The machine has 4 cores and a build takes all of them for about 15 minutes. Three parallel
solvers plus one integrator is the most that does not slow the builds and the LTCG checks. Use the
strongest model for LTCG-route functions and near-misses, where the work is forming and testing a
hypothesis about the compiler; use a small model only for sister clones from `templates.json`. One
consolidator owns every shared-header edit and every integration; solvers hand in specs and never edit
`include/ts4/*.h` in place (they propose additive hunks in their hand-in).

**Tooling, in order of expected value.**

1. *Integration gate* (an hour of work, removes the failures above): before `integrate_match.py` accepts
   a spec, run the spec's own check and reject it when the output has a `RENAME` line that the spec's
   `renames` does not carry; write every rename to `symbols.seed.txt` as well as `symbols.txt` (it does
   for function renames; callee renames found by the check are the gap).
2. *Header guard*: when a file under `include/ts4/` differs from HEAD, host-compile every includer
   (30 files, a few seconds), and grep `src/xbox360` for each newly introduced type name before the
   build starts. Make this a step of the build wrapper, not a habit.
3. *Pre-check that covers new units*: select units from `git status` (including untracked sources) and
   run it against the split of the new build's analysis phase, or teach it to skip the split object for
   brand-new units and compare against the target image instead. Report all failing units, not the first.
4. *Scratch hygiene*: `fn_check_ltcg.py` should delete its scratch directory unless `--keep` is given;
   remove the existing 27,000 directories once (owner action: it needs a wildcard delete).
5. *Lever sweeps*: when a solver finds a new rule, record it as a one-line pattern over the blocker text
   in `nearmiss_inventory.tsv` and re-queue only the drafts whose blocker matches. Two sweeps to run now:
   drafts that look a key up in a `lbl_88D45AD4` table and then index a second table (re-read the chain
   at the use), and drafts whose blocker is "the key or constant is loaded before the test" (pass the
   key by value and take its address in the inner find helper; this moved 0x886F8F18's loads into place).
6. *Permuter*: it scores by differing-instruction count, which punishes any candidate that inserts or
   removes one instruction even when that is the fix. Score with an alignment (edit distance over
   instructions) so insert/delete candidates are comparable. Lower priority: of the 147 drafts at 1-10
   off, most are register-numbering or scheduling ties where the permuter has already found nothing.
7. *Auto-context ranking*: record, per matched LTCG unit, which contexts were needed and with which flags,
   and try the most frequent (callee source, flags) pairs first; today a miss falls back through a fixed
   list.

**Build guardrails.** One build at a time; never integrate during a build; run the three gates above
before each build; keep `work/matching-b215` pointing at the last passing build only; check free disk
space (at least 2 GB) before starting a build.

## 5. Known debt found during this consolidation

- At least ten tracked sources that this batch touched fail the host syntax check with `-Werror` on this host's compiler (for example
  `cl2_d.c`, `cl2_e.c`, three `me_ts4_*` files that declare `strlen`/`memset`, `q5s_sweep_8877C3E8.c`
  with an unguarded `__forceinline`). They predate this batch and still match; the host test needs
  either the guards or an agreed warning set.
- The six functions left open in section 2 are recorded with their exact state in the draft headers under
  `src/xbox360/drafts/`.
