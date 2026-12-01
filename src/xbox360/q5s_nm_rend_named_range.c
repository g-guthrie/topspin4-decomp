/* Swing_DLL.xex 0x88730BF0: formats a name into a text, looks its CRC up in the display's name map (+0x1573C)
 * and returns the entry's range (first, count) from the range table. Returns 0 when found, 1 otherwise.
 * The range table is read at the use (lbl_88D45AD4->tab->ranges[idx]); a named base local flips the add.
 * Supersedes drafts/q5s_rend_88730bf0_nearmiss.c. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef struct RendRangeText { char *ptr; u32 a, b; } RendRangeText;
typedef struct RendRange { int begin; int end; int pad; } RendRange;
typedef struct RendRangeTab { Ts4RendNameMap names; char pad[0x18]; RendRange *ranges; } RendRangeTab;
typedef struct RendRangeDisp { char pad[0x1573C]; RendRangeTab *tab; } RendRangeDisp;
extern RendRangeDisp *lbl_88D45AD4;
extern void ts4_assign_formatted_text(RendRangeText *dst, const char *text);
extern void ts4_if_call_seq_u32_off0_8862FA88(RendRangeText *dst, RendRangeText *src);
extern void ts4_destroy_owned_object(void *p);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *text);
static __forceinline Ts4RendNameEntry *name_find(Ts4RendNameEntry *it, Ts4RendNameEntry *end, u32 key)
{
    for (; it != end; ++it) {
        if (it->key == key) break;
    }
    return it;
}
static __forceinline int name_lookup(Ts4RendNameMap *map, u32 key)
{
    Ts4RendNameEntry *end = map->end;
    Ts4RendNameEntry *it = name_find(map->begin, end, key);
    int idx = -1;
    if (it != end) idx = it->value;
    return idx;
}
u32 ts4_rend_named_range_lookup_88730BF0(void *a, void *b, const char *name, void *d, int *first, int *count)
{
    RendRangeText t, path;
    int idx;
    RendRange *r;
    char *p;
    (void)a; (void)b; (void)d;
    ts4_assign_formatted_text(&t, name);
    ts4_if_call_seq_u32_off0_8862FA88(&path, &t);
    ts4_destroy_owned_object(t.ptr);
    p = path.ptr;
    {
        u32 crc = ts4_crc32_cstr_seed_88608590(0, p);
        idx = name_lookup(&lbl_88D45AD4->tab->names, crc);
    }
    if (idx == -1) {
        ts4_destroy_owned_object(p);
        return 1;
    }
    r = &lbl_88D45AD4->tab->ranges[idx];
    *first = r->begin;
    *count = r->end - r->begin;
    ts4_destroy_owned_object(p);
    return 0;
}
