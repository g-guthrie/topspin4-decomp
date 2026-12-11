/*
 * Top Spin 4 (Swing_DLL.xex): swing-animation span lookup (q5s round 7, subsystem swan).
 * LTCG route (fn_check_ltcg.py, /Oc, pool primer context).
 */

#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif
static const float kZero = 0.0f;           /* pooled at 0x8814B440 (g_ts4_event_value) */

/* Time span of a swing clip: [lo, hi] at +0x24 / +0x28. */
typedef struct Ts4SwanSpan {
    char pad_00[0x24];
    float lo;                                    /* +0x24 */
    float hi;                                    /* +0x28 */
} Ts4SwanSpan;

/* Pointer vector of spans. */
typedef struct Ts4SwanSpanVec {
    Ts4SwanSpan **begin;                         /* +0x00 */
    Ts4SwanSpan **end;                           /* +0x04 */
} Ts4SwanSpanVec;

typedef struct Ts4SwanSpanList {
    char pad_00[0x4];
    Ts4SwanSpanVec spans;                        /* +0x04 */
} Ts4SwanSpanList;

static __inline unsigned char ts4_swan_span_contains(const Ts4SwanSpan *s, float t)
{
    float below = t - s->lo;
    float above = s->hi - t;
    float m = __fself(below - kZero, above, below);
    return m >= kZero;
}

static __inline int ts4_swan_span_count(const Ts4SwanSpanVec *l)
{
    return l->end - l->begin;
}

static __inline Ts4SwanSpan *ts4_swan_span_at(const Ts4SwanSpanVec *l, int i)
{
    return l->begin[i];
}

/* 0x886C4970: index of the first span whose [lo, hi] contains t, else -1. */
int ts4_swan_span_find_886C4970(Ts4SwanSpanList *self, float t)
{
    int n = ts4_swan_span_count(&self->spans);
    int i;
    for (i = 0; i < n; i++) {
        if (ts4_swan_span_contains(ts4_swan_span_at(&self->spans, i), t))
            return i;
    }
    return -1;
}
