/*
 * DRAFT (q5s_nmo23, near miss): fn_881EAD40, string-table get-or-add on owner->table (+0x25C).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo23_881EAD40_nearmiss.cpp
 *        ts4_strtab_get_or_add_881EAD40=0x881EAD40 --context src/xbox360/dg1_string_table_find.c
 *        --context src/xbox360/fk2_001.c --context src/xbox360/pp1_pool_primer.c
 *        --include ts4_string_table_find_881FBA58   -> FAIL, size 0x90 vs 0x8c
 * Everything from the find call on matches (cntlzw bool from the inline iterator operator==,
 * `li r3,0`, folded null test on the found path, shared 0x58 slot, 0x80 frame). Blocker: target
 * keeps the owner in r31 and recomputes `addi rX,r31,0x25c` for each call; ours CSEs the table
 * address into r31 (2 extra mr). Find uses arg r4, insert uses arg r5.
 * Tried: raw `(char *)o + 0x25c` for the insert table; table as a base class (adds a null check);
 * __restrict self with re-read self->owner (reloads); no context; /Oc; adding fk_002.c context.
 * q5s_nmo24 also tried (all still 0x90, the table CSE'd into r31): the table as a nested member
 * (owner->in.table, in at +0x200); owner inline members Find()/Add() wrapping the table calls; table as
 * tables[1] of an array at +0x258; the insert taking it.table from the iterator; no `o` local with
 * self->owner->table each time (and a `*const owner` member): reloads owner, size 0xa4.
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo23GaNode {
    u32 key;
    char *value;                   /* +0x04 */
};

struct Q5sNmo23GaIt {
    void *table;
    Q5sNmo23GaNode *node;          /* +0x04 */
};

extern "C" Q5sNmo23GaNode *ts4_string_table_find_881FBA58(void *table, u32 key, u32 *c, u32 *b,
                                                          Q5sNmo23GaNode **prev);
extern "C" Q5sNmo23GaIt *ts4_call_seq_fn_881FBA58_881EDD30(Q5sNmo23GaIt *out, void *table, u32 key);
extern "C" char lbl_88C6979C[];

struct Q5sNmo23GaTable {
    u32 w[1];
    Q5sNmo23GaIt Find(u32 key) {
        u32 c, b;
        Q5sNmo23GaNode *prev;
        Q5sNmo23GaIt r;
        r.table = this;
        r.node = ts4_string_table_find_881FBA58(this, key, &c, &b, &prev);
        return r;
    }
    Q5sNmo23GaIt End() { Q5sNmo23GaIt r; r.table = this; r.node = 0; return r; }
};

static inline bool operator==(const Q5sNmo23GaIt &a, const Q5sNmo23GaIt &b)
{
    return a.node == b.node && a.table == b.table;
}

struct Q5sNmo23GaOwner {
    char pad[0x25c];
    Q5sNmo23GaTable table;         /* +0x25C */
};

struct Q5sNmo23GaSelf {
    u32 f0;
    Q5sNmo23GaOwner *owner;        /* +0x04 */
    u8 can_add;                    /* +0x08 */
};

extern "C" char *ts4_strtab_get_or_add_881EAD40(Q5sNmo23GaSelf *self, u32 key, u32 add_key)
{
    Q5sNmo23GaOwner *o = self->owner;
    Q5sNmo23GaIt it = o->table.Find(key);
    if (it == o->table.End()) {
        Q5sNmo23GaIt ins;
        if (!self->can_add)
            return 0;
        it.node = ts4_call_seq_fn_881FBA58_881EDD30(&ins, &o->table, add_key)->node;
    }
    if (it.node == 0)
        return lbl_88C6979C;
    return it.node->value;
}
