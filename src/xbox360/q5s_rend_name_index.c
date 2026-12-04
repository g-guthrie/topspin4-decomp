/* Renderer: resolve an xdata name child to an index through the display's name map. Plain route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *text);
extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */

/* Node object behind Ts4RendHandle.node: vtable slot 20 (+0x50) returns the string of an entry. */
typedef struct Ts4RendStringNode Ts4RendStringNode;
typedef struct Ts4RendStringNodeVtbl {
    void *slots_00[0x50 / 4];
    const char *(*string)(Ts4RendStringNode *self, Ts4RendHandle *ref, u32 offset, int flag); /* +0x50 V 886FEB18 */
} Ts4RendStringNodeVtbl;
struct Ts4RendStringNode {
    Ts4RendStringNodeVtbl *vt;  /* +0x00 V 886FEB18 */
};

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}
TS4_REND_FI const char *ts4_rend_handle_string(Ts4RendHandle *r)
{
    Ts4RendStringNode *node = (Ts4RendStringNode *)(unsigned long)(unsigned int)r->node;
    return node->vt->string(node, r, r->offset, 1);
}
TS4_REND_FI Ts4RendNameEntry *ts4_rend_name_find(Ts4RendNameEntry *it, Ts4RendNameEntry *end, u32 key)
{
    for (; it != end; ++it) {
        if (it->key == key) break;
    }
    return it;
}
TS4_REND_FI int ts4_rend_name_map_lookup(Ts4RendNameMap *map, u32 key)
{
    Ts4RendNameEntry *it = ts4_rend_name_find(map->begin, map->end, key);
    if (it != map->end) return it->value;
    return -1;
}

/* 0x886FEB18: when *index is still -1, look the handle's name child (0x415D9568) up in the display's name map
 * and store the mapped index (-1 when unknown). A handle without that child leaves *index alone. */
void ts4_rend_resolve_name_index_886FEB18(int *index, Ts4RendHandle handle)
{
    Ts4RendDisplay *display = lbl_88D45AD4;
    if (*index == -1) {
        u32 k_name = 0x415d9568;
        Ts4RendHandle name;
        ts4_handle_forward_88150770(&name, &handle, &k_name);
        if (!ts4_rend_handle_invalid(&name)) {
            *index = ts4_rend_name_map_lookup(display->name_map,
                                              ts4_crc32_cstr_seed_88608590(0, ts4_rend_handle_string(&name)));
        }
    }
}
