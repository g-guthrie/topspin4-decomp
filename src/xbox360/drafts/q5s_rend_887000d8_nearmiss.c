/* nearmiss: 12 off (LTCG, /Oc, no context), all in the final bit-field pack; same instructions and size 0xEC.
 * Target computes (old & 1) into r3 first and kind << 4 into a fresh register (r9), then reuses r7/r6/r3/r9;
 * this candidate shifts kind in place (slwi r6,r6,4) first and puts the temporaries in r5/r11/r10/r9, i.e.
 * the two operands of (old & 1) | (kind << 4) are evaluated in the other order.
 * Tried: all 24 assignment orders of the four fields (kind must be first for the size), parameter types
 * u32/int/u8 for kind, f2, f1, a forceinline setter, a forceinline body, zeroing the flags first, a
 * temporary struct, perm_auto 100 s.
 * Settled by this candidate (byte-exact up to +0xB8): both name lookups read map->end twice (find(begin,
 * m->end) then 'it != m->end'), which keeps the found path from being threaded past the end test; the two
 * keys are read into locals before their loops.
 * What it does: fills a pass/texture binding record: index = render-texture index of the object's alternate
 * name (+0x10) when it is in the display's texture name map, else of its name (+0); the alternate index is
 * kept at +8; two bytes and a packed byte {kind:4, f3:1, f2:1, f1:1, keep:1} come from the arguments. */
typedef unsigned int u32; typedef unsigned char u8;
#ifdef _MSC_VER
#define FI static __forceinline
#else
#define FI static inline
#endif
typedef struct Entry { u32 key; int value; } Entry;
typedef struct Map { u32 p0; Entry *begin; Entry *end; } Map;
typedef struct Disp { u8 p0[0x10]; Map *map; } Disp;
extern Disp *lbl_88D45AD4;
typedef struct Self { u32 name; u32 p4[3]; u32 alt; } Self;
typedef struct Out { u8 kind : 4; u8 f3 : 1; u8 f2 : 1; u8 f1 : 1; u8 keep : 1; u8 b1; u8 b2; u8 b3; int index; int alt_index; } Out;
FI Entry *find(Entry *it, Entry *end, u32 key) { for (; it != end; ++it) { if (it->key == key) break; } return it; }
FI int lookup(Map *m, u32 key) { Entry *it = find(m->begin, m->end, key); if (it != m->end) return it->value; return -1; }
void f(Self *s, Out *o, u8 b1, u32 kind, u32 f2, u32 f1, u8 f3, u8 b2)
{
    u32 name = s->name;
    Map *m = lbl_88D45AD4->map;
    int idx = lookup(m, name);
    u32 alt_name = s->alt;
    int alt = lookup(m, alt_name);
    o->alt_index = alt;
    if (alt != -1) o->index = alt; else o->index = idx;
    o->b1 = b1;
    o->b2 = b2;
    o->kind = kind; o->f2 = f2; o->f3 = f3; o->f1 = f1;
}
