/* nmo13 2026-12-02: last entry of a child chain in the 16-byte link table (Swing_DLL.xex 0x8860A308).
 * Entry layout as in q5s_nmo13_nm_link_table_walk.c: 20-bit next/mid/lo links in the first doubleword
 * (0xFFFFF = none), +8 key, +0xC a 27-bit child link over a 5-bit kind.
 *   0x8860A308: follow the next chain from entry idx's first child and return its last link (none when idx is
 *   none or has no children).
 * Lever: the entry pointer copied through an address-taken local (`*pe = &t->ents[idx];`) puts the child word in
 * the target's register; reading `t->ents[idx].child` directly is 2 off. Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#define __inline inline
#endif
#define Q5S_NMO13_LC_NONE 0xfffff
typedef struct Q5sNmo13LcEnt {
    u64 next : 20; u64 mid : 20; u64 lo : 20; u64 fa : 2; u64 fb : 2;
    u32 key; u32 child : 27; u32 kind : 5;
} Q5sNmo13LcEnt;
typedef struct Q5sNmo13LcTab { u8 pad[0x2c]; Q5sNmo13LcEnt *ents; } Q5sNmo13LcTab;

static __inline u32 q5s_nmo13_lc_next(Q5sNmo13LcTab *t, u32 idx)
{
    Q5sNmo13LcEnt *e = &t->ents[idx];
    return (u32)(e->next != Q5S_NMO13_LC_NONE ? e->next : Q5S_NMO13_LC_NONE);
}

u32 ts4_link_table_last_child_8860A308(Q5sNmo13LcTab *t, u32 idx)
{
    if (idx != Q5S_NMO13_LC_NONE) {
        u32 res = Q5S_NMO13_LC_NONE;
        u32 c;
        Q5sNmo13LcEnt *e;
        Q5sNmo13LcEnt **pe = &e;
        *pe = &t->ents[idx];
        c = e->child;
        while (c != Q5S_NMO13_LC_NONE) {
            res = c;
            c = q5s_nmo13_lc_next(t, c);
        }
        return res;
    }
    return Q5S_NMO13_LC_NONE;
}
