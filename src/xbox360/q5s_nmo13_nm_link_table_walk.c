/* nmo13 2026-12-02: 16-byte link-table walkers and accessors (Swing_DLL.xex 0x8860A168..0x8861CC88).
 * Entry layout as in q5s_nmo12_nm_link_table_next.c: the first doubleword packs 20-bit links (0xFFFFF = none),
 * next in bits 63..44, mid in 43..24, lo in 23..4, then the 2-bit fa/fb flags; +8 key; +0xC holds a 27-bit
 * child link over a 5-bit kind. Here the doubleword is its own bitfield struct so a walker can copy it once.
 *   0x8860A168: search the next chain after idx for an entry with fa == 1 and the given key.
 *   0x8860A238: length of the child (which == 1) or lo chain of idx.
 *   0x8860A1F8: next link of idx, null-checked.
 *   0x8860A370: first child (which == 1) or lo link of idx, null-checked.
 *   0x8860A6C8, 0x8860A708, 0x8860A7E0: build an {owner, idx} iterator at the next, mid or child link.
 *   0x8861CC88: search the lo chain of a handle for key and hand the match to fn_8861C830.
 * Levers: the ents pointer copied through an address-taken local (`*pe = t->ents; e = &ents[i];`) gives the
 * target's index-first ldx/add; the same for the key in 0x8860A168 fixes the cmplw operand order; the copied
 * header doubleword keeps one ld per walker step. Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#define __inline inline
#endif
#define Q5S_NMO13_LINK_NONE 0xfffff
typedef struct Q5sNmo13LkHdr { u64 next : 20; u64 mid : 20; u64 lo : 20; u64 fa : 2; u64 fb : 2; } Q5sNmo13LkHdr;
typedef struct Q5sNmo13LkEnt { Q5sNmo13LkHdr h; u32 key; u32 child : 27; u32 kind : 5; } Q5sNmo13LkEnt;
typedef struct Q5sNmo13LkTab { u8 pad[0x2c]; Q5sNmo13LkEnt *ents; } Q5sNmo13LkTab;
typedef struct Q5sNmo13LkObj { u32 f0; Q5sNmo13LkTab *t; } Q5sNmo13LkObj;
typedef struct Q5sNmo13LkIt { Q5sNmo13LkObj *o; u32 idx; } Q5sNmo13LkIt;
typedef struct Q5sNmo13LkId { u32 a; u32 id; } Q5sNmo13LkId;
extern void fn_8861C830(void *, u32);

static __inline u32 q5s_nmo13_lk_next(Q5sNmo13LkTab *t, u32 idx)
{
    Q5sNmo13LkEnt *e = &t->ents[idx];
    return (u32)(e->h.next != Q5S_NMO13_LINK_NONE ? e->h.next : Q5S_NMO13_LINK_NONE);
}

static __inline u32 q5s_nmo13_lk_mid(Q5sNmo13LkTab *t, u32 idx)
{
    return (u32)t->ents[idx].h.mid;
}

u32 ts4_link_table_find_flagged_key_8860A168(Q5sNmo13LkTab *t, const u32 *key, u32 idx)
{
    if (idx != Q5S_NMO13_LINK_NONE) {
        u32 c;
        for (c = q5s_nmo13_lk_next(t, idx); c != Q5S_NMO13_LINK_NONE; ) {
            Q5sNmo13LkEnt *e = &t->ents[c];
            Q5sNmo13LkHdr h = e->h;
            if ((int)h.fa == 1) {
                u32 k;
                u32 *pk = &k;
                *pk = *key;
                if (e->key == k) return c;
            }
            c = (u32)(h.next != Q5S_NMO13_LINK_NONE ? h.next : Q5S_NMO13_LINK_NONE);
        }
        return c;
    }
    return Q5S_NMO13_LINK_NONE;
}

u32 ts4_link_table_chain_len_sel_8860A238(Q5sNmo13LkTab *t, u32 idx, int which)
{
    u32 n = 0;
    u32 c;
    Q5sNmo13LkEnt *e = &t->ents[idx];
    if (which == 1) c = e->child;
    else c = (u32)e->h.lo;
    for (; c != Q5S_NMO13_LINK_NONE; c = q5s_nmo13_lk_next(t, c))
        n++;
    return n;
}

u32 ts4_link_table_next_checked_8860A1F8(Q5sNmo13LkTab *t, u32 idx)
{
    if (idx != Q5S_NMO13_LINK_NONE) {
        Q5sNmo13LkEnt *ents;
        Q5sNmo13LkEnt **pe = &ents;
        Q5sNmo13LkEnt *e;
        *pe = t->ents;
        e = &ents[idx];
        return (u32)(e->h.next == Q5S_NMO13_LINK_NONE ? Q5S_NMO13_LINK_NONE : e->h.next);
    }
    return Q5S_NMO13_LINK_NONE;
}

u32 ts4_link_table_first_sel_8860A370(Q5sNmo13LkTab *t, u32 idx, int which)
{
    Q5sNmo13LkEnt *ents;
    Q5sNmo13LkEnt **pe = &ents;
    Q5sNmo13LkEnt *e;
    if (idx == Q5S_NMO13_LINK_NONE) return Q5S_NMO13_LINK_NONE;
    *pe = t->ents;
    e = &ents[idx];
    if (which == 1) return e->child;
    return (u32)e->h.lo;
}

void ts4_link_table_iter_next_8860A6C8(Q5sNmo13LkObj *o, Q5sNmo13LkIt *it, Q5sNmo13LkIt *out)
{
    Q5sNmo13LkEnt *ents;
    Q5sNmo13LkEnt **pe = &ents;
    Q5sNmo13LkEnt *e;
    out->o = o;
    *pe = o->t->ents;
    e = &ents[it->idx];
    out->idx = (u32)(e->h.next != Q5S_NMO13_LINK_NONE ? e->h.next : Q5S_NMO13_LINK_NONE);
}

void ts4_link_table_iter_mid_8860A708(Q5sNmo13LkObj *o, Q5sNmo13LkIt *it, Q5sNmo13LkIt *out)
{
    out->o = o;
    out->idx = it->idx != Q5S_NMO13_LINK_NONE ? q5s_nmo13_lk_mid(o->t, it->idx) : Q5S_NMO13_LINK_NONE;
}

void ts4_link_table_child_iter_8860A7E0(Q5sNmo13LkObj *o, Q5sNmo13LkIt *it, Q5sNmo13LkIt *out)
{
    Q5sNmo13LkEnt *ents;
    Q5sNmo13LkEnt **pe = &ents;
    out->o = o;
    *pe = o->t->ents;
    out->idx = ents[it->idx].child;
}

void ts4_link_table_find_lo_key_apply_8861CC88(Q5sNmo13LkObj *o, Q5sNmo13LkId *h, const u32 *key)
{
    Q5sNmo13LkTab *t = o->t;
    u32 c;
    for (c = (u32)t->ents[h->id].h.lo; c != Q5S_NMO13_LINK_NONE; c = q5s_nmo13_lk_next(t, c)) {
        if (t->ents[c].key == *key) break;
    }
    if (c != Q5S_NMO13_LINK_NONE)
        fn_8861C830(t, c);
}
