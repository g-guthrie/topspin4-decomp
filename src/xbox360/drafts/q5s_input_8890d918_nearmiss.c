/* nmo5 2026-12-02: still 2 off (plain /Oc and LTCG /Oc +/- pp1, also as C++); tried pointer local for &cur (before the first store and in the preheader), *it++ form, end loaded inside the if, early-return form, cur/prev/nxt hoisted, st3 through a block pointer, st3 with splats into locals first: all 2; reload inside the loop or prev before nxt: 25-27. */
/* nearmiss: 2 off; 0x8890D918 preheader picks r10 for the &cur temp feeding lvx128 v63 where the target uses r3 (allocator choice, R3; perm_auto targeted 138 candidates, no gain) */
#include "vx1_vector.h"
#ifdef _MSC_VER
#define ALIGN16 __declspec(align(16))
#else
#define ALIGN16 __attribute__((aligned(16)))
#endif
typedef struct F4 { float x, y, z, w; } F4;
typedef struct F3 { float x, y, z; } F3;
typedef struct Obj { char pad[8]; __vector4 *begin; __vector4 *end; } Obj;
static __inline void st4(F4 *d, __vector4 v) { __stvlx(v, d, 0); __stvrx(v, d, 16); }
static __inline void st3(F3 *d, __vector4 v) { __stvewx(__vspltw(v, 0), d, 0); __stvewx(__vspltw(v, 1), d, 4); __stvewx(__vspltw(v, 2), d, 8); }
void fn_8890D918(Obj *o)
{
    __vector4 *it = o->begin;
    __vector4 *end = o->end;
    if (it != end) {
        ALIGN16 F4 cur;
        __vector4 v;
        st4(&cur, *it);
        it++;
        if (it != end) {
            v = *(__vector4 *)&cur;
            do {
                F3 prev;
                ALIGN16 F4 nxt;
                st4(&nxt, *it);
                st3(&prev, v);
                v = *(__vector4 *)&nxt;
                st3((F3 *)&cur, v);
                it++;
            } while (it != end);
        }
    }
}
