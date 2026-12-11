/* Renderer: point against a six-plane frustum. LTCG route, /Oc (matches without the pool primer: the 0.0f is
 * not in the g_ts4_script_constants pool). */
#include "vx1_vector.h"
typedef unsigned char u8;

typedef struct Ts4RendFrustum {
    __vector4 plane[6];     /* +0x00 V 886F13A0: (nx, ny, nz, d) each */
} Ts4RendFrustum;

static __inline float ts4_rend_dot4_x(__vector4 a, __vector4 b)
{
    __vector4 d = __vmsum4fp(a, b);
    return d.v[0];
}

/* 0x886F13A0: 1 when (point.xyz, 1) is on the negative side of all six planes. */
u8 ts4_rend_frustum_contains_point_886F13A0(const Ts4RendFrustum *f, const __vector4 *point)
{
    __vector4 one = __vspltw(__vupkd3d(__vspltisw(0), 1), 3);
    __vector4 p = __vrlimi(one, *point, 0xE, 0);
    return ts4_rend_dot4_x(f->plane[0], p) < 0.0f && ts4_rend_dot4_x(f->plane[1], p) < 0.0f
        && ts4_rend_dot4_x(f->plane[2], p) < 0.0f && ts4_rend_dot4_x(f->plane[3], p) < 0.0f
        && ts4_rend_dot4_x(f->plane[4], p) < 0.0f && ts4_rend_dot4_x(f->plane[5], p) < 0.0f;
}
