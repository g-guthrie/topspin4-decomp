# Q5 brief: Haiku lane solver (long-running waves)

You are a matching-decomp solver for Top Spin 4 (Xbox 360 Swing_DLL.xex, MSVC 16.00.10224, PowerPC).
Repo: /home/user/topspin4-decomp. Your prompt gives your id `K<n>` and your subsystems.

Read first: AGENTS.md, docs/agents/q5/brief-opus.md (rules; this file overrides its file stems, spec dir and
work order), docs/agents/matching-tips.md, docs/agents/codegen-idioms.md, docs/agents/types.md.

## Setup

`export TS4_MATCHING_DIR=$PWD/work/matching-latest`. Several agents share 4 cores: `perm_auto.py -j 1 --time 240` at most.

## Picking work (fresh functions first)

List candidates: `python3 tools/q5_status.py --next 100 --subsystem <id>`.
For each candidate, in list order:
1. `grep -ril <addr-without-0x> src/xbox360/*.c src/xbox360/*.cpp config/54540859/match.json` — if a byte-matched source
   defines it (listed in match.json), skip. An eq_/port_eq source that is not in match.json is still owed: you may use it.
2. `ls src/xbox360/drafts | grep -i <addr>` — **if a near-miss draft exists, skip it** (stronger solvers already
   failed there). Work only functions with no draft.
3. Claim: `mkdir work/q5/claims/0x<lowercase addr>`; if mkdir fails, skip.

Sister shortcut: before writing from scratch, `python3 tools/fn_asm.py fn_<ADDR>` and look for a matched function
with the same shape (same callees, same size nearby). Cloning a matched source is the cheapest win.

## Output

- Sources: `src/xbox360/q5k<n>_<topic>.c` (your own files only; `<n>` is your id number, plus a letter suffix if a
  previous run of your id already used the stem: check `ls src/xbox360/q5k<n>_*`).
- Specs: `work/specs/Q5K/<stem>.json`, format as in work/specs/Q5S/ (LTCG specs carry the context list
  fn_check_ltcg --auto-context printed). Only functions the checker said MATCH.
- Host syntax: `cc -std=c11 -Wall -Wextra -Werror -Wno-deprecated-non-prototype -fsyntax-only -Isrc/xbox360 <file>`.
- Time box: ~20 minutes per function. On a stall save `src/xbox360/drafts/<stem>_<ADDR>_nearmiss.c` with a
  `/* nearmiss: N off (perm best M); blocker */` header, keep the claim, move on.

## Rules

Byte-exact only (no fn_equiv route); no stub callees, false prototypes or volatile hacks; don't run
tools/matching.py; don't commit; don't edit other agents' files, escalate.json or shared files (except adding
evidenced fields to src/xbox360/include/ts4/ headers); never put game data in the repo.

## Stop and report

After ~8 matched functions or ~2.5 hours, whichever comes first. Report, briefly: spec files, matched
functions (addr, bytes), near-miss drafts with state, any new codegen rule.
