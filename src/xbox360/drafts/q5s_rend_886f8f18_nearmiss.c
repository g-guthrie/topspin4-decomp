/* nearmiss: 14 off (LTCG /Oc, context pp1_pool_primer.c); register numbering only. The key is now loaded first as in the target (the lookup takes the key by value and hands its address to the find helper). Left: the target numbers display r8, out r7, loop temp r6; ours out r6, display r7, loop temp r8 (the by-value key copy seems to take one rotation slot). Not moved by: display local, key local, C++ member on the out struct, find(begin,end,key) vs find(map,key), key passed by address from a caller block local. The idx = -1 local form changes the size (53 off). */
/* Renderer: resolve the three name keys of a description into indices through the display's key
 * tables (linear search, -1 when a key is absent). The third key goes through the name map and yields
 * a field of the named record. LTCG route, /Oc. */
#include "include/ts4/render.h"

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */

/* Description holding the three keys. */
typedef struct Ts4RendKeyedDesc {
    char pad_0000[0x6C];
    unsigned int key_6c;        /* +0x6C V 886F8F18: looked up in display->keys_2c */
    unsigned int key_70;        /* +0x70 V 886F8F18: looked up in display->keys_1c */
    unsigned int name_key;      /* +0x74 V 886F8F18: looked up in display->name_map */
} Ts4RendKeyedDesc;

typedef struct Ts4RendResolvedIds {
    int id_1c;                  /* +0x00 V 886F8F18 */
    int id_2c;                  /* +0x04 V 886F8F18 */
    int record_value;           /* +0x08 V 886F8F18: left unchanged when the name is unknown */
} Ts4RendResolvedIds;

TS4_REND_FI Ts4RendNameEntry *ts4_rend_name_map_find(Ts4RendNameMap *m, const unsigned int *key)
{
    Ts4RendNameEntry *end = m->end;
    Ts4RendNameEntry *it = m->begin;
    for (; it != end; it++)
        if (it->key == *key)
            break;
    return it;
}
TS4_REND_FI int ts4_rend_name_map_index(Ts4RendNameMap *m, unsigned int key)
{
    Ts4RendNameEntry *it = ts4_rend_name_map_find(m, &key);
    if (it != m->end)
        return it->value;
    return -1;
}
/* 0x886F8F18 */
int ts4_rend_resolve_ids_886F8F18(Ts4RendResolvedIds *out, Ts4RendKeyedDesc *desc)
{
    int index; unsigned int k1 = desc->key_70; Ts4RendDisplay *d = lbl_88D45AD4;
    out->id_1c = ts4_rend_name_map_index(&d->keys_1c->map, k1);
    out->id_2c = ts4_rend_name_map_index(&d->keys_2c->map, desc->key_6c);
    index = ts4_rend_name_map_index(d->name_map, desc->name_key);
    if (index != -1)
        out->record_value = ((Ts4RendNameRecordTable *)d->name_map)->records[index].value_98;
    return 1;
}
