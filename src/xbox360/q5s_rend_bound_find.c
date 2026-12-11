/* Renderer: find a bound item by the data its handle resolves to. LTCG route, /Oc. */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
/* Node object behind Ts4RendHandle.node: vtable slot 10 (+0x28) returns the bytes of an entry. */
typedef struct Ts4RendWriteNode Ts4RendWriteNode;
typedef struct Ts4RendWriteNodeVtbl {
    void *slots_00[0x28 / 4];
    void *(*write_ptr)(Ts4RendWriteNode *self, Ts4RendHandle *ref, u32 offset, int size);  /* +0x28 */
} Ts4RendWriteNodeVtbl;
struct Ts4RendWriteNode { Ts4RendWriteNodeVtbl *vt; };
/* 0x2C-byte list item starting with its xdata handle; list at owner+0x1C/+0x20. */
typedef struct Ts4RendBoundItem { Ts4RendHandle handle; char pad_000C[0x20]; } Ts4RendBoundItem;
typedef struct Ts4RendBoundList { char pad_0000[0x1C]; Ts4RendBoundItem *begin; Ts4RendBoundItem *end; } Ts4RendBoundList;
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return r->node == 0 || r->offset == 0xfffff;
}
TS4_REND_FI void *ts4_rend_handle_data(Ts4RendHandle *r)
{
    Ts4RendWriteNode *node = (Ts4RendWriteNode *)(unsigned long)(unsigned int)r->node;
    return node->vt->write_ptr(node, r, r->offset, 1);
}
/* 0x88779A98: first item whose valid handle resolves (slot +0x28, size 1) to the same data pointer as
 * `handle`; null when none does. */
Ts4RendBoundItem *ts4_rend_bound_list_find_same_data_88779A98(Ts4RendBoundList *self, Ts4RendHandle handle)
{
    Ts4RendBoundItem *end = self->end;
    Ts4RendBoundItem *it;
    Ts4RendBoundItem *res = 0;
    for (it = self->begin; end != it; it++) {
        if (!ts4_rend_handle_invalid(&it->handle)) {
            void *want = ts4_rend_handle_data(&handle);
            Ts4RendHandle copy = it->handle;
            if (want == ts4_rend_handle_data(&copy)) { res = it; break; }
        }
    }
    return res;
}
