/* nmo13 2026-12-02: link-table iterator at an entry's mid link (Swing_DLL.xex 0x8860B540).
 * 16-byte entries as in q5s_nmo13_nm_link_table_walk.c (20-bit links in the first doubleword, 0xFFFFF = none).
 *   0x8860B540: returns {owner, idx, 0} by value; owner is the table's sub-object at +0x60 and idx the mid link of
 *   entry idx, or {0, none, 0} when the source has no table or idx is none. The third argument is unused.
 * Levers: the by-value return keeps the hidden result from aliasing the source, so the table pointer loads before
 * the stores and is reused as the `clrrwi` copy; the ents pointer and the entry pointer both copied through address-taken
 * locals give the index-first ldx (either alone leaves the operands swapped). Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#endif
#define Q5S_NMO13_IM_NONE 0xfffff
typedef struct Q5sNmo13ImHdr { u64 next : 20; u64 mid : 20; u64 lo : 20; u64 fa : 2; u64 fb : 2; } Q5sNmo13ImHdr;
typedef struct Q5sNmo13ImEnt { Q5sNmo13ImHdr h; u32 key; u32 w; } Q5sNmo13ImEnt;
typedef struct Q5sNmo13ImTab { u8 pad[0x2c]; Q5sNmo13ImEnt *ents; u8 pad30[0x30]; u8 sub[4]; } Q5sNmo13ImTab;
typedef struct Q5sNmo13ImSrc { u32 f0; Q5sNmo13ImTab *t; } Q5sNmo13ImSrc;
typedef struct Q5sNmo13ImIt { void *o; u32 idx; u32 f8; } Q5sNmo13ImIt;

Q5sNmo13ImIt ts4_link_table_iter_mid_8860B540(Q5sNmo13ImSrc *src, u32 unused, u32 idx)
{
    Q5sNmo13ImIt r;
    (void)unused;
    r.o = 0;
    r.f8 = 0;
    r.idx = Q5S_NMO13_IM_NONE;
    if (src->t != 0 && idx != Q5S_NMO13_IM_NONE) {
        Q5sNmo13ImEnt *ents;
        Q5sNmo13ImEnt **pq = &ents;
        Q5sNmo13ImEnt *e;
        Q5sNmo13ImEnt **pe = &e;
        r.o = src->t->sub;
        *pq = src->t->ents;
        *pe = &ents[idx];
        r.idx = (u32)e->h.mid;
    }
    return r;
}
