/* nearmiss: 3 off (plain and LTCG, /Oc): target keeps the table pointer in r11 (`lwz r11,0x30(r11);
 * lwz r10,8(r11); lwz r11,4(r11)`), every source form tried puts it in r9 (`lwz r9,0x30(r11); lwz r10,8(r9);
 * lwz r11,4(r9)`). Tried: C inline find/lookup (4 shapes), all-in-body, begin/end order, re-read through the
 * display pointer, C++ member lookup (3 shapes), perm_auto 121 candidates. Rule R3 class (register reuse after
 * last use) in docs/agents/regalloc.md, no known source lever.
 * 0x88700D58: resolve the string child 0x931F8B76 of a by-value data handle; when non-empty, look its CRC-32
 * up in the display's {crc, value} table (lbl_88D45AD4+0x30 -> {+4 begin, +8 end}) and store the value, or
 * -1 when absent, at self+0x48. */
typedef unsigned int u32;
typedef struct H { u32 node, offset, extra; } H;
typedef struct KV { u32 key; int value; } KV;
typedef struct Table { u32 f0; KV *begin; KV *end; } Table;
typedef struct Disp { char p0[0x30]; Table *table; } Disp;
typedef struct Self { char p0[0x48]; int f48; } Self;
extern Disp *lbl_88D45AD4;
extern const char *ts4_ref_invoke_886F8058(H *h, u32 *key);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
static __inline KV *find(KV *it, KV *end, u32 crc)
{
    for (; it != end; ++it) if (it->key == crc) break;
    return it;
}
static __inline int lookup(Table *t, u32 crc)
{
    KV *it = find(t->begin, t->end, crc);
    return it != t->end ? it->value : -1;
}
void ts4_rend_set_index_from_named_child_88700D58(Self *self, H h)
{
    u32 key = 0x931f8b76;
    const char *s = ts4_ref_invoke_886F8058(&h, &key);
    if (*s) {
        self->f48 = lookup(lbl_88D45AD4->table, ts4_crc32_cstr_seed_88608590(0, s));
    }
}
