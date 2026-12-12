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

### 4. Test modules in parallel processes (kept)

- **Hypothesis.** After iterations 1 and 2, the `unittest` step is mostly
  emulator tests (`test_fn_equiv_q5f`, `test_fn_equiv`) and the syntax check,
  all run one after another. Running the 52 modules as separate processes
  on all cores should overlap them.
- **Change.** `tools/run_tests.py` runs each `tests/test*.py` as
  `python3 -m unittest discover -s tests -p <file> -v` in a pool of
  `os.cpu_count()` processes, with the slowest modules first. It prints each
  module's output whole and fails if any module fails. It also fails if the
  modules together ran a different number of tests than one discovery of
  `tests/` finds (819 on CI). `guard.yml` calls it instead of
  `python3 -m unittest discover -s tests -v`.
- **Found on the way.** Run alone, `test_canonical_build` failed to import:
  `tools/matching.py` imports `ltcg_route` by bare name. That had only
  worked because an earlier module had put `tools/` on `sys.path`. The test
  now adds `tools/` to `sys.path` itself.
- **Still catches failures.** With a failing test module and a module that
  cannot be imported added to a clean worktree, both were reported and the
  runner exited 1.
- **Result** (commit `7250eba`, run 48936699286 with 3 attempts, compared with
  3 attempts of run 48936570408 from iteration 3, which runs sequentially):

  | | Sequential (iteration 3) | Parallel modules |
  |---|---|---|
  | Job wall time | 43, 64, 59 s (median 59 s) | 55, 37, 51 s (median 51 s) |
  | Test step | 32, 51, 47 s | 42, 26, 41 s |

  The runner's log shows that one process, `test_fn_equiv_q5f` (40.8 s), is
  the critical path. The syntax check takes 24.8 s and `test_fn_equiv`
  takes 19.4 s.

### 5. Split the emulator modules (kept)

- **Hypothesis.** With modules in parallel, one process (all of
  `test_fn_equiv_q5f`, 40.8 s) is the critical path. If the two slowest
  single tests get processes of their own and start first, and the rest of
  `test_fn_equiv_q5f` and `test_fn_equiv` is cut into 4 and 3 slices of test
  ids, the critical path should drop to the slowest single test.
- **Change.** `SLOW_TESTS` and `SPLIT` in `tools/run_tests.py` set this up.
  The total test count is still checked against discovery (819).
- **Result** (commit `b11825c`, run 48937557660 with 3 attempts):

  | | Iteration 4 | Split |
  |---|---|---|
  | Job wall time | 55, 37, 51 s (median 51 s) | 42, 48, 39 s (median 42 s) |
  | Test step | 42, 26, 41 s | 27, 39, 20 s |

  The critical path is now one test,
  `StrideTests.test_loop_is_covered_and_requested_trials_recorded`, at
  25.6 s. Under cProfile it makes 559 emulator runs and 3.5 million
  Python-hooked basic blocks, and almost all of its time is in the unicorn
  memory and code hooks of `tools/fn_equiv.py`. Making it faster means
  changing the checker under test, not the test, so that was left alone.
  The syntax check is next at 20.1 s.

### 6. Cache pip downloads (reverted)

- **Hypothesis.** `pip install unicorn==2.1.4` downloads the wheel on every
  run (1 to 5 s). The setup-python pip cache should cut that.
- **Change.** `cache: pip` with `cache-dependency-path: .github/workflows/guard.yml`.
- **Result** (commit `6ba60f7`, run 48937902877 with 3 attempts; the
  first attempt filled the cache):

  | Step | Without cache (`b11825c`) | With cache |
  |---|---|---|
  | setup-python | 0, 0, 0 s | 1, 2, 2 s |
  | pip install | 5, 1, 4 s | 1, 1, 2 s |
  | Sum | 5, 1, 4 s (mean 3.3 s) | 2, 3, 4 s (mean 3.0 s) |

  The cache restore costs about as much as the download it saves. The
  whole-job times (31, 53, 51 s) were set by test-step variance (19 to 40 s).
  There was no measurable gain, so the change was reverted.
