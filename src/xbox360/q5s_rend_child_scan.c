/* Renderer xdata: scan the keyed children of a resolved record (type hash 0xA8FB6F9F) for the first
 * 0xF1F8D61A child whose word at +0x6C is still 0. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

/* 8-byte child entry: self-relative payload offset (-1 = none) + hashed key (0 = none). */
typedef struct Ts4RendKeyedChild {
    int offset;     /* +0x00 V 88708C00 */
    u32 key;        /* +0x04 V 88708C00 */
} Ts4RendKeyedChild;
/* Self-relative array header: offset -1 = none. */
typedef struct Ts4RendKeyedChildArray {
    int offset;     /* +0x00 V 88708C00 */
    int count;      /* +0x04 V 88708C00 */
} Ts4RendKeyedChildArray;
/* Payload of a 0xF1F8D61A child. */
typedef struct Ts4RendChildF1F8 {
    char pad_0000[0x6C];
    u32 bound;      /* +0x6C V 88708C00: 0 = free */
} Ts4RendChildF1F8;

extern Ts4RendKeyedChildArray *ts4_glue_handle_resolve_88923530(u32 pool, Ts4RendHandle h, u32 hash);

TS4_REND_FI Ts4RendKeyedChild *ts4_rend_keyed_begin(Ts4RendKeyedChildArray *a)
{
    Ts4RendKeyedChild *p = 0;
    if (a->offset != -1) p = (Ts4RendKeyedChild *)((char *)a + a->offset);
    return p;
}
TS4_REND_FI Ts4RendKeyedChild *ts4_rend_keyed_end(Ts4RendKeyedChildArray *a)
{
    Ts4RendKeyedChild *p = 0;
    if (a->offset != -1) p = (Ts4RendKeyedChild *)((char *)a + a->offset + a->count * 8);
    return p;
}
TS4_REND_FI u8 ts4_rend_keyed_valid(Ts4RendKeyedChild *e)
{
    return e->offset != -1 && e->key != 0;
}

/* 0x88708C00: handle.extra is the pool the handle resolves in. */
Ts4RendChildF1F8 *ts4_rend_xdata_find_free_child_88708C00(Ts4RendHandle handle)
{
    Ts4RendChildF1F8 *res = 0;
    Ts4RendKeyedChildArray *a = ts4_glue_handle_resolve_88923530(handle.extra, handle, 0xA8FB6F9F);
    Ts4RendKeyedChild *end = ts4_rend_keyed_end(a);
    Ts4RendKeyedChild *it = ts4_rend_keyed_begin(a);
    for (; end != it; ++it) {
        if (ts4_rend_keyed_valid(it) && it->key == 0xF1F8D61A) {
            Ts4RendChildF1F8 *p = (Ts4RendChildF1F8 *)((char *)it + it->offset);
            if (p->bound == 0) {
                res = p;
                break;
            }
        }
    }
    return res;
}
