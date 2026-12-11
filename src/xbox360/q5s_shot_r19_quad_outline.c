/* 0x88670530: outline of a court quad (shot debug draw, compiled out).
 * The line helper stores both endpoints to discarded float3 temporaries; only the stores
 * survive. Corners are walked 1-0, 3-1, 2-3, 0-2 (grid order, c[0..3] = two rows of two). */
#include "vx1_vector.h"

typedef struct Q5sQuadOutline_F3 { float x, y, z; } Q5sQuadOutline_F3;

static __inline void q5s_quad_outline_store3(Q5sQuadOutline_F3 *dst, __vector4 v)
{
    __stvewx(__vspltw(v, 0), dst, 0);
    __stvewx(__vspltw(v, 1), dst, 4);
    __stvewx(__vspltw(v, 2), dst, 8);
}

/* Endpoints passed by pointer: each corner is loaded once per edge. */
static __inline void q5s_quad_outline_line(const __vector4 *a, const __vector4 *b)
{
    Q5sQuadOutline_F3 pa, pb;
    q5s_quad_outline_store3(&pa, *a);
    q5s_quad_outline_store3(&pb, *b);
}

void ts4_quad_outline_88670530(const __vector4 *c)
{
    q5s_quad_outline_line(&c[1], &c[0]);
    q5s_quad_outline_line(&c[3], &c[1]);
    q5s_quad_outline_line(&c[2], &c[3]);
    q5s_quad_outline_line(&c[0], &c[2]);
}
