/* Renderer xdata: sum the Float3 children with key 0x2EB72BC8 of a self-relative child array into
 * the Float3 at out+0x24 (XMLoadFloat3 / XMVectorAdd / XMStoreFloat3 per hit). Plain route, /Oc
 * (the LTCG route gives the same bytes). */
#include "vx1_vector.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif

typedef unsigned int u32;

typedef struct Ts4RendFloat3 { float x, y, z; } Ts4RendFloat3;
/* 8-byte child entry: self-relative payload offset + hashed key. */
typedef struct Ts4RendKeyedChild {
    int offset;     /* +0x00 payload = (char *)entry + offset  V 886F9F00 */
    u32 key;        /* +0x04 V 886F9F00 */
} Ts4RendKeyedChild;
/* Self-relative array header: offset -1 = none. */
typedef struct Ts4RendKeyedChildArray {
    int offset;     /* +0x00 V 886F9F00 */
    int count;      /* +0x04 V 886F9F00 */
} Ts4RendKeyedChildArray;
typedef struct Ts4RendVec3SumTarget {
    char pad00[0x24];
    Ts4RendFloat3 sum;  /* +0x24 V 886F9F00 */
} Ts4RendVec3SumTarget;

static __forceinline Ts4RendKeyedChild *ts4_rend_keyed_end(Ts4RendKeyedChildArray *a)
{
    Ts4RendKeyedChild *p = 0;
    if (a->offset != -1) p = (Ts4RendKeyedChild *)((char *)a + a->offset + a->count * 8);
    return p;
}
static __forceinline __vector4 ts4_rend_load_float3(const void *p)
{
    __vector4 lo = __lvlx(p, 0);
    __vector4 hi = __lvrx(p, 12);
    hi = __vsldoi(hi, hi, 4);
    return __vor(lo, hi);
}
static __forceinline void ts4_rend_store_float3(Ts4RendFloat3 *d, __vector4 v)
{
    __stvewx(__vspltw(v, 0), d, 0);
    __stvewx(__vspltw(v, 1), d, 4);
    __stvewx(__vspltw(v, 2), d, 8);
}

/* 0x886F9F00: first parameter (r3) is unused. */
void ts4_rend_sum_vec3_children_886F9F00(void *self, Ts4RendVec3SumTarget *out, Ts4RendKeyedChildArray *arr)
{
    Ts4RendFloat3 *sum = &out->sum;
    Ts4RendKeyedChild *it = 0;
    Ts4RendKeyedChild *end;
    (void)self;
    sum->x = 0.0f;
    sum->y = 0.0f;
    sum->z = 0.0f;
    if (arr->offset != -1) it = (Ts4RendKeyedChild *)((char *)arr + arr->offset);
    end = ts4_rend_keyed_end(arr);
    for (; it != end; ++it) {
        if (it->key == 0x2EB72BC8) {
            ts4_rend_store_float3(sum, __vaddfp(ts4_rend_load_float3(sum),
                                                ts4_rend_load_float3((char *)it + it->offset)));
        }
    }
}
