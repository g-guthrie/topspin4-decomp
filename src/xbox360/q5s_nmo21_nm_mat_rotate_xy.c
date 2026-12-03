/* Math: XMMatrixRotationX / XMMatrixRotationY bodies (VMX128 path of xboxmath): sincos via
 * fn_88187FA8, then rows permuted out of (0,0,0,1) and (s,-s,c,0). The constant rows are
 * written first, then the sin/cos rows (that order sets the li offset registers).
 * __vupkd3d(zero, 1) encodes immediate 0x4 (VPACK_NORMSHORT2 -> 0,0,0,1).
 * Names stay fn_: fk5_000.c calls both by these names. LTCG route, /Oc, no context. */
#include "vx1_vector.h"

typedef struct Q5sNmo21RxMat4 { __vector4 r[4]; } Q5sNmo21RxMat4;

extern void fn_88187FA8(float *s, float *c, float angle);

/* 0x881A4C18: rotation about X: {1,0,0,0} {0,c,s,0} {0,-s,c,0} {0,0,0,1}. */
Q5sNmo21RxMat4 *fn_881A4C18(Q5sNmo21RxMat4 *m, float angle)
{
    __vector4 zero, id, v;
    float s, c;
    fn_88187FA8(&s, &c, angle);
    zero = __vspltisw(0);
    id = __vupkd3d(zero, 1);
    v.v[0] = s; v.v[1] = -s; v.v[2] = c; v.v[3] = 0.0f;
    m->r[0] = __vpermwi(id, 0xEA);
    m->r[3] = __vpermwi(id, 0xAB);
    m->r[1] = __vpermwi(v, 0xE3);
    m->r[2] = __vpermwi(v, 0xDB);
    return m;
}

/* 0x881A4B80: rotation about Y: {c,0,-s,0} {0,1,0,0} {s,0,c,0} {0,0,0,1}. */
Q5sNmo21RxMat4 *fn_881A4B80(Q5sNmo21RxMat4 *m, float angle)
{
    __vector4 zero, id, v;
    float s, c;
    fn_88187FA8(&s, &c, angle);
    zero = __vspltisw(0);
    id = __vupkd3d(zero, 1);
    v.v[0] = s; v.v[1] = -s; v.v[2] = c; v.v[3] = 0.0f;
    m->r[1] = __vpermwi(id, 0xBA);
    m->r[3] = __vpermwi(id, 0xAB);
    m->r[0] = __vpermwi(v, 0xB7);
    m->r[2] = __vpermwi(v, 0x3B);
    return m;
}
