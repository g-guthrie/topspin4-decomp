# Commutative float-op operand order (fadds / fmuls / fmadds)

Compiler: cl 16.00.10224 (PPC), flags `/Oc`, on both the plain route (`tools/fn_check.py`) and the LTCG route
(`tools/fn_check_ltcg.py --context src/xbox360/pp1_pool_primer.c`). Probe disassembly comes from
`python3 work/regalloc/ra_dis.py probe.c /Oc`.
This doc extends rule C1 in docs/agents/regalloc.md, which says commutative operands are canonicalised as
computed, then load, then variable. The symbol-numbering pads (OP1) had no effect on any float-order case below.

## Rule (short)

The operand whose value is *defined later* in the optimiser's IR goes **first**. The "variable" class from C1 goes
second. Each lever below moves an operand between these classes.

- **A. Address-taken local or by-value struct = "variable", so it goes second.**
  - What counts: a local whose address is taken in the body (`float d; float *pd = &d; *pd = X;`), or a
    one-field struct returned by value from a static helper (`helper(...).v`).
  - Why: the value is promoted to a register only late, so it ranks as a variable.
  - Side effect: it also blocks fma fusion, so you get `fmuls` + `fadds` instead of `fmadds`, even without
    `#pragma fp_contract(off)`.
  - What does NOT work: passing `&d` to an inlined helper and then reading `d` directly. That is folded early.
- **B. A single-use local defined early can rank second.** Move its assignment textually after the other
  operand's computation and it flips to first.
- **C. Store order in source fixes load order.**
  - Compute into temporaries and write the stores in the order you want.
  - The scheduler then loads the inputs feeding the *last* store first.
  - That changes which register holds which value, and with it the commutative order downstream.
- **D. Blocks and phis.**
  - A phi (an `if`/`else` value) is defined at the start of its join block. Against a load in the same block,
    the load ranks later, so it goes first.
  - A select result in the **entry** block ranks first. The same code after any branch (in a non-entry block)
    ranks after the load.
  - A load removed late through an inline accessor, such as `me(self)->cur += s`, counts as defined at the add
    and leaves a dead `fmr`.

## Probe evidence

### Rule A

Source: scratch `ffff/p3.c`, plain `/Oc`.

```c
extern float K[];
struct F { float v; };
static void step(float *o, float g, float b) { *o = (g - b) * K[1]; }
static float *stepp(float *o, float g, float b) { *o = (g - b) * K[1]; return o; }
static struct F stepf(float g, float b) { struct F r; r.v = (g - b) * K[1]; return r; }
void g1(float *b, float g) { float d; float *pd = &d; *pd = (g - *b) * K[1]; *b = *b + d; }
void g2(float *b, float g) { float d; float *pd; d = (g - *b) * K[1]; pd = &d; *b = *b + *pd; }
void g3(float *b, float g) { float d; step(&d, g, *b); *b = *b + *&d; }
void g5(float *b, float g) { float d; *b = *b + *stepp(&d, g, *b); }
void g6(float *b, float g) { float d; step(&d, g, *b); *b += (&d)[0]; }
void g7(float *b, float g) { *b = *b + stepf(g, *b).v; }
void g8(float *b, float g) { float d[1]; float *pd = d; *pd = (g - *b) * K[1]; *b = *b + *pd; }
void g9(float *b, float g) { float d; float *pd = &d; *pd = (g - *b) * K[1]; *b = *b + *pd; }
```

Results (`lfs f13,0(r3)` is `*b`):

| probe | result |
|---|---|
| g1, g2, g7, g8, g9 | `fmuls f11,f12,f0` then `fadds f10,f13,f11` (the load `*b` comes first) |
| g3, g5, g6 (address passed to an inlined helper) | `fmadds f11,f12,f0,f13` (folded early) |
| plain `*b = *b + (g - *b) * K[1]` | `fmadds f11,f12,f0,f13` |
| the same, under `#pragma fp_contract(off)` | `fadds f10,f11,f13`: reversed, this was the 8865FFF8 near-miss |

Applied in `src/xbox360/q5s_fp_ease_blend.c` (0x8865FFF8, LTCG MATCH, size 0x58).

### Rules B and C

Applied to 0x886C5770 (`src/xbox360/q5s_fp_range_remap.c`, LTCG MATCH, size 0xAC):

- Moving `xl = x->lo - lo` after `k = inv * (to->hi - tl)` turns the final `fmadds` into (xl, k).
- Computing `nh`/`nl` into temporaries and writing `to->lo = nl; to->hi = nh;` makes the scheduler load `x->hi`
  first and store `hi` first, which is the game's order.
- The earlier draft, which was 6 off, had both of these the other way round.

### Rule D

Source: scratch `bee8/p10.c`. LTCG route, with `ts4_angle_wrap_pi_8817B608` from `q5s_math_angle_wrap.c` as
context. All variants use the same tail
`d = delta - self->cur; s = min(max(d,-0.05f),0.05f); me(self)->cur += s;`. They differ only in where an
unrelated `if (x > 0) self->target = 0;` sits:

| variant | where the tail runs | result |
|---|---|---|
| z0 | entry block, no `if` | `fadds f1,f2,f11` (select first) |
| z2 | entry block, `if` placed after the tail | `fadds f1,f2,f11` (select first) |
| z1 | after an `if` at the top | `fadds f1,f11,f2` (load first) |
| z4 | after an `if` in the middle | `fadds f1,f11,f2` (load first) |
| z5 | inside the `if` | `fadds f1,f11,f2` (load first) |

Phi against load (0x8867A970, `k` = phi of two constants, `in->rad` loaded in the join block):

- With the load in the join block, the order is always load first.
- The phi comes first only when the load is hoisted above the branch, and that moves the `lfs`.

## Negative results (no effect on order)

None of these changed the operand order in any target:

- `a+b` vs `b+a`; `+=` vs the explicit form; `(a)+(b)` through inline helpers.
- Extra temporaries; the declaration order of locals.
- `-= -s`.
- OP1 pads 0-9 at the function top or in the block.
- The C++ member-function form; the helper in a separate LTCG module.
- `/fp:precise` vs the default (it changes other code but not the order).

## Still open with this rule

- **0x886CBEE8** (`me(self)->cur += s` after a branch). By rule D it needs the select first in a non-entry block.
  An address-taken copy of `cur` gets the order right but loses the dead `fmr` and changes the frame (0x108, 32 off).
- **0x8867A970**. Needs phi before load in the join block, which no source form tried has given.
- **0x884C19A0** (`/Oc /fp:precise`). Target `fmuls f11,f1,f0` (param, then load), ours `f0,f1`. Address-taken
  or struct-return copies of either operand do not change it.

## Integer add: the levers do not carry over

Target 0x887FF268 (`src/xbox360/drafts/q5s_anlz_887ff268_nearmiss.c`), LTCG `/Oc` with pp1_pool_primer.c. The
target is `add r8,r7,r10` (hoisted `&b->b5c` first, loaded rel second); ours is `add r8,r10,r7`.

| variant | result |
|---|---|
| rel value through a struct returned by value (rule A) | still 1 off, same add |
| rel through a named local inside the helper (rule B) | still 1 off, same add |
| address-taken copy of rel | 23 off: it breaks the hoisting of the address temps |

So for integer adds the order is not decided by rules A and B. regalloc.md's symbol-numbering explanation (OP1)
remains the working hypothesis there.
