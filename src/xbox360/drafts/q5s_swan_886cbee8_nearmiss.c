/* F1 2026-12-10: still 1 off (fadds f1,f2,f11 in target = (select, cur); ours (cur, select)). ~90 forms. Findings (regalloc.md C1 kinds): the dead `fmr f10,f11` only appears when the add re-loads cur through a compound assign (`me(self)->cur += s`, or `*p = s + *p` in an inline pointer helper); that re-load counts as LOAD and sorts before the select (VARIABLE). A named multi-use `c = self->cur` used for both the fsubs and the add gives the target order (s, c) but loses the fmr (size 0x108, e.g. `c = self->cur; d = delta - c; s = clamp(d); self->cur = s + c;`). No form gave both. No effect: pads 0-16 (top, block, float), C++ (ref helpers give branches), operator+= struct, storing the clamp back into delta, min helper as if/return, xchg/add helpers. Fast check: fn_check_ltcg --flags /Oc --include ts4_angle_wrap_pi_8817B608 --context "flags(/Ob1):src/xbox360/q5s_math_angle_wrap.c" --context src/xbox360/pp1_pool_primer.c */
/* nmo2 2026-12-02: re-checked: LTCG /Oc + pp1_pool_primer.c gives 9 off (rec[1]/target load order and fsubs f12 operands, then register shifts, plus the final fadds); plain uses literal pool constants. Tried: rec[1] into a local first (no change); cur through a by-value one-field struct helper (rule A, 35 off, frame changes); *curp(me(self)) += s (9 off); cached cur local (35 off). */
/* nearmiss: 1 off; blocker: fadds operand order of me(self)->cur += s (target fadds cur,s reversed); operand swaps and temporaries tried. */
#include "include/ts4/ts4.h"

typedef struct W5aDesc { unsigned char pad00[0x7c]; int rel; } W5aDesc;
typedef struct W5aRef { unsigned char pad00[8]; W5aDesc *desc; } W5aRef;
typedef struct W5aFlags { unsigned char pad00[0x555]; unsigned char frozen; } W5aFlags;
typedef struct W5aSelf {
    unsigned char pad00[4];
    W5aRef *ref;                /* +0x04 */
    unsigned char pad08[0x30 - 0x08];
    W5aFlags *flags;            /* +0x30 */
    unsigned char pad34[0x48 - 0x34];
    float cur;                  /* +0x48 */
    float target;               /* +0x4c */
} W5aSelf;

static const float w5a_zero = 0.0f;
extern void ts4_angle_wrap_pi_8817B608(float *angle);

static __inline float w5a_max(float a, float b) { return (a - b >= w5a_zero) ? a : b; }
static __inline float w5a_min(float a, float b) { return (a - b >= w5a_zero) ? b : a; }

static __inline int w5a_neg(float a, float b) { float d = a - b; return (*(unsigned short *)&d & 0x8000) != 0; }

static __inline W5aSelf *me(W5aSelf *s) { return s; }
static __inline float *curp(W5aSelf *s) { return &s->cur; }
void fn_886CBEE8(W5aSelf *self, float x)
{
    int *h = &self->ref->desc->rel;
    float *rec = (float *)((char *)h + *h);
    unsigned char past = self->flags->frozen == 0 && w5a_neg(rec[0], x);
    if (past) {
        float delta = self->target - rec[1];
        ts4_angle_wrap_pi_8817B608(&delta);
        { float d; float s; d = delta - self->cur; s = w5a_min(w5a_max(d, -0.05f), 0.05f); me(self)->cur += s; }
    }
}
