/* nearmiss: 12 off aligned (87 positional); blocker: the target reloads e->ref after the if/else and
 * loads e->prev only after the span store, so it needs no saved r30; this source keeps e->ref live (extra
 * std/ld r30). Store-through-helper, sub-expression helpers, C++ compile and perm_auto (420 s, best 68) did
 * not change it. Check: fn_check_ltcg.py <this> ts4_timeline_layout_886D6820=0x886D6820 --flags /Oc
 * --context src/xbox360/pp1_pool_primer.c */
/* Swing animation engine: clip timeline layout. */
static const float q5s_r8_zero = 0.0f;
static __inline float q5s_r8_max(float a, float b) { return (a - b >= q5s_r8_zero) ? a : b; }
static __inline float q5s_r8_min(float a, float b) { return (a - b >= q5s_r8_zero) ? b : a; }

typedef struct Q5sR8ClipRate { char pad_00[0x14]; float rate; /* +0x14 */ } Q5sR8ClipRate;
typedef struct Q5sR8ClipRef { char pad_00[8]; Q5sR8ClipRate *clip; /* +0x08 */ } Q5sR8ClipRef;
typedef struct Q5sR8TimelineItem {
    char pad_00[4];
    Q5sR8ClipRef *ref;                 /* +0x04 */
    char pad_08[4];
    float start;                       /* +0x0C */
    char pad_10[4];
    float t0;                          /* +0x14 */
    float t1;                          /* +0x18 */
    char pad_1c[8];
    float lo;                          /* +0x24 */
    float hi;                          /* +0x28 */
    float len;                         /* +0x2C */
    char pad_30[4];
    struct Q5sR8TimelineItem *prev;    /* +0x34 */
    float a;                           /* +0x38 */
    float b;                           /* +0x3C */
    float span;                        /* +0x40 */
} Q5sR8TimelineItem;
typedef struct Q5sR8Timeline {
    char pad_00[4];
    Q5sR8TimelineItem **begin;         /* +0x04 */
    Q5sR8TimelineItem **end;           /* +0x08 */
    char pad_0c[4];
    float last;                        /* +0x10 */
} Q5sR8Timeline;

/* 0x886D6820: lay out the items one after another: each starts inside its predecessor's [lo, hi]
 * window, the predecessor's end is pulled back to this item's start, and the timeline end is the
 * last item's end. */
void ts4_timeline_layout_886D6820(Q5sR8Timeline *self)
{
    int n = (int)(self->end - self->begin);
    int i;
    for (i = 0; i < n; i++) {
        Q5sR8TimelineItem *e = self->begin[i];
        Q5sR8TimelineItem *p;
        e->span = (e->b - e->a) * (e->ref->clip->rate - 1.0f);
        p = e->prev;
        if (p) {
            float v = (e->start - p->t0) * (p->ref->clip->rate - 1.0f) + p->lo;
            e->lo = q5s_r8_min(q5s_r8_max(v, p->lo), p->hi);
        } else {
            e->lo = q5s_r8_zero;
        }
        e->hi = (e->b - e->t0) * (e->ref->clip->rate - 1.0f) + e->lo;
        e->len = (e->t1 - e->t0) * (e->ref->clip->rate - 1.0f);
        if (p)
            p->hi = e->len + e->lo;
    }
    if (n > 0)
        self->last = self->end[-1]->hi;
}
