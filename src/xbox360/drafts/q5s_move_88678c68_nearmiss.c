/* nearmiss: 101 off (fn_check_ltcg --flags /Oc --context src/xbox360/pp1_pool_primer.c); blocker: VMX register numbering of the two inlined length helpers (v-regs swapped) and the range-row pointer keeps base+0x18 and +0x24 as separate adds (target folds +0x3c); semantics complete. */
/* Swing_DLL.xex (move): per-point weights of a sampled path against a triangle-like
 * reference (a, b, c): each point gets 1 + (s - 1) * t where t is its distance to c
 * relative to |a - c| (points nearer to a than |a - c|) or |b - c| (the others). */
#include "vx1_vector.h"

typedef unsigned int u32;

typedef struct Q5sMovePw_Rel { int off; u32 count; } Q5sMovePw_Rel;

/* Index range record (0x30 bytes); lo/hi at +0x24/+0x28. */
typedef struct Q5sMovePw_Range {
    char pad00[0x24];
    int lo;                     /* +0x24 */
    int hi;                     /* +0x28 */
    char pad2c[4];
} Q5sMovePw_Range;

typedef struct Q5sMovePw_Out {
    Q5sMovePw_Rel weights;      /* +0x00 float[count] */
    char pad08[0x10];
    Q5sMovePw_Rel ranges;       /* +0x18 Q5sMovePw_Range[count] */
} Q5sMovePw_Out;

typedef struct Q5sMovePw_Src {
    char pad00[4];
    Q5sMovePw_Rel points;       /* +0x04 __vector4[count] */
} Q5sMovePw_Src;

typedef struct Q5sMovePw_Const { float f[0x200]; } Q5sMovePw_Const;
extern Q5sMovePw_Const g_ts4_script_constants;

extern void *ts4_memset(void *dst, int c, u32 n);

static __inline float Q5sMovePw_Length(__vector4 v)
{
    __vector4 d, rsq, rcp, zero, rt, res, len, h;
    Vx1Vec o;
    h = __vspltisw(1);
    d = __vmsum3fp(v, v);
    h = __vcfsx(h, 1);
    rsq = __vrsqrtefp(d);
    rt = __vmulfp(d, h);
    rcp = __vmulfp(rsq, rsq);
    zero = __vspltisw(0);
    h = __vnmsubfp(rt, rcp, h);
    rsq = __vmaddfp(rsq, h, rsq);
    res = __vcmpeqfp(d, zero);
    len = __vmulfp(d, rsq);
    res = __vsel(len, d, res);
    o.v = res;
    return o.v.v[0];
}

/* 0x88678C68 */
void ts4_move_point_weights_88678C68(Q5sMovePw_Out *self, Q5sMovePw_Src *src, __vector4 a, __vector4 b,
                                     __vector4 c, float scale_a, float scale_b)
{
    __vector4 bc = __vsubfp(b, c);
    __vector4 ac = __vsubfp(a, c);
    float len_a = Q5sMovePw_Length(ac);
    float len_b = Q5sMovePw_Length(bc);
    float eps = g_ts4_script_constants.f[0x1e0 / 4];
    int small_a = len_a < eps;
    int small_b = len_b < eps;
    float *w;
    int r;
    int nr;
    Q5sMovePw_Range *rg;
    u32 n = src->points.count;

    self->weights.count = n;
    w = 0;
    if (self->weights.off != -1)
        w = (float *)((char *)&self->weights + self->weights.off);
    ts4_memset(w, 0, n * 4);
    nr = (int)self->ranges.count;
    if (nr <= 0)
        return;
    rg = (Q5sMovePw_Range *)((char *)&self->ranges + self->ranges.off);
    for (r = nr; r != 0; r--, rg++) {
        int i;
        int hi;
        hi = rg->hi;
        for (i = rg->lo; i <= hi; i++) {
            __vector4 p = ((__vector4 *)((char *)&src->points + src->points.off))[i];
            float dc = Q5sMovePw_Length(__vsubfp(p, c));
            float da = Q5sMovePw_Length(__vsubfp(p, a));
            float t, v;
            if (da < len_a) {
                t = (unsigned char)small_a ? g_ts4_script_constants.f[0] : dc / len_a;
                v = t * scale_a + g_ts4_script_constants.f[0];
            } else {
                t = (unsigned char)small_b ? g_ts4_script_constants.f[0] : dc / len_b;
                v = t * scale_b + g_ts4_script_constants.f[0];
            }
            ((float *)((char *)&self->weights + self->weights.off))[i] = v - t;
        }
    }
}
