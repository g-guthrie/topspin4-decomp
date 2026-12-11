/* nearmiss: 73 off (plain /Oc, size 0x18c vs 0x190); concrete blocker: fp operand classes and schedule of the scalar tail.
 * Matched: the vector part (normalize x2, cross, q = e - s spill) and the split store (x lane stored, then y/z; needs
 * y computed after the first store). Open: the target keeps e.y in f31 and subtracts it late (a local copy gets CSEd early,
 * a direct read is reloaded after the store), fmadds n.x*s.x vs our s.x*n.x (rules A-D), and a vor copy of w before the
 * cross. NOTE: cross(normalize(..), normalize(..)) nested in one expression segfaults cl.exe 16.00.10224 under wibo;
 * use locals. perm_auto 258 candidates: 81 -> 73. */
/*
 * Q5S math r7: segment against the plane of a triangle.
 */
#include "include/ts4/ts4.h"

/* XMVector3Normalize (q5_line_init.c form). */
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

/* XMVector3Cross. */
static __inline __vector4 q5s_cross3(__vector4 a, __vector4 b)
{
    __vector4 r;
    r = __vmulfp(__vpermwi(a, 0x63), __vpermwi(b, 0x87));
    r = __vnmsubfp(__vpermwi(a, 0x87), __vpermwi(b, 0x63), r);
    return r;
}

/* Swing_DLL.xex 0x88263100: the point where the line through *e and *s meets the plane of the triangle tri[0..2];
 * only x, y and z of *out are written. */
void ts4_segment_plane_hit_88263100(__vector4 *out, const Ts4Vec4 *tri, const Ts4Vec4 *e, const Ts4Vec4 *s)
{ __vector4* out_28 = out; 
    Ts4Vec4 q, n;
    __vector4 u, w;
    double d;
    float t, x, y, z;
    float ey;
    q.v = __vsubfp(e->v, s->v);
    u = q5s_normalize3(__vsubfp(tri[1].v, tri[0].v));
    w = q5s_normalize3(__vsubfp(tri[2].v, tri[0].v));
    n.v = q5s_cross3(u, w);
    ey = e->f[1];
    d = tri[0].f[1] * n.f[1] + tri[0].f[2] * n.f[2] + tri[0].f[0] * n.f[0];
    t = (float)((d - q.f[1] * n.f[1] - q.f[0] * n.f[0] - q.f[2] * n.f[2]) /
                (s->f[1] * n.f[1] + s->f[2] * n.f[2] + s->f[0] * n.f[0]));
    z = (e->f[2] - q.f[2]) * t + q.f[2];
    x = (e->f[0] + -q.f[0]) * t + q.f[0];
    *out_28 = __vrlimi(*out_28, __lvlx(&x, 0), 8, 0);
    y = (ey - q.f[1]) * t + q.f[1];
    *out_28 = __vrlimi(*out_28, __lvlx(&y, 0), 4, 3);
    *out_28 = __vrlimi(*out_28, __lvlx(&z, 0), 2, 2);
}
