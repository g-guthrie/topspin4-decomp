/* nmo12 2026-12-02: 16-byte link-table walkers (Swing_DLL.xex 0x88610068, 0x8860B500, 0x88610BC8, 0x8860A620,
 * 0x8860A748). Entry layout follows the nmo3 draft (src/xbox360/drafts/q5s_nmo3_8860A1F8_nearmiss.c): the first
 * doubleword packs 20-bit links (0xFFFFF = none), next in bits 63..44 and lo in bits 23..4; +0xC holds a
 * 27-bit child link over a 5-bit kind (MSVC allocates the first-declared bitfield at the high end here).
 *   0x88610068: next link of idx (r4 unused).
 *   0x8860B500: build a {owner, idx} iterator at the next link (idx 0xFFFFF stays 0xFFFFF).
 *   0x88610BC8: length of the next chain starting at idx.
 *   0x8860A620: length of the next chain starting at an iterator entry's lo link.
 *   0x8860A748: length of the next chain starting at an iterator entry's child link.
 * The next-link read is `(u32)(e->next != NONE ? e->next : NONE)` through an entry pointer: the 64-bit compare
 * and truncation of both arms match the target only in that shape. The counters need a local copy of the
 * cursor (0x88610BC8) or a helper for the first link (0x8860A620, 0x8860A748).
 * Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#define __inline inline
#endif
#define Q5S_NMO12_LINK_NONE 0xfffff
typedef struct Q5sNmo12LkEnt { u64 next : 20; u64 mid : 20; u64 lo : 20; u64 fa : 2; u64 fb : 2; u32 key; u32 child : 27; u32 kind : 5; } Q5sNmo12LkEnt;
typedef struct Q5sNmo12LkTab { u8 pad[0x2c]; Q5sNmo12LkEnt *ents; } Q5sNmo12LkTab;
typedef struct Q5sNmo12LkObj { u32 f0; Q5sNmo12LkTab *tab; } Q5sNmo12LkObj;
typedef struct Q5sNmo12LkObj8 { u32 f0, f4; Q5sNmo12LkTab *tab; } Q5sNmo12LkObj8;
typedef struct Q5sNmo12LkIt { Q5sNmo12LkObj *o; u32 idx; } Q5sNmo12LkIt;

static __inline u32 q5s_nmo12_lk_next(Q5sNmo12LkTab *t, u32 idx)
{
    Q5sNmo12LkEnt *e = &t->ents[idx];
    return (u32)(e->next != Q5S_NMO12_LINK_NONE ? e->next : Q5S_NMO12_LINK_NONE);
}

static __inline u32 q5s_nmo12_lk_lo(Q5sNmo12LkTab *t, u32 idx)
{
    return (u32)t->ents[idx].lo;
}

static __inline u32 q5s_nmo12_lk_child(Q5sNmo12LkTab *t, u32 idx)
{
    return t->ents[idx].child;
}

u32 ts4_link_table_next_88610068(Q5sNmo12LkObj *o, u32 unused, u32 idx)
{
    (void)unused;
    return q5s_nmo12_lk_next(o->tab, idx);
}

void ts4_link_table_next_iter_8860B500(Q5sNmo12LkObj *o, u32 unused, u32 idx, Q5sNmo12LkIt *it)
{
    (void)unused;
    it->o = o;
    if (idx != Q5S_NMO12_LINK_NONE)
        it->idx = q5s_nmo12_lk_next(o->tab, idx);
    else
        it->idx = Q5S_NMO12_LINK_NONE;
}

u32 ts4_link_table_chain_len_88610BC8(Q5sNmo12LkObj8 *o, u32 idx)
{
    u32 n = 0;
    u32 cur = idx;
    while (cur != Q5S_NMO12_LINK_NONE) {
        n++;
        cur = q5s_nmo12_lk_next(o->tab, cur);
    }
    return n;
}

u32 ts4_link_table_lo_chain_len_8860A620(Q5sNmo12LkObj *o, Q5sNmo12LkIt *it)
{
    u32 n = 0;
    u32 c;
    for (c = q5s_nmo12_lk_lo(o->tab, it->idx); c != Q5S_NMO12_LINK_NONE; c = q5s_nmo12_lk_next(o->tab, c))
        n++;
    return n;
}

u32 ts4_link_table_child_chain_len_8860A748(Q5sNmo12LkObj *o, Q5sNmo12LkIt *it)
{
    u32 n = 0;
    u32 c;
    for (c = q5s_nmo12_lk_child(o->tab, it->idx); c != Q5S_NMO12_LINK_NONE; c = q5s_nmo12_lk_next(o->tab, c))
        n++;
    return n;
}
