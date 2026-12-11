/* Renderer: resolve a handle's name child through the display's second name map. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;

extern const char *ts4_ref_invoke_886F8058(Ts4RendHandle *ref, u32 *key);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *text);

/* g_Display view: name map at +0x18 (same {crc, index} entries as the +0xA0 map of 886FEB18). */
/* Object at g_Display+0x30: a name map behind a vtable (same shape as the +0x10 parameter table). */
typedef struct Ts4RendNameTable {
    void *vt;
    Ts4RendNameMap map;             /* +0x04 V 88700D58 */
} Ts4RendNameTable;
typedef struct Ts4RendDisplayMap18 {
    char pad_0000[0x10];
    Ts4RendNameTable *name_table_10; /* +0x10 V 88701998 (the parameter table of q5s_rend_split_view.c) */
    char pad_0014[4];
    Ts4RendNameMap *name_map_18;    /* +0x18 V 88700ED8 */
    char pad_001c[0x14];
    Ts4RendNameTable *name_table_30; /* +0x30 V 88700D58 */
} Ts4RendDisplayMap18;
extern Ts4RendDisplayMap18 *lbl_88D45AD4;   /* g_Display */

typedef struct Ts4RendNamedItem {
    char pad_0000[0x44];
    int name_index;                 /* +0x44 V 88700ED8 */
    int table_index;                /* +0x48 V 88700D58 */
} Ts4RendNamedItem;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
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

/* 0x88700ED8: read the handle's string child 0x225AA38D; when it is not empty, store the index its CRC maps
 * to in the display's +0x18 name map (-1 when unknown). */
void ts4_rend_item_resolve_name_88700ED8(Ts4RendNamedItem *item, Ts4RendHandle handle)
{
    u32 key = 0x225AA38D;
    const char *name = ts4_ref_invoke_886F8058(&handle, &key);
    if (*name) {
        item->name_index = ts4_rend_name_map_lookup(lbl_88D45AD4->name_map_18,
                                                    ts4_crc32_cstr_seed_88608590(0, name));
    }
}

/* 0x88700D58: same for the string child 0x931F8B76 and the name table at g_Display+0x30. */
void ts4_rend_item_resolve_table_name_88700D58(Ts4RendNamedItem *item, Ts4RendHandle handle)
{
    u32 key = 0x931F8B76;
    const char *name = ts4_ref_invoke_886F8058(&handle, &key);
    if (*name) {
        item->table_index = ts4_rend_name_map_lookup(&lbl_88D45AD4->name_table_30->map,
                                                     ts4_crc32_cstr_seed_88608590(0, name));
    }
}

TS4_REND_FI Ts4RendNameEntry *ts4_rend_name_map_find(Ts4RendNameMap *map, u32 key)
{
    return ts4_rend_name_find(map->begin, map->end, key);
}

/* 0x88701998: search the g_Display+0x10 table for the CRC of the handle's string child 0x81728B86. The
 * result is not used: the search loop is all that is left in the retail build. */
void ts4_rend_display_find_rt_by_xdata_name_88701998(Ts4RendHandle handle)
{
    u32 key = 0x81728B86;
    Ts4RendDisplayMap18 *display = lbl_88D45AD4;
    ts4_rend_name_map_find(&display->name_table_10->map,
                           ts4_crc32_cstr_seed_88608590(0, ts4_ref_invoke_886F8058(&handle, &key)));
}
