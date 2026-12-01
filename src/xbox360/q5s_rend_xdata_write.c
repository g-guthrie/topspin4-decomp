/* Renderer xdata writers: float children of a by-value 12-byte handle. /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;

typedef struct Ts4RendVec3 { float x, y, z; } Ts4RendVec3;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);

/* Node object behind Ts4RendHandle.node: vtable slot 10 (+0x28) returns the writable bytes of an entry. */
typedef struct Ts4RendWriteNode Ts4RendWriteNode;
typedef struct Ts4RendWriteNodeVtbl {
    void *slots_00[0x28 / 4];
    void *(*write_ptr)(Ts4RendWriteNode *self, Ts4RendHandle *ref, u32 offset, int size);  /* +0x28 V 88707ED0 */
} Ts4RendWriteNodeVtbl;
struct Ts4RendWriteNode {
    Ts4RendWriteNodeVtbl *vt;   /* +0x00 V 88707ED0 */
};

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI void ts4_rend_handle_set_float(Ts4RendHandle *r, float value)
{
    Ts4RendWriteNode *node = (Ts4RendWriteNode *)(unsigned long)(unsigned int)r->node;
    *(float *)node->vt->write_ptr(node, r, r->offset, 4) = value;
}

/* 0x88707ED0: write {x, y, z} to the handle's three float children (the r, g, b keys). */
void ts4_rend_xdata_write_vec3_88707ED0(Ts4RendVec3 *in, Ts4RendHandle handle)
{
    u32 k_x = 0xb7b2364b;
    u32 k_y = 0xc0b506dd;
    u32 k_z = 0x59bc5767;
    Ts4RendHandle tx, ty;
    ts4_rend_handle_set_float(ts4_handle_forward_88150770(&tx, &handle, &k_x), in->x);
    ts4_rend_handle_set_float(ts4_handle_forward_88150770(&ty, &handle, &k_y), in->y);
    ts4_rend_handle_set_float(ts4_handle_forward_88150770(&tx, &handle, &k_z), in->z);
}
