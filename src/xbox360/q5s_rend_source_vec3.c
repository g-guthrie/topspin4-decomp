/* Renderer: read the {x, y, z} float children of an object's data handle (handle source at +0xF0) into a
 * Float3; a source without a usable handle leaves {0, 0, 0}. LTCG route, /Oc (plain route gives the same). */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

typedef struct Ts4RendVec3 { float x, y, z; } Ts4RendVec3;

/* Handle source: vtable slot 7 (+0x1C) returns its 12-byte handle through a caller buffer. */
typedef struct Ts4RendHandleSourceC Ts4RendHandleSourceC;
typedef struct Ts4RendHandleSourceCVtbl {
    void *slots_00[7];
    Ts4RendHandle *(*get_handle)(Ts4RendHandle *out, Ts4RendHandleSourceC *self);  /* +0x1C V 886FB518 */
} Ts4RendHandleSourceCVtbl;
struct Ts4RendHandleSourceC {
    Ts4RendHandleSourceCVtbl *vt;   /* +0x00 V 886FB518 */
};
typedef struct Ts4RendSourceOwner {
    char pad_0000[0xF0];
    Ts4RendHandleSourceC *source;   /* +0xF0 V 886FB518 */
} Ts4RendSourceOwner;

extern void ts4_rend_xdata_vec3_886F8AA0(Ts4RendVec3 *out, Ts4RendHandle handle);

TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}
/* Written as two returns: this keeps the target's cntlzw/extrwi of the invalid flag before the branch. */
TS4_REND_FI u8 ts4_rend_handle_valid(Ts4RendHandle *r)
{
    if (ts4_rend_handle_invalid(r)) return 0;
    return 1;
}

/* 0x886FB518 */
Ts4RendVec3 *ts4_rend_source_vec3_886FB518(Ts4RendVec3 *out, Ts4RendSourceOwner *owner)
{
    Ts4RendHandle tmp;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (ts4_rend_handle_valid(owner->source->vt->get_handle(&tmp, owner->source))) {
        ts4_rend_xdata_vec3_886F8AA0(out, *owner->source->vt->get_handle(&tmp, owner->source));
    }
    return out;
}
