/* q5s rules: XData record lookups (Swing_DLL.xex 0x88866AA0-0x888693C4). Plain route, no flags.
 * Record tables are self-relative arrays (Ts4RelArray: offset from the header, -1 = empty) found either
 * through a list of sources (virtual slot 0x48) or through the global hash table lbl_88D458F0. */
#include "include/ts4/ts4.h"

typedef unsigned int u32;
typedef unsigned char u8;

/* ---- 0x88866AA0: search every source's 12-byte record table for a key ---- */
typedef struct Q5sRxEntry12 { u32 id; u32 a; u32 b; } Q5sRxEntry12;
typedef struct Q5sRxSrc Q5sRxSrc;
struct Q5sRxSrc {
    struct { char pad[0x48]; Ts4RelArray *(*get_table)(Q5sRxSrc *self, int arg); } *vtable;
};
typedef struct Q5sRxSrcSlot { Q5sRxSrc *src; u32 pad[3]; } Q5sRxSrcSlot;
typedef struct Q5sRxSrcList { u32 pad; Q5sRxSrcSlot **slots; u32 count; } Q5sRxSrcList;
void *ts4_offset_array_end12_881AD078(Ts4RelArray *header);

/* 0x88866AA0: first record whose id equals *key over the tables of all sources in list (0 if none) */
Q5sRxEntry12 *ts4_find_entry12_by_key_88866AA0(u32 *key, Q5sRxSrcList *list)
{
    Q5sRxEntry12 *result = 0;
    u32 total = list->count;
    u32 i;
    for (i = 0; i < total; i++) {
        Q5sRxSrc *src = 0;
        Ts4RelArray *t;
        Q5sRxEntry12 *cur;
        Q5sRxEntry12 *end;
        if (i < list->count)
            src = list->slots[0][i].src;
        t = src->vtable->get_table(src, 0);
        cur = 0;
        if (t->offset != -1)
            cur = (Q5sRxEntry12 *)((char *)t + t->offset);
        end = (Q5sRxEntry12 *)ts4_offset_array_end12_881AD078(t);
        for (; cur != end; cur++) {
            if (*key == cur->id) {
                result = cur;
                break;
            }
        }
        if (result)
            break;
    }
    return result;
}

/* ---- global hash-table records (null 12-byte handle {0, 0xFFFFF, 0}) ---- */
typedef struct Q5sRxHandle12 { u32 a, b, c; } Q5sRxHandle12;
extern void *lbl_88D458F0;
extern void *ts4_hash_find_881AB900(void *table, u32 hash, Q5sRxHandle12 h);

/* Record table 0xECE067E5: 0x3C-byte entries keyed by (owner +0x2C, key +0x30). */
typedef struct Q5sRxOwnerRec {
    u8 _pad00[0x2C];
    u32 owner;                                   /* +0x2C V 888686B8 888688C8 */
    u32 key;                                     /* +0x30 V 888686B8 888688C8 */
    u8 _pad34[0x8];
} Q5sRxOwnerRec;
TS4_ASSERT_SIZE(Q5sRxOwnerRec, 0x3C);

/* 0x888686B8: record of table 0xECE067E5 matching (owner, key), or 0 (table assumed present) */
Q5sRxOwnerRec *ts4_owner_rec_find_888686B8(u32 owner, u32 key)
{
    Q5sRxHandle12 h;
    Ts4RelArray *t;
    Q5sRxOwnerRec *end;
    Q5sRxOwnerRec *cur;
    Q5sRxOwnerRec *it;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = (Ts4RelArray *)ts4_hash_find_881AB900(lbl_88D458F0, 0xECE067E5, h);
    end = 0;
    if (t->offset != -1)
        end = (Q5sRxOwnerRec *)((char *)t + t->offset) + t->count;
    cur = 0;
    if (t->offset != -1)
        cur = (Q5sRxOwnerRec *)((char *)t + t->offset);
    for (it = cur; it != end; it++) {
        if (it->key == key && it->owner == owner)
            return it;
    }
    return 0;
}

/* 0x888688C8: same lookup, but returns 0 when the table is missing */
Q5sRxOwnerRec *ts4_owner_rec_find_checked_888688C8(u32 owner, u32 key)
{
    Q5sRxHandle12 h;
    Ts4RelArray *t;
    Q5sRxOwnerRec *end;
    Q5sRxOwnerRec *cur;
    Q5sRxOwnerRec *result;
    Q5sRxOwnerRec *it;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = (Ts4RelArray *)ts4_hash_find_881AB900(lbl_88D458F0, 0xECE067E5, h);
    result = 0;
    if (t) {
        end = 0;
        if (t->offset != -1)
            end = (Q5sRxOwnerRec *)((char *)t + t->offset) + t->count;
        cur = 0;
        if (t->offset != -1)
            cur = (Q5sRxOwnerRec *)((char *)t + t->offset);
        for (it = cur; it != end; it++) {
            if (it->key == key && it->owner == owner) {
                result = it;
                break;
            }
        }
    }
    return result;
}

/* Record table 0x5621DE55: two self-relative arrays, 0x20-byte entries at +0x0 and 0x18-byte slots at +0xC. */
typedef struct Q5sRxFlagRec {
    u8 _pad00[0x1C];
    u8 used;                                     /* +0x1C V 888692D0 */
    u8 _pad1d[3];
} Q5sRxFlagRec;
TS4_ASSERT_SIZE(Q5sRxFlagRec, 0x20);
typedef struct Q5sRxSlot {
    u32 a, b, c, d, e;                           /* +0x00..+0x10 V 88869008 */
    u8 used;                                     /* +0x14 V 88869008 888692D0 */
    u8 _pad15[3];
} Q5sRxSlot;
TS4_ASSERT_SIZE(Q5sRxSlot, 0x18);
typedef struct Q5sRxSlotTable {
    Ts4RelArray recs;                            /* +0x00 V 888692D0 */
    u32 _pad08;
    Ts4RelArray slots;                           /* +0x0C V 88869008 888692D0 */
} Q5sRxSlotTable;

/* 0x888692D0: clear the used flag of every record and every slot of table 0x5621DE55 */
void ts4_slot_table_reset_888692D0(void)
{
    Q5sRxHandle12 h;
    Q5sRxSlotTable *t;
    Ts4RelArray *s;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = (Q5sRxSlotTable *)ts4_hash_find_881AB900(lbl_88D458F0, 0x5621DE55, h);
    if (t) {
        {
            Q5sRxFlagRec *end;
            Q5sRxFlagRec *cur;
            s = &t->recs;
            end = 0;
            if (s->offset != -1)
                end = (Q5sRxFlagRec *)((char *)s + s->offset) + s->count;
            cur = 0;
            if (s->offset != -1)
                cur = (Q5sRxFlagRec *)((char *)s + s->offset);
            for (; cur != end; cur++)
                cur->used = 0;
        }
        {
            Q5sRxSlot *end;
            Q5sRxSlot *cur;
            s = &t->slots;
            end = 0;
            if (s->offset != -1)
                end = (Q5sRxSlot *)((char *)s + s->offset) + s->count;
            cur = 0;
            if (s->offset != -1)
                cur = (Q5sRxSlot *)((char *)s + s->offset);
            for (; cur != end; cur++)
                cur->used = 0;
        }
    }
}

/* 0x88868EE0: true when any record of table 0x5621DE55 has its used flag set to 1 */
u32 ts4_slot_table_any_used_88868EE0(void)
{
    Q5sRxHandle12 h;
    Ts4RelArray *t;
    Q5sRxFlagRec *end;
    Q5sRxFlagRec *cur;
    Q5sRxFlagRec *it;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = (Ts4RelArray *)ts4_hash_find_881AB900(lbl_88D458F0, 0x5621DE55, h);
    if (t) {
        end = 0;
        if (t->offset != -1)
            end = (Q5sRxFlagRec *)((char *)t + t->offset) + t->count;
        cur = 0;
        if (t->offset != -1)
            cur = (Q5sRxFlagRec *)((char *)t + t->offset);
        for (it = cur; it != end; it++) {
            if (it->used == 1)
                return 1;
        }
    }
    return 0;
}

/* ---- slot table of ts4_hash_find_null_888689F8: 0x40-byte groups, each with three record arrays ---- */
typedef struct Q5sRxBigRec { u8 _pad00[0x316]; u8 used; u8 _pad317; } Q5sRxBigRec;      /* +0x316 V 888693C8 */
TS4_ASSERT_SIZE(Q5sRxBigRec, 0x318);
typedef struct Q5sRxMidRec { u8 _pad00[0x30D]; u8 used; u8 _pad30e[2]; } Q5sRxMidRec;   /* +0x30D V 888693C8 */
TS4_ASSERT_SIZE(Q5sRxMidRec, 0x310);
typedef struct Q5sRxGroupState {
    Ts4RelArray big;                             /* +0x00 V 888693C8 (group +0x0C) */
    u32 _pad08;
    Ts4RelArray mid;                             /* +0x0C V 888693C8 (group +0x18) */
    u32 _pad14;
    int sel;                                     /* +0x18 V 888693C8 (group +0x24, reset to -1) */
    u8 _pad1c[0x14];
    u8 used;                                     /* +0x30 V 888693C8 88868FA8 (group +0x3C) */
    u8 _pad31[3];
} Q5sRxGroupState;
typedef struct Q5sRxGroup {
    Ts4RelArray recs;                            /* +0x00 V 888693C8 (0x20-byte records) */
    u32 _pad08;
    Q5sRxGroupState state;                       /* +0x0C V 888693C8 */
} Q5sRxGroup;
TS4_ASSERT_SIZE(Q5sRxGroup, 0x40);
extern Ts4RelArray *ts4_hash_find_null_888689F8(void);

static __inline void q5s_rx_clear_recs(Ts4RelArray *s)
{
    Q5sRxFlagRec *e, *c;
    e = 0;
    if (s->offset != -1)
        e = (Q5sRxFlagRec *)((char *)s + s->offset) + s->count;
    c = 0;
    if (s->offset != -1)
        c = (Q5sRxFlagRec *)((char *)s + s->offset);
    for (; c != e; c++)
        c->used = 0;
}

static __inline void q5s_rx_clear_big(Ts4RelArray *s)
{
    Q5sRxBigRec *e, *c;
    e = 0;
    if (s->offset != -1)
        e = (Q5sRxBigRec *)((char *)s + s->offset) + s->count;
    c = 0;
    if (s->offset != -1)
        c = (Q5sRxBigRec *)((char *)s + s->offset);
    for (; c != e; c++)
        c->used = 0;
}

static __inline void q5s_rx_clear_mid(Ts4RelArray *s)
{
    Q5sRxMidRec *e, *c;
    e = 0;
    if (s->offset != -1)
        e = (Q5sRxMidRec *)((char *)s + s->offset) + s->count;
    c = 0;
    if (s->offset != -1)
        c = (Q5sRxMidRec *)((char *)s + s->offset);
    for (; c != e; c++)
        c->used = 0;
}

static __inline void q5s_rx_reset_state(Q5sRxGroupState *u)
{
    u->sel = -1;
    q5s_rx_clear_big(&u->big);
    q5s_rx_clear_mid(&u->mid);
}

/* 0x888693C8: clear every group of the slot table: group flag, record flags, selection (-1), sub-record flags */
void ts4_slot_groups_reset_888693C8(void)
{
    Ts4RelArray *t = ts4_hash_find_null_888689F8();
    Q5sRxGroup *end;
    Q5sRxGroup *cur;
    if (t) {
        end = 0;
        if (t->offset != -1)
            end = (Q5sRxGroup *)((char *)t + t->offset) + t->count;
        cur = 0;
        if (t->offset != -1)
            cur = (Q5sRxGroup *)((char *)t + t->offset);
        for (; cur != end; cur++) {
            cur->state.used = 0;
            q5s_rx_clear_recs(&cur->recs);
            q5s_rx_reset_state(&cur->state);
        }
    }
}
