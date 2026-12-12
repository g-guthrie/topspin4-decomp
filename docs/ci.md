# CI speed log

The CI test job is `.github/workflows/guard.yml`, job `test`. This page logs
an "autoresearch" loop (one metric, one change per iteration, keep a change
only if it is faster and still catches the same failures).

**Metric.** The wall time of the `test` job on GitHub (`started_at` to
`completed_at` from `gh api repos/g-guthrie/topspin4-decomp/actions/runs/<id>/jobs`).
A second number is the runner time spent per push, which is the job time
multiplied by the number of workflow runs one push starts.

Local timings come from running the same steps in a clean `git worktree` of
the commit. They are noisy: the development machine is shared with other
agents and had a load average of 11 to 18 on 4 cores during these runs.
The GitHub numbers decide.

**Rule.** Never skip, disable or weaken a test to gain speed. Every test that
ran before an iteration must still run after it (819 tests, 3 skipped on CI).

## Baseline

The baseline is commit `0b2a4b1`, the first green commit, with the workflow
unchanged. Each push started two identical runs (`push` and `pull_request`).

| Run | Event | Job wall time | `unittest` step |
|---|---|---|---|
| 48934326851 | push | 114 s | 98 s |
| 48934332903 | pull_request | 112 s | 97 s |

That is about 113 s of wall time and 226 s of runner time per push. The other
steps take: checkout 7 s, the three validators 1 s, `pip install unicorn` 3 s.

These are the slowest tests, measured locally in a clean worktree at `0b2a4b1`
(819 tests, 154.9 s in total under load):

| Time | Test |
|---|---|
| 69.4 s | `test_symbol_map.test_reconstructed_source_has_valid_c_syntax` (4,620 serial `cc -fsyntax-only` runs) |
| 21.8 s | `test_fn_equiv_q5f.StrideTests.test_loop_is_covered_and_requested_trials_recorded` (300 emulated trials) |
| 21.1 s | `test_loader_target.test_every_unit_has_a_source_split_and_seed_names` (one regex search of the whole seed file per symbol) |
| 6.7 s | `test_fn_equiv.EquivTests.test_begin_end_loop_reaches_its_exit` |
| 3.9 s | `test_fn_equiv_q5f.VecClobberTests.test_kept_across_a_callee_that_writes_no_vector_register` |

## Iterations

### 1. Parallel C syntax check (kept)

- **Hypothesis.** `test_reconstructed_source_has_valid_c_syntax` is the
  slowest test and runs one `cc` at a time on a 4-core runner. Running the
  compiles on all cores should cut most of its time.
- **Change.** `tests/test_symbol_map.py` compiles every source in a
  `ThreadPoolExecutor(os.cpu_count())` with the same flags. It collects all
  failures and reports each failing file with its diagnostics, instead of
  stopping at the first one.
- **Still catches failures.** With two broken sources added to a clean
  worktree (an unused parameter and an undeclared identifier), the test failed
  and listed both files.
- **Result** (commit `ab50f16`, runs 48935629395 and 48935634628). Job time
  went from 113 s to 85 s (88 s and 81 s). The `unittest` step went from
  97 s to 71 s.

### 2. Index the Loader seed file once (kept)

- **Hypothesis.** `test_loader_target.test_every_unit_has_a_source_split_and_seed_names`
  runs one multiline regex over the whole `symbols.seed.txt` for each of
  9,704 symbols, and copies `splits.txt` for each of 573 units. Building the
  set of seed names and split headers once should make it take well under a
  second.
- **Change.** The test builds both sets first and then checks every unit and
  every name against them (the per-unit `subTest` is kept).
- **Still catches failures.** Removing one seed line or one split header
  makes the old and the new checks fail alike. Locally the test went from
  21.1 s to 0.07 s.
- **Result** (commit `7d77d29`, runs 48935810600 and 48935815219). Job time
  went from 85 s to 62.5 s (66 s and 59 s). The `unittest` step went from
  71 s to 50 s.

### 3. One run per push (kept)

- **Hypothesis.** Every push to the PR branch started two identical runs
  (`push` and `pull_request`). Running only on `pull_request` (plus pushes to
  `main` and by hand) halves the runner time per push. A `concurrency` group
  with `cancel-in-progress` stops runs that a newer push has superseded.
- **Still catches failures.** The same job runs the same steps on every PR
  push and on `main`. Only pushes to branches without a PR no longer run it.
- **Result** (commit `ea9806a`, run 48936570408). There is one run per push
  now. Job time was 43 s, and runner time per push went from 125 s to 43 s.
  The `unittest` step took 32 s here against 50 s before. The test code did
  not change between the two runs, so that drop is runner-to-runner variance.
  Later iterations are compared against a range of about 43 to 62 s.
