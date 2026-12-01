/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - Q5S shot r7: mirror a 4x4 matrix (four Vx1Vec rows) through the
 * y axis by negating x and z of every row. Each lane is replaced with lvlx128 + vrlimi128 from a stack float
 * (vx1_vec_set_z / vx1_vec_set_x), the loop is fully unrolled. The row pointer comes back in r3: the caller
 * ts4_negate_xz_88670868 (w6a_e.c) uses the return value. LTCG route. */
#include "vx1_vector.h"

/* Swing_DLL.xex 0x88661078 */
Vx1Vec *ts4_matrix_negate_xz_88661078(Vx1Vec *m)
{
    int i;
    for (i = 0; i < 4; i++) {
        vx1_vec_set_z(&m[i], -vx1_vec_z(&m[i]));
        vx1_vec_set_x(&m[i], -vx1_vec_x(&m[i]));
    }
    return m;
}
