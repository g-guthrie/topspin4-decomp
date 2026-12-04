/* nmo2 2026-12-02: still 1 off (dead mr r11,r9). Tried: set copied through a second local (s0 -> set), a copy passed to glue_set_lists, address-taken &set, recs/sides order swapped, lists from self->set reload, recs via a block-local alias; LTCG with pp1_pool_primer context gives the same 61-off shifted diff. */
/* nearmiss: 1 off (one missing dead `mr r11,r9` copy of the set pointer at 0x887D3198, which shifts the rest by 4 bytes); concrete blocker: the copy comes from a register-allocator coalescing decision that no source shape reproduced (inline rec/rel_data helpers, struct block copy of the set, self->set reloads, ?: and ^1 forms for the list count, and 200 s of perm_auto --targeted all stay at 1); needs regalloc_mutate beam search or the original helper inlined from a still-unmatched TS4_REL_AT caller */
/* Swing_DLL.xex glue 0x887D3148: scan both sides' id lists (one or two lists per side, by the set's kind hash)
 * for records tagged 0x64A3FAF1; with the config block armed, a record must also have a valid +0x1C id.
 * Writes whether both sides had a hit and returns whether more than one hit was found. */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GlueSlotRec {               /* 0x20 bytes */
    char pad_0000[0x18];
    u32 tag;                                /* +0x18 */
    int id;                                 /* +0x1C */
} GlueSlotRec;

typedef struct GlueSlotSide {              /* 0x10 bytes */
    Ts4RelArray12 ids;                      /* +0x00 int indices into recs */
    u32 pad_000c;
} GlueSlotSide;

typedef struct GlueSlotSet {
    char pad_0000[0x214];
    Ts4RelArray12 recs;                     /* +0x214 GlueSlotRec */
    Ts4RelArray12 sides;                    /* +0x220 GlueSlotSide */
    u32 kind;                               /* +0x22C */
} GlueSlotSet;

typedef struct GlueSlotCfg {
    char pad_0000[0x1C];
    u8 armed;                               /* +0x1C */
    u8 disarmed;                            /* +0x1D */
} GlueSlotCfg;

typedef struct GlueSlotOwner {
    char pad_0000[0x104];
    GlueSlotSet *set;                       /* +0x104 */
    char pad_0108[0x11C - 0x108];
    GlueSlotCfg *cfg;                       /* +0x11C */
} GlueSlotOwner;

static __inline int glue_cfg_armed(GlueSlotCfg *c)
{
    if (c->armed != 0) {
        if (c->disarmed == 0) return 1;
    }
    return 0;
}

static __inline int glue_set_lists(GlueSlotSet *s)
{
    return ((s->kind == 0xCD0B222Fu) ^ 1) + 1;
}

u8 ts4_glue_slot_scan_887D3148(GlueSlotOwner *self, u8 *both)
{
    GlueSlotCfg *c = self->cfg;
    u8 seen[2];
    u32 count;
    u8 armed;
    GlueSlotSet *set;
    int lists;
    int side;
    Ts4RelArray12 *recs;
    Ts4RelArray12 *sides;
    seen[0] = 0;
    count = 0;
    seen[1] = 0;
    armed = glue_cfg_armed(c);
    set = self->set;
    recs = &set->recs;
    sides = &set->sides;
    lists = glue_set_lists(set);
    for (side = 0; side < 2; side++) {
        int j;
        for (j = 0; j < lists; j++) {
            GlueSlotSide *sd = TS4_REL_AT(GlueSlotSide, sides, side);
            int idx = TS4_REL_AT(int, &sd->ids, j)[0];
            GlueSlotRec *r = TS4_REL_AT(GlueSlotRec, recs, idx);
            if (r->tag == 0x64A3FAF1u && (!armed || r->id != -1)) {
                count++;
                seen[side] = 1;
            }
        }
    }
    *both = seen[0] && seen[1];
    return count > 1;
}
