/* Animation glue: VMX transform builders (Swing_DLL.xex, plain route). */
#include "ts4_vector.h"
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm); /* vsldoi128 */
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif

/* Row-major 4x4 matrix of four 16-byte rows. */
typedef struct Q5sAnimMat4 { __vector4 r[4]; } Q5sAnimMat4;

/* 0x8864E310: rotation matrix from a unit quaternion (x, y, z, w); the XMMatrixRotationQuaternion
 * VMX sequence, with the last row (0, 0, 0, 1). */
void ts4_anim_mat_from_quat_8864E310(Q5sAnimMat4 *m, const __vector4 *pq)
{
    __vector4 q = *pq;
    __vector4 q0, q1, v0, v1, v2, r0, r1, r2, zo, c1110;
    q0 = __vaddfp(q, q);
    q1 = __vmulfp(q, q0);
    zo = __vupkd3d(__vspltisw(0), 1);  /* (0, 0, 0, 1) */
    c1110 = __vpermwi(zo, 254);         /* (1, 1, 1, 0) */
    v0 = __vpermwi(q1, 64);
    v1 = __vpermwi(q1, 164);
    r0 = __vsubfp(c1110, v0);
    r0 = __vsubfp(r0, v1);
    v0 = __vpermwi(q, 7);
    v1 = __vpermwi(q0, 155);
    v0 = __vmulfp(v0, v1);
    v1 = __vspltw(q, 3);
    v2 = __vpermwi(q0, 99);
    v1 = __vmulfp(v1, v2);
    r1 = __vaddfp(v0, v1);
    r2 = __vsubfp(v0, v1);
    r0 = __vrlimi(r0, zo, 1, 3);
    v0 = __vpermwi(r1, 66);
    v0 = __vrlimi(v0, r2, 6, 3);
    v1 = __vsldoi(r2, r1, 8);
    v1 = __vpermwi(v1, 136);
    v1 = __vrlimi(v1, r0, 3, 0);
    v2 = __vpermwi(r0, 7);
    r0 = __vrlimi(r0, v0, 6, 3);
    m->r[1] = __vmrglw(v0, v2);
    m->r[0] = r0;
    m->r[2] = v1;
    m->r[3] = __vpermwi(zo, 171);
}
