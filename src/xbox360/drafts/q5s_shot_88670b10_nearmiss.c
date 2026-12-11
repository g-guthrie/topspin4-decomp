/* nearmiss: 32 off (same size 0xc8, same instruction mix); blocker: vector register numbering only - the target puts p/m in v63/v62 (reusing the dead 0.5 splat registers) and loads the first temp copy high word first; this source gets v60/v59. perm_auto --targeted (481 candidates, LTCG /Oc) found no gain, nor did C++ wrapper/array/order variants. Odds improve with a vector-register allocation rule (docs/agents/regalloc.md has none for v-regs yet). */
/* Rectangle edges around centre +- extent/2, Swing_DLL.xex 0x88670B10 (caller 0x886A0A48). check: fn_check_ltcg.py <this> ts4_build_rect_edges_88670B10=0x88670b10 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#include "w6a_types.h"
extern const float lbl_8814B910;        /* 0.5f */
typedef struct E { __vector4 a; __vector4 b; float w; float pad24[3]; } E;
static __inline Vx1Vec mk(__vector4 v) { Vx1Vec r; r.v = v; return r; }
static __inline void eset(E *e, __vector4 a, __vector4 b, float w) { e->w = w; e->a = a; e->b = b; }
void ts4_build_rect_edges_88670B10(void *u, E *out, __vector4 c, __vector4 x, float w)
{
    (void)u;
    __vector4 t = __vmulfp(x, vx1_replicate(lbl_8814B910));
    __vector4 p = __vaddfp(c, t);
    __vector4 m = __vsubfp(c, t);
    Vx1Vec pc = mk(p);
    Vx1Vec mc = mk(m);
    __vector4 p2 = vx1_set_z(p, mc.v.v[2]);
    __vector4 m2 = vx1_set_z(m, pc.v.v[2]);
    eset(&out[0], m, p2, w);
    eset(&out[1], p2, p, w);
    eset(&out[2], p, m2, w);
    eset(&out[3], m2, m, w);
}
