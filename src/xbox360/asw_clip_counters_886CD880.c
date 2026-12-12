/*
 * ASW: swing clip occurrence counters, Swing_DLL.xex 0x886CD880 (LTCG route, /Oc).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/asw_clip_counters_886CD880.c \
 *   ts4_swing_arm_clip_counters_886CD880=0x886CD880 --flags /Oc --auto-context
 *
 * 0x886CD880: called when clip `id` is taken. The per-player counter table (p28->p10->arr, indexed from the
 * first id of the slot whose type is 0x959A9407) gets, at `id`, the value at +0x54 of the clip now on top
 * of the play list (p2c->end[-1]). The bank entry keyed 0xB969814D gives a bit mask for (entry, id); for
 * every set bit i every clip record r listed in p28->p10->lists[i] has its counter re-armed from its own
 * record (bank->recs, 0x8c bytes, +0x54). ts4_check_slot_886CDA68 reads the same table (a counter <= 0 means
 * the clip may be chosen again), so this is the play-count / MaximumOccurency limiter of the clip query
 * (I: the +0x54 field name is inferred from that reader and docs/gameplay/movement-and-animation.md s4.3).
 * Match keys: the key passed by value through an inline helper (its stack store may then move above the
 * table store), the slot walk written as in w7b_e.c, and the bit rotated in the for-increment.
 */
typedef unsigned int u32;
#ifdef _MSC_VER
#define ASW_FI static __forceinline
#else
#define ASW_FI static inline
#endif
typedef struct Rel { int rel; u32 count; } Rel;
typedef struct Slot { unsigned char pad[0xc]; u32 key; int v10; unsigned char pad2[0x28 - 0x14]; } Slot;
typedef struct Grp { unsigned char pad[0x14]; Rel h; } Grp;
typedef struct P34 { unsigned char pad[0xc]; Grp *p0c; } P34;
typedef struct U32Vec { u32 *begin, *end, *cap; } U32Vec;
typedef struct Tbl { unsigned char pad[0x14c]; int *arr; unsigned char pad150[0x158 - 0x150]; U32Vec *lists; } Tbl;
typedef struct Entry { Rel ids; char p[8]; } Entry;
typedef struct EntryTable { int offset; u32 count; } EntryTable;
typedef struct Rec { unsigned char pad[0x54]; int v54; unsigned char pad58[0x8c - 0x58]; } Rec;
typedef struct Bank { char p[8]; EntryTable entries; unsigned char pad10[0x50 - 0x10]; int recs; unsigned char pad54[0x84 - 0x54]; int masks; } Bank;
typedef struct Db { char p[0xc]; Bank *bank; } Db;
typedef struct P28 { unsigned char pad[0x10]; Tbl *p10; unsigned char pad14[4]; Db *p18; unsigned char pad2[0x560 - 0x1c]; int d560; } P28;
typedef struct C8 { unsigned char pad[0x54]; int v54; } C8;
typedef struct C4 { unsigned char pad[8]; C8 *p8; } C4;
typedef struct C0 { unsigned char pad[4]; C4 *p4; } C0;
typedef struct P2C { unsigned char pad[0x5c]; C0 **begin, **end; } P2C;
typedef struct O { unsigned char pad[0x28]; P28 *p28; P2C *p2c; unsigned char pad30[4]; P34 *p34; } O;
ASW_FI char *rel_base(int *r) { return (char *)r + *r; }
extern Entry *fn_8826C388(EntryTable *t, const unsigned int *key);
ASW_FI Entry *find_entry(EntryTable *t, unsigned int key)
{
    return fn_8826C388(t, &key);
}
ASW_FI Slot *slot_begin(Rel *r)
{
    Slot *x = 0;
    if (r->rel != -1) x = (Slot *)((char *)r + r->rel);
    return x;
}
ASW_FI Slot *slot_end(Rel *r)
{
    Slot *x = 0;
    if (r->rel != -1) x = (Slot *)((char *)r + (r->rel + r->count * 0x28));
    return x;
}

void ts4_swing_arm_clip_counters_886CD880(O *o, int id)
{
    if (id >= 0) {
        Grp *g = o->p34->p0c;
        Rel *h = &g->h;
        P28 *p28 = o->p28;
        Rel *sub;
        Slot *s, *send;
        int base = -1;
        Bank *bank;
        EntryTable *et;
        Entry *e;
        sub = (Rel *)((char *)h + (p28->d560 * 0x1c + h->rel));
        s = slot_begin(sub);
        send = slot_end(sub);
        for (; s != send; s++) {
            if (s->key == 0x959A9407) { base = s->v10; break; }
        }
        o->p28->p10->arr[id - base] = o->p2c->end[-1]->p4->p8->v54;
        bank = o->p28->p18->bank;
        et = &bank->entries;
        e = find_entry(et, 0xB969814D);
        if (e != 0) {
            u32 n = e->ids.count;
            int idx = e - (Entry *)rel_base(&et->offset);
            u32 mask = *(u32 *)(rel_base(&bank->masks) + 4 * (idx + o->p28->p18->bank->entries.count * id));
            if (mask != 0) {
                u32 i;
                u32 bit = 1;
                for (i = 0; i != n; i++, bit = (bit << 1) | (bit >> 31)) {
                    if (bit & mask) {
                        U32Vec *v = &o->p28->p10->lists[i];
                        u32 *pe = v->end;
                        u32 *p;
                        for (p = v->begin; p != pe; p++) {
                            u32 r = *p;
                            o->p28->p10->arr[r - base] = ((Rec *)rel_base(&bank->recs))[r].v54;
                        }
                    }
                }
            }
        }
    }
}
