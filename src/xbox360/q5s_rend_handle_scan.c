/* Renderer: scans over vectors of 12-byte data handles ({node, offset, extra}; null = {0, 0xFFFFF, 0}).
 * LTCG route, /Oc. */
typedef unsigned int u32;

typedef struct Ts4RendDataHandle { u32 node, offset, extra; } Ts4RendDataHandle;

typedef struct Ts4RendHandleList {
    char pad_0000[0x10];
    Ts4RendDataHandle *begin;   /* +0x10 V 886FDAC8 */
    Ts4RendDataHandle *end;     /* +0x14 V 886FDAC8 */
} Ts4RendHandleList;

/* child lookup by key hash: writes the child handle to *out */
extern Ts4RendDataHandle *ts4_handle_forward_88150770(Ts4RendDataHandle *out, Ts4RendDataHandle *in, u32 *key);
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendDataHandle *h);

/* 0x886FDAC8: return the first handle of the list whose child 0x64A3FDE0 is missing or reads as int 0;
 * the null handle when every entry has a non-zero one. */
Ts4RendDataHandle *ts4_rend_handle_list_first_unset_886FDAC8(Ts4RendDataHandle *out, Ts4RendHandleList *list)
{
    Ts4RendDataHandle *end = list->end, *it = list->begin;
    u32 key = 0x64a3fde0;
    for (; it != end; it++) {
        Ts4RendDataHandle child;
        ts4_handle_forward_88150770(&child, it, &key);
        if (child.offset == 0xfffff || !ts4_gp0_xdata_get_int32_88163D18(&child)) {
            Ts4RendDataHandle found = *it;
            *out = found;
            return out;
        }
    }
    out->offset = 0xfffff;
    out->extra = 0;
    out->node = 0;
    return out;
}
