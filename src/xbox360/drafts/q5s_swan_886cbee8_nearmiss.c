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
