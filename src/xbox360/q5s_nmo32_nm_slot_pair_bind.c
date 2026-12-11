/* q5s nmo32 0x887E1AB8: bind two optional items to their slots and run the slot step on both.
 * For each non-null item, the slot is entry[item->idx] (0x10-byte entries at +0, item pointer at +4);
 * an empty slot takes the item. fn_887E1928(self, slot, x) runs for each slot (null when the item is null),
 * then fn_887DAC00 finishes the first slot and, when present, the second.
 * LTCG route, /Oc, no context.
 * Codegen: `!a ? 0 : slot(a)` puts the null path first; the second item reuses its parameter
 * (`if (b) b = slot(b)`, so the null case keeps r30); the tail is written as
 * `if (b) { f(pa); f(b); } else f(pa);` (a plain `f(pa); if (b) f(b);` calls before the test). */
typedef unsigned int u32;

typedef struct NmoSp_Item {
    char pad00[0x60];
    u32 idx; /* +0x60 */
} NmoSp_Item;

typedef struct NmoSp_Entry {
    u32 a;
    NmoSp_Item *item; /* +0x04 */
    u32 c;
    u32 d;
} NmoSp_Entry;

typedef struct NmoSp_Self {
    NmoSp_Entry e[1];
} NmoSp_Self;

extern void fn_887E1928(NmoSp_Self *self, void *slot, u32 x);
extern void fn_887DAC00(void *slot);

static void *q5s_nmo32_sp_slot(NmoSp_Self *self, NmoSp_Item *it)
{
    if (self->e[it->idx].item == 0)
        self->e[it->idx].item = it;
    return &self->e[it->idx].item;
}

void ts4_slot_pair_bind_887E1AB8(NmoSp_Self *self, void *a, void *b, u32 x)
{
    void *pa = !a ? 0 : q5s_nmo32_sp_slot(self, (NmoSp_Item *)a);
    fn_887E1928(self, pa, x);
    if (b)
        b = q5s_nmo32_sp_slot(self, (NmoSp_Item *)b);
    fn_887E1928(self, b, x);
    if (b) {
        fn_887DAC00(pa);
        fn_887DAC00(b);
    } else
        fn_887DAC00(pa);
}
