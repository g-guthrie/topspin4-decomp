/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_curve_delta.json.
 *
 * 0x882628A0: evaluate curve `self` at max(x, self->lo) and curve `other` at other->lo + other->hi (or take
 * other->def when it has no segments); return the wrapped difference y - z (1 - (z - y) when y <= z).
 * Returns 1.0f when `self` has no segment list.
 * Codegen: the fsel max is `__fself(c - kZero, ...)` with a named file-static zero (as in q5s_math_segment.c);
 * the 1.0f is a literal (same pool base as the fsel table); `!(y > z)` gives the bgt to the y - z block.
 */
#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif

typedef struct Seg { float in0, in1, out0, out1; } Seg;
typedef struct SegList { int off; int count; } SegList;
/* Curve reference: self-relative link (+0x0, -1 = none) to a segment list; +0x10/+0x14 input range; +0x18 value
 * used when the link is empty. */
typedef struct CurveRef { int rel; char pad_04[0xC]; float lo; float hi; float def; } CurveRef;

static const float k_zero = 0.0f;

static __inline float sel(float c, float x, float y) { return __fself(c - k_zero, x, y); }

/* 0x88265890 (q5s_math_segment.c). Its float argument comes first: x is in f1 and the two pointers take the r4/r5
 * slots, so r3 is never set (q5s_math_segment.c declares an unused leading pointer; same registers). */
float ts4_segment_lookup_88265890(float x, const Seg *begin, const Seg *end);

static __inline SegList *list_of(CurveRef *r) { return (SegList *)((char *)r + r->rel); }
static __inline Seg *seg_begin(SegList *l) { Seg *b = 0; if (l->off != -1) b = (Seg *)((char *)l + l->off); return b; }
static __inline Seg *seg_end(SegList *l) { Seg *e = 0; if (l->off != -1) e = (Seg *)((char *)l + l->off) + l->count; return e; }

float ts4_curve_wrap_delta_882628A0(CurveRef *self, float x, CurveRef *other)
{
    float sum = other->hi + other->lo;
    float y, z;
    x = sel(x - self->lo, x, self->lo);
    if (self->rel != -1) {
        y = ts4_segment_lookup_88265890(x, seg_begin(list_of(self)), seg_end(list_of(self)));
        z = other->def;
        if (other->rel != -1)
            z = ts4_segment_lookup_88265890(sum, seg_begin(list_of(other)), seg_end(list_of(other)));
        if (!(y > z))
            return 1.0f - (z - y);
        return y - z;
    }
    return 1.0f;
}
