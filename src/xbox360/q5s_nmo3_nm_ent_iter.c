/* Swing_DLL.xex 0x8860A7A8: handle-table iterator step: out = { owner, child of it->id whose key equals *key }.
 * The search helper 0x8860A2A8 (q5s_nmo3_nm_ent_table.c) stays an out-of-line call; LTCG keeps `out` in r6 across
 * it because the callee leaves r6 alone. Route: LTCG (/Oc), context flags(/Ob0):q5s_nmo3_nm_ent_table.c. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo3EntIterTab Q5sNmo3EntIterTab;
typedef struct Q5sNmo3EntOwner { u8 pad[4]; Q5sNmo3EntIterTab *t; } Q5sNmo3EntOwner;
typedef struct Q5sNmo3EntIter { Q5sNmo3EntOwner *o; u32 id; } Q5sNmo3EntIter;

extern u32 ts4_ent_find_child_key_8860A2A8(Q5sNmo3EntIterTab *t, const u32 *key, u32 id);

/* Swing_DLL.xex 0x8860A7A8 */
void ts4_ent_iter_find_child_8860A7A8(Q5sNmo3EntOwner *o, const Q5sNmo3EntIter *it, const u32 *key,
                                      Q5sNmo3EntIter *out)
{
    out->o = o;
    out->id = ts4_ent_find_child_key_8860A2A8(o->t, key, it->id);
}
