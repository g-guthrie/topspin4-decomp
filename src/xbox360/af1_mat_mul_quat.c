/* AF1: matrix * matrix-from-quaternion, in place (by-value multiply, rule A1/B1 in docs/agents/near-misses/AF1.md). */
#include "af1_vector.h"

void ts4_anim_mat_from_quat_8864E310(__vector4 *out, const __vector4 *q);

/* Swing_DLL.xex 0x8864E4B0 */
void ts4_matrix_mul_quat_in_place_8864E4B0(Af1Mat *m, const __vector4 *q)
{
    Af1Mat t, r;
    ts4_anim_mat_from_quat_8864E310(t.r, q);
    r = af1_mat_mul(*m, &t);
    af1_mat_set(m, &r);
}
