/* Renderer: orthographic projection matrix with a fixed near plane of 20 units (the xnamath
 * XMMatrixOrthographicLH body with NearZ = 20). LTCG route, /Oc, pool primer context. */
#include "vx1_vector.h"

typedef struct Ts4RendMat4 { __vector4 r[4]; } Ts4RendMat4;

extern const float lbl_8814B45C;    /* 2.0f, outside the module constant pool */

/* 0x886EC9B0: rows {2/w,0,0,0}, {0,2/h,0,0}, {0,0,1/(far-20),0}, {0,0,-20/(far-20),1}. */
void ts4_rend_matrix_ortho_near20_886EC9B0(Ts4RendMat4 *m, float width, float height, float far_z)
{
    __vector4 zero = __vspltisw(0);
    __vector4 t;
    t.v[0] = lbl_8814B45C / width;
    t.v[1] = lbl_8814B45C / height;
    t.v[2] = 1.0f / (far_z - 20.0f);
    t.v[3] = t.v[2] * -20.0f;
    m->r[3] = __vupkd3d(zero, 1);
    m->r[0] = __vrlimi(zero, t, 8, 0);
    m->r[1] = __vrlimi(zero, t, 4, 0);
    m->r[2] = __vrlimi(zero, t, 2, 0);
    m->r[3] = __vpermwi(m->r[3], 0xAB);
    m->r[3] = __vrlimi(m->r[3], t, 2, 1);
}
