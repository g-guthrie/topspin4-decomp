/* nearmiss: 13 off (LTCG /Oc, --context src/xbox360/q5_line_init.c --context src/xbox360/pp1_pool_primer.c); blocker: VMX32
 * register numbering of the two inlined rsqrt+Newton bodies (target gives the normalize v13/v5/v3 and the length v12/v4,
 * ours the reverse). Every statement order, helper nesting and caller order tried is inert; the vmaddfp128 accumulate
 * (rule B3 on line.dir through a Vx1Vec pointer) and the table-select clamps already match. Open class: AF1 "VMX32
 * register numbering"; odds improve once a rule for VMX32 numbering across two inlines exists. */
/*
 * Q5S math r7: distance from a point to a segment (LTCG route, /Oc, pool primer last).
 */
#include "vx1_vector.h"

#ifdef _MSC_VER
float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float a, float b) { return c >= 0.0f ? a : b; }
#endif

static const float kZero = 0.0f;

static __inline float q5s_max(float a, float b) { return __fself(a - b, a, b); }
static __inline float q5s_min(float a, float b) { return __fself(a - b, b, a); }

/* XMVector3Normalize: estimate plus one Newton step; a zero vector gives its zero squared length. */
static __inline __vector4 q5s_normalize3(__vector4 v)
{
    __vector4 d, rsq, rcp, rt, res, zero, sel, h;
    d = __vmsum3fp(v, v);
    h = __vspltisw(1);
    zero = __vspltisw(0);
    h = __vcfsx(h, 1);
    rcp = __vrsqrtefp(d);
    rt = __vmulfp(d, h);
    rsq = __vmulfp(rcp, rcp);
    h = __vnmsubfp(rt, rsq, h);
    rcp = __vmaddfp(rcp, h, rcp);
    sel = __vcmpeqfp(d, zero);
    res = __vmulfp(v, rcp);
    return __vsel(res, d, sel);
}

/* XMVectorSqrt: estimate plus one Newton step; zero stays zero. */
static __inline __vector4 q5s_sqrt(__vector4 d)
{
    __vector4 rsq, rcp, rt, res, zero, sel, h;
    h = __vspltisw(1);
    zero = __vspltisw(0);
    h = __vcfsx(h, 1);
    rcp = __vrsqrtefp(d);
    rt = __vmulfp(d, h);
    rsq = __vmulfp(rcp, rcp);
    h = __vnmsubfp(rt, rsq, h);
    rcp = __vmaddfp(rcp, h, rcp);
    sel = __vcmpeqfp(d, zero);
    res = __vmulfp(d, rcp);
    return __vsel(res, d, sel);
}

/* XMVector3Length: |v| in every lane (0 for a zero vector). */
static __inline __vector4 q5s_length3(__vector4 v)
{
    return q5s_sqrt(__vmsum3fp(v, v));
}

typedef struct Q5sLine { __vector4 point; __vector4 dir; } Q5sLine;

void ts4_line_init_two_points_88189888(Q5sLine *out, const __vector4 *from, const __vector4 *to);

static __inline void q5s_line_init(Q5sLine *out, const __vector4 *from, const __vector4 *to)
{
    out->point = *from;
    out->dir = __vsubfp(*to, *from);
    {
        __vector4 *d = &out->dir;
        *d = q5s_normalize3(*d);
    }
}

static __inline void q5s_line_at(__vector4 *o, const Q5sLine *line, float t)
{
    __vector4 l = __vmulfp(line->dir, vx1_replicate(t));
    *o = line->point;
    *o = __vaddfp(*o, l);
}

/* Swing_DLL.xex 0x882708A8: squared distance from *p to the closest point of the segment seg[0]..seg[1]. */
float ts4_point_segment_dist_sq_882708A8(const __vector4 *p, const __vector4 *seg)
{
    Q5sLine line;
    __vector4 len;
    __vector4 proj;
    __vector4 r;
    __vector4 l;
    float t;
    ts4_line_init_two_points_88189888(&line, &seg[0], &seg[1]);
    proj = __vmsum3fp(__vsubfp(*p, line.point), line.dir);
    len = q5s_length3(__vsubfp(seg[0], seg[1]));
    t = q5s_min(q5s_max(proj.v[0], kZero), len.v[0]);
    {
        Vx1Vec *o = (Vx1Vec *)&line.dir;
        l = __vmulfp(o->v, vx1_replicate(t));
        o->v = line.point;
        o->v = __vaddfp(o->v, l);
        o->v = __vsubfp(o->v, *p);
        r = __vmsum3fp(o->v, o->v);
    }
    return r.v[0];
}
