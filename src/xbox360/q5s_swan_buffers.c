/* q5s_swan (round 2): buffer holders of the swing animation engine. LTCG route, /Oc.
 *
 * 0x886C5370: finalizes the two objects at +0x40 and +0x4C and clears the four 16-byte-element vectors at
 * +0x58/+0x64/+0x70/+0x7C (Dinkumware clear: last = copy(last, last, first), the zero-length vector copy loop
 * stays in the code). Caller: 0x886DB398 (ts4_clear_buffers_886DB398, w9a_b.c).
 */
#include "include/ts4/ts4.h"
#include "vx1_vector.h"

typedef TS4_VECTOR(__vector4) Q5sSwanVec16;

typedef struct Q5sSwanBufferSet {
    char pad_0000[0x40];
    char obj_40[0xC];            /* +0x40 finalized */
    char obj_4c[0xC];            /* +0x4C finalized */
    Q5sSwanVec16 vecs[4];        /* +0x58, +0x64, +0x70, +0x7C */
} Q5sSwanBufferSet;

extern void ts4_object_finalize(void *p);

static __inline __vector4 *q5s_swan_vcopy(__vector4 *first, __vector4 *last, __vector4 *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first)
        *dest = *first;
    return dest;
}

static __inline void q5s_swan_vclear(Q5sSwanVec16 *v)
{
    v->end = q5s_swan_vcopy(v->end, v->end, v->begin);
}

/* Swing_DLL.xex 0x886C5370 */
void ts4_swan_buffers_clear_886C5370(Q5sSwanBufferSet *o)
{
    ts4_object_finalize(o->obj_40);
    ts4_object_finalize(o->obj_4c);
    q5s_swan_vclear(&o->vecs[0]);
    q5s_swan_vclear(&o->vecs[1]);
    q5s_swan_vclear(&o->vecs[2]);
    q5s_swan_vclear(&o->vecs[3]);
}
