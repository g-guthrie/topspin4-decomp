/* nearmiss: 22 off (size equal, 0xD0), LTCG route: fn_check_ltcg.py <this> ts4_nearest_key_dist2_8866C8B8=0x8866C8B8 --flags /Oc --context src/xbox360/fp1_pool_primer.c.
 * Solved here: loop not unrolled (`0 <= i`), the mfcr/lfsx/fsel table min (named zero + helper result in a local `t`, a direct `best = min(best, d)` in a loop branches), r30/r31, pool FLT_MAX.
 * Blocker: the vector element address. Target forms (i*16 + (rec+4)) + off and loads with lvx128 v62,r0,rX; every accessor spelling (template operator[], 4 byte-offset orders, pointer local, by-ref/by-pointer/extern dist helper, float-struct element) gives off+i*16+rec with lvx128 v62,rX,r6 (li r6,4), which also rotates r7-r10. 600 targeted perm_auto candidates: no change. */
/* Swing_DLL.xex 0x8866C8B8: squared 3D distance from the player position to the nearest recorded point whose key is 0x71198650; FLT_MAX when none. */
#include "vx1_vector.h"
struct C8Y { unsigned char pad[0x8e0]; __vector4 pos; };
struct C8X { unsigned char pad[0x74]; C8Y *y; };
struct C8Self { unsigned char pad[0xc]; C8X *x; };
template <class T> struct C8Rel {
    int off; int count;
    T *data() { return (T *)((char *)this + off); }
    T &operator[](int i) { return data()[i]; }
};
struct C8Rec { int pad0; C8Rel<__vector4> vecs; unsigned char pad0c[0x24 - 0xc]; C8Rel<unsigned int> keys; };
static const float c8_zero = 0.0f;
static __inline float c8_min(float a, float b) { return (a - b >= c8_zero) ? b : a; }
static __inline float c8_dist2(__vector4 a, __vector4 b) { Vx1Vec s; __vector4 d = __vsubfp(a, b); s.v = __vmsum3fp(d, d); return vx1_vec_x(&s); }
extern "C" float ts4_nearest_key_dist2_8866C8B8(C8Self *self, C8Rec *rec)
{
    __vector4 pos = self->x->y->pos;
    float best = 3.402823466e+38f;
    int i;
    for (i = rec->keys.count - 1; 0 <= i; i--) {
        if (rec->keys[i] == 0x71198650u) {
            __vector4 *e = (__vector4 *)&rec->vecs + i; float d = c8_dist2(pos, *(__vector4 *)((char *)e + rec->vecs.off));
            float t = c8_min(best, d);
            best = t;
        }
    }
    return best;
}
