/* Swing_DLL.xex 0x881B4190 (size 0x150): out = a * (k0 - t) + b * t for Float3
 * values, where k0 = g_ts4_script_constants[0] (the script constant table's
 * first float). Written as copy / scale-in-place / sum-in-place on Float3
 * temporaries with XMLoadFloat3-style unaligned loads (lvlx/lvrx/vsldoi/vor)
 * and three stvewx stores.
 * Matching notes: the copy of the scaled `a` into *out is member-wise (lfs/stfs);
 * a struct assignment gives lwz/stw and also reorders the copy of *b.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_vec3_lerp.c
 *        ts4_vec3_lerp_881B4190=0x881B4190 --flags /Oc
 */
#include "vx1_vector.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif
typedef struct Q5sNmo19F3 { float x, y, z; } Q5sNmo19F3;
extern const float g_ts4_script_constants[];

static __forceinline __vector4 q5s_nmo19_ld3(const void *p)
{
    __vector4 lo = __lvlx(p, 0);
    __vector4 hi = __lvrx(p, 12);
    hi = __vsldoi(hi, hi, 4);
    return __vor(lo, hi);
}
static __forceinline void q5s_nmo19_st3(Q5sNmo19F3 *d, __vector4 v)
{
    __stvewx(__vspltw(v, 0), d, 0);
    __stvewx(__vspltw(v, 1), d, 4);
    __stvewx(__vspltw(v, 2), d, 8);
}
static __forceinline void q5s_nmo19_scale(Q5sNmo19F3 *v, const float *s)
{
    __vector4 k = __vspltw(__lvlx(s, 0), 0);
    q5s_nmo19_st3(v, __vmulfp(q5s_nmo19_ld3(v), k));
}

void ts4_vec3_lerp_881B4190(Q5sNmo19F3 *out, const Q5sNmo19F3 *a, const Q5sNmo19F3 *b, float t)
{
    Q5sNmo19F3 A = *a;
    float w = g_ts4_script_constants[0] - t;
    Q5sNmo19F3 B;
    q5s_nmo19_scale(&A, &w);
    B = *b;
    q5s_nmo19_scale(&B, &t);
    out->x = A.x; out->y = A.y; out->z = A.z;
    q5s_nmo19_st3(out, __vaddfp(q5s_nmo19_ld3(out), q5s_nmo19_ld3(&B)));
}
