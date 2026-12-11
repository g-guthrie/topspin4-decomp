/* nearmiss: 36 off (size 0x100 vs 0xfc); ctrl constructor 0x886A12B0, LTCG /Oc with flags(/Ob1):src/xbox360/da1_a.c.
 * Blocker: the target copies lbl_880FC650 into three distinct vregs (lvx v63; vor v62; vor v61) and keeps the
 * double +0xe8/+0xec zero stores with no dead addi 0xe8; every form tried (one/three by-value params, chained locals,
 * struct copy, per-member setters, pointer helper, plain/helper store pairs) merges at least two of the copies or adds
 * the addi. Probably a C++ class with vector-member constructors; no class type known yet. */
#include "vx1_vector.h"
typedef unsigned int u32;
extern char lbl_880D7600[];
extern const __vector4 lbl_880FC650;
extern float g_ts4_event_value;
extern unsigned char lbl_88D429E0;
typedef struct Vec { u32 *b, *e, *c; } Vec;
typedef struct Vec3 { Vec v0, v1, v2; } Vec3;
typedef struct Obj44 { void *vt; u32 w04, w08, w0c, w10; Vec3 m; Vec x; } Obj44;
typedef struct Pair { Obj44 a, b; } Pair;
void ts4_obj44_pair_ctor_88695D78(Pair *t);
static __inline void vec_init(Vec *v) { v->b = 0; v->e = 0; v->c = 0; }
static __inline void vec3_init(Vec3 *m) { vec_init(&m->v0); vec_init(&m->v1); vec_init(&m->v2); }
static __inline void obj44_init(Obj44 *s) { s->vt = lbl_880D7600; vec3_init(&s->m); vec_init(&s->x); s->w04 = 0; s->w08 = 0; s->w0c = 0; s->w10 = 0; }
typedef struct Two { u32 a, b; } Two;
static __inline void two_init(Two *t) { t->a = 0; t->b = 0; }
typedef struct V3 { __vector4 a, b, c; } V3;
static __inline void v3_set(V3 *p, __vector4 v) { p->a = v; p->b = v; p->c = v; }
static __inline void v3_set3(V3 *p, __vector4 a, __vector4 b, __vector4 c) { p->a = a; p->b = b; p->c = c; }
static __inline void v3_cp(V3 *p, const __vector4 *v) { p->a = *v; p->b = *v; p->c = *v; }
typedef struct Self {
    u32 w0, w4, w8, wc;
    u32 w10, w14, w18;
    Pair pair;          /* +0x1c */
    char pad_a4[0xb0 - 0xa4];
    V3 v;
    float fe0, fe4;
    Two t;              /* +0xe8 */
    char pad_f0[0x100 - 0xf0];
    u32 w100;
    Obj44 o;            /* +0x104 */
} Self;
void ts4_ctrl_ctor_886A12B0(Self *s)
{
    s->w10 = 0; s->w14 = 0; s->w18 = 0;
    ts4_obj44_pair_ctor_88695D78(&s->pair);
    two_init(&s->t); two_init(&s->t);
    { __vector4 a = lbl_880FC650; __vector4 b = a; __vector4 c = a; v3_set3(&s->v, a, b, c); }
    s->fe0 = g_ts4_event_value; s->fe4 = g_ts4_event_value;
    lbl_88D429E0 = 0;
    obj44_init(&s->o);
    s->w4 = 0; s->w8 = 0; s->wc = 0; s->w0 = 0;
    s->w100 = 0;
}
