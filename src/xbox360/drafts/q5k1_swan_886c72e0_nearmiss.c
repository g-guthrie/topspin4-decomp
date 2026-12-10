/* nearmiss: 39 off (size 0x110 vs 0xd4; LTCG /Oc, --include both callees, context span/gp7_anim_busy/pool primer). Blocker: the bool guard (v in [n18, q40]) is materialised as li 0/1 + clrlwi + beq, and the target keeps 6 saved regs (r26-r31) with self/out/P/Q/base in a different order; perm_auto LTCG baseline 44, no gain in 123 candidates. Target 0x886C72E0, size 0xd4. */
/* Swing_DLL.xex 0x886C72E0: scales *out by the swing span fraction of the current anim state.
 * Callees: ts4_swan_span_find_886C4970 (span index containing t, or -1) and
 * ts4_anim_stack_top_active_layer_886C4638 (topmost active layer, or -1). Both matched (LTCG).
 * Offsets from machine code; field names are provisional. */

struct Q5kSwanSpanList;
struct Q5kAnimStack;

int ts4_swan_span_find_886C4970(struct Q5kSwanSpanList *self, float t);
int ts4_anim_stack_top_active_layer_886C4638(struct Q5kAnimStack *stack, float unused);

typedef struct Q5kX {
    char pad_00[0x3fc];
    unsigned int x3fc;           /* +0x3FC */
} Q5kX;

typedef struct Q5kQ {
    char pad_00[0x40];
    unsigned int q40;            /* +0x40 */
    float q44;                   /* +0x44 */
} Q5kQ;

typedef struct Q5kOwner {
    char pad_00[0x14];
    Q5kX *x;                     /* +0x14 */
    char pad_18[0x30 - 0x18];
    char stack[0x18];            /* +0x30: anim stack, passed as &owner->stack */
    float t;                     /* +0x48 */
    char pad_4c[0x88 - 0x4c];
    char spans[0x5f8 - 0x88];    /* +0x88: span list, passed as &owner->spans */
    int *lim;                    /* +0x5F8 */
} Q5kOwner;

typedef struct Q5kSelf {
    char pad_00[4];
    Q5kOwner *p;                 /* +0x04 */
    Q5kQ *q;                     /* +0x08 */
    char pad_0c[0x18 - 0x0c];
    unsigned int n18;            /* +0x18 */
    float f1c;                   /* +0x1C */
} Q5kSelf;

void ts4_swan_layer_scale_886C72E0(Q5kSelf *self, float *out)
{
    Q5kOwner *p = self->p;
    Q5kSelf *s = self;
    float *o = out;
    Q5kQ *q = self->q;
    unsigned int v = p->x->x3fc;
    unsigned char ok;
    char *base;
    float t;
    int i;
    int j;

    ok = (v >= s->n18) && (v <= q->q40);
    if (!ok)
        return;
    t = p->t;
    base = p->stack;
    i = ts4_swan_span_find_886C4970((struct Q5kSwanSpanList *)(base + 0x58), t);
    j = ts4_anim_stack_top_active_layer_886C4638((struct Q5kAnimStack *)base, t);
    if (i == j) {
        int d = *p->lim;
        if ((int)v > d)
            return;
        *o = (q->q44 - t) / (float)(d - (int)v + 1);
    } else {
        *o = *o * s->f1c;
    }
}
