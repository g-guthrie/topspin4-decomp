/* nearmiss: 4 off (LTCG, /Oc, no context). (a) the path pointer passed to the CRC: target 'li r3,0; lwz r31,0x60(r1);
 * mr r4,r31', candidate 'lwz r4,0x60(r1); li r3,0; mr r31,r4' (which copy of the pointer is primary);
 * (b) the final 'add r11,r10,r11' of ranges + idx*12 has its operands the other way round.
 * Tried: hash through a forceinline wrapper, local/no local for the pointer, index forms, perm_auto 150 s.
 * What it does: formats a name into a text, looks its CRC up in the display's name map (+0x1573C) and returns
 * the entry's range (first, count) from the range table. */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef struct Text { char *ptr; u32 a, b; } Text;
typedef struct Range { int begin; int end; int pad; } Range;
typedef struct Tab { Ts4RendNameMap names; char pad[0x18]; Range *ranges; } Tab;
typedef struct Disp { char pad[0x1573C]; Tab *tab; } Disp;
extern Disp *lbl_88D45AD4;
extern void ts4_assign_formatted_text(Text *dst, const char *text);
extern void ts4_if_call_seq_u32_off0_8862FA88(Text *dst, Text *src);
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
static __forceinline u32 hash_name(const char *p){ return ts4_crc32_cstr_seed_88608590(0, p); }
u32 f_88730BF0(void *a, void *b, const char *name, void *d, int *first, int *count)
{
    Text t, path;
    Tab *tab;
    int idx;
    Range *r;
    char *p;
    (void)a; (void)b; (void)d;
    ts4_assign_formatted_text(&t, name);
    ts4_if_call_seq_u32_off0_8862FA88(&path, &t);
    ts4_destroy_owned_object(t.ptr);
    p = path.ptr;
{ u32 crc = ts4_crc32_cstr_seed_88608590(0, p);
    tab = lbl_88D45AD4->tab;
    idx = name_lookup(&tab->names, crc); }
    if (idx == -1) {
        ts4_destroy_owned_object(p);
        return 1;
    }
    r = &tab->ranges[idx];
    *first = r->begin;
    *count = r->end - r->begin;
    ts4_destroy_owned_object(p);
    return 0;
}
