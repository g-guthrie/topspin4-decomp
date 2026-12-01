/* nearmiss: 22 off by count, really one extra instruction (size 0xf8 vs 0xf4), LTCG and plain /Oc, no primer;
 * 0x886EEAA0 look-at matrix from three by-value vectors (xyz kept, w = 0), returns 1.
 * Blocker: target loads the rebuilt eye straight into v1 (`lvx v1; vsubfp v2,v63,v1`); cl puts it in v63
 * and copies (`lvx v63; vor v1,v63,v63; vsubfp v2,v62,v63`). Tried: eye local / parameter reuse, forceinline
 * look_at wrapper, separate dir local, nested xyz0(eye), perm_auto 155 candidates (no gain). The matched
 * sister 0x8863AA58 (q5s_math_view_look.c) has the subtraction the other way round (eye - from). */
#include "af1_vector.h"
Af1Mat ts4_mat_look_to_8825CF28(__vector4 eye, __vector4 dir, __vector4 up);
typedef union V4 { __vector4 v; float f[4]; } V4;
AF1_FORCEINLINE __vector4 xyz0(__vector4 p)
{
    V4 u;
    u.f[0] = p.v[0];
    u.f[1] = p.v[1];
    u.f[2] = p.v[2];
    u.f[3] = 0.0f;
    return u.v;
}
AF1_FORCEINLINE Af1Mat look_at(__vector4 eye, __vector4 at, __vector4 up)
{
    return ts4_mat_look_to_8825CF28(eye, __vsubfp(at, eye), up);
}
int f(Af1Mat *out, __vector4 eye, __vector4 target, __vector4 up)
{
    __vector4 t = xyz0(target);
    __vector4 u = xyz0(up);
    __vector4 e = xyz0(eye);
    Af1Mat m;
    m = look_at(e, t, u);
    out->r[0] = m.r[0];
    out->r[1] = m.r[1];
    out->r[2] = m.r[2];
    out->r[3] = m.r[3];
    return 1;
}
