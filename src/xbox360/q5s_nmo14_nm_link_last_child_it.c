/* nmo14 2026-12-02: link-table iterator at the last child of an entry (Swing_DLL.xex 0x88610340), vtable
 * lbl_880F7A28 slot 5, next to the iterator builders in q5s_nmo13_nm_link_table_walk.c.
 *   0x88610340: out = {owner, last child link of it->idx}; the owner is the source object itself.
 * LTCG keeps out in r5 across the call because ts4_link_table_last_child_8860A308 never touches it: that source
 * is context with flags(/Ob0). Route: LTCG /Oc. */
typedef unsigned int u32;
typedef struct Q5sNmo14LcTab Q5sNmo14LcTab;
typedef struct Q5sNmo14LcObj { u32 f0; Q5sNmo14LcTab *t; } Q5sNmo14LcObj;
typedef struct Q5sNmo14LcIt { void *o; u32 idx; } Q5sNmo14LcIt;
typedef struct Q5sNmo14LcOut { Q5sNmo14LcObj *o; u32 idx; } Q5sNmo14LcOut;
extern u32 ts4_link_table_last_child_8860A308(Q5sNmo14LcTab *t, u32 idx);

void ts4_link_table_last_child_iter_88610340(Q5sNmo14LcObj *o, Q5sNmo14LcIt *it, Q5sNmo14LcOut *out)
{
    out->o = o;
    out->idx = ts4_link_table_last_child_8860A308(o->t, it->idx);
}
