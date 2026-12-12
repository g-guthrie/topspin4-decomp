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

## Result

The green run on `04f3961` (run 48938193428) took **31 s** of job time, and
its test step took 22 s. The baseline was 113 s of job time per run, with two
runs per push (226 s of runner time). Because single runs vary a lot, the
3-attempt medians are a fairer comparison:

| State | Runs per push | Job wall time | Runner time per push |
|---|---|---|---|
| Baseline `0b2a4b1` | 2 | 112 to 114 s | about 226 s |
| After iteration 2 (`7d77d29`) | 2 | 59 to 66 s | about 125 s |
| After iteration 3 (`ea9806a`) | 1 | 43, 64, 59 s | 43 to 64 s |
| After iteration 5 (`b11825c`) | 1 | 42, 48, 39 s | 39 to 48 s |
| Final (`04f3961`) | 1 | 31 s | 31 s |

All 819 tests still run, with the same 3 skips as the baseline
(PyYAML, the Loader toolchain and a local Havok class file).

**Not tried or left alone.**

- Merging `progress.yml` into `guard.yml` would not help: `progress.yml` runs
  only on pushes to `main` and by hand, never on PRs.
- The remaining critical path is one emulator test (`StrideTests`, about
  20 to 25 s on CI), described in iteration 5.

## Host syntax check: per-file warning pragmas

The strict check (`cc -std=c11 -Wall -Wextra -Werror -fsyntax-only` on every
`src/xbox360/*.c`) passes now. Most fixes declare things for the host only,
inside `#ifndef _MSC_VER` or `#ifdef _MSC_VER`:

- `__forceinline`, `__int64` and `__declspec` spellings;
- `ts4_host_*` renames of CRT functions that the sources declare with 32-bit
  size types;
- guards around `#pragma intrinsic`;
- a `__debugbreak` declaration.

In 127 matched sources the remaining warnings come from the 64-bit host
(ILP32 pointer and int casts), or from statements kept verbatim because they
are part of the match. Those files turn off only the named warnings, with
`#pragma GCC diagnostic ignored` inside `#ifndef _MSC_VER`, so MSVC never sees
the pragma. For 335 of the 336 edited files, the MSVC (`cl` 16.00.10224.00)
`/EP` token stream is identical before and after the edit. `cx46_a.c` had a
prototype corrected, and its object is identical apart from the numbering of
internal `$M`/`$T` labels.

These are the files with pragmas, grouped by the warnings they turn off:

- `-Wunused-parameter` (38): `me_ts4_bitset_test_8843CA08.c`, `me_ts4_buffer_size_from_count_88480FB8.c`, `me_ts4_cached_id_lookup_8842CE08.c`, `me_ts4_cached_id_lookup_8842CE80.c`, `me_ts4_cached_id_lookup_8842CEF8.c`, `me_ts4_chunk_list_free_88593688.c`, `me_ts4_clear_u16_slot_88522300.c`, `me_ts4_copy_rows16_at_882DE5F8.c`, `me_ts4_extract_quoted_string_8834E3A8.c`, `me_ts4_find_key_select_c_88523EE8.c`, `me_ts4_first_nonnull_chain_885ED270.c`, `me_ts4_float_table_upper_index_885188F8.c`, `me_ts4_format_value_138_88344248.c`, `me_ts4_forward_u32_to_88319C40_8836B5D0.c`, `me_ts4_frames_per_block_885B42B0.c`, `me_ts4_fsel_clamp_signed_884C0EE8.c`, `me_ts4_get_list_records_882DDD58.c`, `me_ts4_loader_find_entry_88329D20.c`, `me_ts4_lower_bound_u16_885450F0.c`, `me_ts4_mb_to_wide_88582530.c`, `me_ts4_mirrored_side_factor_884C0E78.c`, `me_ts4_named_field_fill_neg1_88434530.c`, `me_ts4_open_handle_118_8836D120.c`, `me_ts4_pair_set_add_88468370.c`, `me_ts4_params_set_by_id_889A1B50.c`, `me_ts4_read_hmht_section_883EB800.c`, `me_ts4_read_hnlt_section_883EB9F8.c`, `me_ts4_register_node_item_884C51D0.c`, `me_ts4_release_three_ids_885223F0.c`, `me_ts4_resolve_request_88954A38.c`, `me_ts4_scaled_flip_or_table_884C1A80.c`, `me_ts4_set_byte_by_hash_888B1780.c`, `me_ts4_vcallC_lbl8_deref_884667D8.c`, `me_ts4_vector_realloc_insert_inline_buf_88235140.c`, `me_ts4_voice_pitch_lfo_step_8835A848.c`, `q5s_sweep_88224728.c`, `q5s_sweep_887322A8.c`, `q5s_sweep_887323F8.c`
- `-Wpointer-to-int-cast` (26): `cx50_g.c`, `fam2_hash_find_null.c`, `me_ts4_add_if_absent_88617608.c`, `me_ts4_ctor_register_current_88636DC8.c`, `me_ts4_current_owner_u64_885E9460.c`, `me_ts4_driver_start_anim_888C3BE8.c`, `me_ts4_make_checked_handle_8894EE70.c`, `me_ts4_node_last_top_ancestor_886C3B20.c`, `me_ts4_owner_teardown_887F2C48.c`, `me_ts4_plugin_desc_init_88360D38.c`, `me_ts4_plugin_desc_init_883651A0.c`, `me_ts4_plugin_desc_init_883687E8.c`, `me_ts4_plugin_desc_init_8836B2E8.c`, `me_ts4_plugin_desc_init_88373888.c`, `me_ts4_plugin_desc_init_88382FB0.c`, `me_ts4_publish_mode_888C8B30.c`, `me_ts4_reset_handle_flags_887D5788.c`, `me_ts4_set_flag_reset_v4_8847DB48.c`, `me_ts4_set_flag_reset_v4_88481F60.c`, `me_ts4_state_commit_next_888F56E0.c`, `me_ts4_stats_reset_8899E740.c`, `me_ts4_stop_current_883E2C90.c`, `me_ts4_stream_copy_element_882DDA00.c`, `me_ts4_track_list_max_end_8846C0F8.c`, `q5s_sweep_88723CF0.c`, `q5s_sweep_888AF478.c`
- `-Wint-to-pointer-cast` (21): `cx42_a.c`, `cx50_d.c`, `cx50_h.c`, `cx50_j.c`, `me_renderer_frame_tick_8876CF38.c`, `me_ts4_bind_source_883E8410.c`, `me_ts4_clear_key_slot_a8_883C6D88.c`, `me_ts4_cursor_out_of_range_886603C0.c`, `me_ts4_effective_gain_883CC968.c`, `me_ts4_elem_array_delete_8825DE40.c`, `me_ts4_game_reset_session_88728350.c`, `me_ts4_lobby_cancel_queued_leave_8899F5C8.c`, `me_ts4_lobby_mark_joined_8899F520.c`, `me_ts4_owner_release_all_88912E70.c`, `me_ts4_release_buf_and_pool_obj_8841C428.c`, `me_ts4_release_handle_and_10_buffers_88152340.c`, `me_ts4_release_handle_and_5_buffers_881522C8.c`, `me_ts4_selfrel_byte96_888AF448.c`, `me_ts4_vector_grow_append_88161E88.c`, `me_ts4_vector_grow_append_8817EB80.c`, `q5s_sweep_88719D50.c`
- `-Wunused-variable` (15): `me_anim_record_within_window_886C7B60.c`, `me_copy_vec_fill_hashes_88672878.c`, `me_play_cue_variant_886D7430.c`, `me_render_ent_register_88708CE8.c`, `me_segment_intersect_xz_88670178.c`, `me_ts4_group_items_set_state_888C9F58.c`, `me_ts4_host_reset_886A6B68.c`, `op1pad_q5f1k_cont_hash_rehash32.c`, `port_eq_scoring_game_point_flags_b_8866A930.c`, `port_eq_scoring_game_point_flags_c_8866AC38.c`, `port_eq_scoring_server_and_ends_88676AF0.c`, `port_eq_serve_placement_stats_886678A8.c`, `port_vmx_serve_hud_speed_886696F8.c`, `q5s_sweep_883EA1F8.c`, `q5s_sweep_88475BF8.c`
- `-Wint-to-pointer-cast`, `-Wunused-parameter` (7): `cx42_b.c`, `cx42_c.c`, `cx42_e.c`, `me_ts4_chain_set_882E0F78.c`, `me_ts4_chain_set_882E1048.c`, `me_ts4_chain_set_882E1118.c`, `me_ts4_chain_set_array_882E0F18.c`
- `-Wint-to-pointer-cast`, `-Wpointer-to-int-cast` (4): `cx50_m.c`, `me_ts4_aligned_alloc_hdr_8841A850.c`, `me_ts4_reset_contexts_8839CA60.c`, `w2a_a.c`
- `-Wsign-compare` (4): `me_clear_stat_values_8865BD98.c`, `me_release_all_entries_88662320.c`, `me_ts4_pending_ids_start_or_clear_88737A60.c`, `q5s_sweep_88760D00.c`
- `-Waddress` (3): `cl2_d.c`, `cw8_core_d.c`, `me_ts4_write_strings_and_kids_883DCD98.c`
- `-Wunused-but-set-variable` (2): `port_eq_scoring_serve_add_point_8865C818.c`, `port_eq_scoring_tiebreak_server_and_ends_88677D90.c`
- `-Wint-to-pointer-cast`, `-Wpointer-to-int-cast`, `-Wunused-parameter` (1): `cx42_d.c`
- `-Wcast-function-type` (1): `cl2_e.c`
- `-Wmisleading-indentation` (1): `me_append_value_pairs_886D2A08.c`
- `-Wunused-value` (1): `me_ts4_find_item_path_load_883F99F8.c`
- `-Wincompatible-pointer-types` (1): `me_ts4_match_state_teardown_886B0F18.c`
- `-Wint-conversion` (1): `me_ts4_owner_bind_source_slot_886BCDA8.c`
- `-Wparentheses` (1): `me_ts4_read_into_buffer_884DF498.c`
