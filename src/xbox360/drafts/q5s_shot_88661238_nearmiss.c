/* nearmiss: 7 off; blocker: only the vsubfp result registers differ (target d0..d3 = v7,v6,v8,v9; ours v6,v9,v8,v7). Tried all 24 d-statement orders, with/without b locals, tv first, vmaddfp operand/store orders, loop and inline-helper forms (26-28 off). Needs the original matrix helper type (likely a Ts4Mat44 inline lerp) to reproduce the VMX allocation order. */
/* 0x88661238: out = a + t * (b - a), row by row, for a 4x4 matrix. */
#include "vx1_vector.h"
void ts4_matrix_lerp_88661238(__vector4 *out, const __vector4 *a, const __vector4 *b, float t)
{
    __vector4 a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    __vector4 d0 = __vsubfp(b[0], a0);
    __vector4 d1 = __vsubfp(b[1], a1);
    __vector4 d2 = __vsubfp(b[2], a2);
    __vector4 d3 = __vsubfp(b[3], a3);
    __vector4 tv = vx1_replicate(t);
    out[0] = __vmaddfp(tv, d0, a0);
    out[1] = __vmaddfp(tv, d1, a1);
    out[2] = __vmaddfp(tv, d2, a2);
    out[3] = __vmaddfp(tv, d3, a3);
}
