/* nearmiss: 56 off (plain /Oc and LTCG /Oc + pool primer); concrete blocker: stack-slot assignment of the four vmsum3fp
 * temporaries (target: three share -0x20, one -0x10; sign-bit float temp at -0x30; ours: three at -0x10, float temp at -0x20)
 * and the VMX128 scheduling/numbering that follows from it. Semantics, operation set, load order (v[3],v[2],v[1]) and
 * the or/nor/extrwi tail match; statement-order and or-operand permutations (48 tried) and helper forms are inert. */
/*
 * Q5S math r7: point inside a tetrahedron (sign tests against the four faces).
 */
#include "vx1_vector.h"

/* XMVector3Cross. */
static __inline __vector4 q5s_cross3(__vector4 a, __vector4 b)
{
    __vector4 r;
    r = __vmulfp(__vpermwi(a, 0x63), __vpermwi(b, 0x87));
    r = __vnmsubfp(__vpermwi(a, 0x87), __vpermwi(b, 0x63), r);
    return r;
}

/* High half of a float's bits (the sign is bit 15). */
static __inline unsigned short q5s_hi16(float f)
{
    return *(unsigned short *)&f;
}

/* dot(p - o, (u - o) x (w - o)) */
static __inline float q5s_side(__vector4 p, __vector4 o, __vector4 u, __vector4 w)
{
    __vector4 r = __vmsum3fp(__vsubfp(p, o), q5s_cross3(__vsubfp(u, o), __vsubfp(w, o)));
    return r.v[0];
}

/* Swing_DLL.xex 0x88265EA8: 1 when *p is on the inner side of all four faces of the tetrahedron v[0..3]
 * (no face test negative). */
int ts4_point_in_tetrahedron_88265EA8(const __vector4 *p, const __vector4 *v)
{
    float t4 = q5s_side(*p, v[0], v[1], v[2]);
    float t1 = q5s_side(*p, v[0], v[3], v[1]);
    float t2 = q5s_side(*p, v[1], v[3], v[2]);
    float t3 = q5s_side(*p, v[2], v[3], v[0]);
    return (~(unsigned int)(q5s_hi16(t1) | q5s_hi16(t2) | q5s_hi16(t3) | q5s_hi16(t4)) >> 15) & 1;
}
