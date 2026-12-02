/* nmo13 2026-12-02: link-table entry kind test (Swing_DLL.xex 0x88611440).
 * 16-byte entries as in q5s_nmo13_nm_link_table_walk.c: +0xC holds a 27-bit child link over a 5-bit kind.
 *   0x88611440: true when entry idx has kind 1, 2, 3, 4 or 8 (the container kinds); the second argument is unused.
 * Lever: the entry pointer copied through an address-taken local (`*pe = &t->ents[idx];`) gives the target's
 * index-first add. Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 u64;
#else
typedef unsigned long long u64;
#endif
typedef struct Q5sNmo13KdEnt { u64 h; u32 key; u32 child : 27; u32 kind : 5; } Q5sNmo13KdEnt;
typedef struct Q5sNmo13KdTab { u8 pad[0x2c]; Q5sNmo13KdEnt *ents; } Q5sNmo13KdTab;
typedef struct Q5sNmo13KdObj { u32 f0; Q5sNmo13KdTab *t; } Q5sNmo13KdObj;

u8 ts4_link_entry_kind_is_container_88611440(Q5sNmo13KdObj *o, u32 unused, u32 idx)
{
    Q5sNmo13KdEnt *e;
    Q5sNmo13KdEnt **pe = &e;
    (void)unused;
    *pe = &o->t->ents[idx];
    {
        int k = e->kind;
        return k == 1 || k == 2 || k == 3 || k == 4 || k == 8;
    }
}
