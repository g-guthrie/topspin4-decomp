/* nearmiss: 17 off (plain /Oc; LTCG 24); 0x8871C598 ctor: two empty vectors + Float3 from
 * lbl_880FC650 + w=0.
 * Blocker: target emits each vspltw/stvewx one slot ahead of the zero stores and puts the lis
 * for 0.0 in r10; same instruction multiset, different interleave. perm_auto 68 candidates no gain. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "vx1_vector.h"
typedef unsigned int u32;
extern const __vector4 lbl_880FC650;
extern void ts4_object_finalize(void *p);
typedef struct V { void *begin, *end, *cap; } V;
typedef struct F3 { float x, y, z; } F3;
typedef struct O { float x, y, z, w; V a; V b; } O;
static __forceinline void v_init(V *v) { v->begin = 0; v->end = 0; v->cap = 0; }
static __forceinline void store3(F3 *d, __vector4 v)
{
    __stvewx(__vspltw(v, 0), d, 0);
    __stvewx(__vspltw(v, 1), d, 4);
    __stvewx(__vspltw(v, 2), d, 8);
}
O *f(O *o)
{
    F3 t;
    store3(&t, lbl_880FC650);
    v_init(&o->a);
    v_init(&o->b);
    o->x = t.x;
    o->w = 0.0f;
    o->y = t.y;
    o->z = t.z;
    ts4_object_finalize(&o->a);
    ts4_object_finalize(&o->b);
    return o;
}
