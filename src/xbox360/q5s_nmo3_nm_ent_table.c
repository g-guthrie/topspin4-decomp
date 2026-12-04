/* Swing_DLL.xex 0x8860A2A8: handle-table entry search (same 16-byte entry layout as cx30_core_c.c's Cx30Ent).
 * Walks the child list of entry id (first child in the 27-bit word at +0xc, siblings linked through the top 20 bits
 * of the u64 at +0) and returns the first child whose key (+8) equals *key, or the null id 0xFFFFF.
 * The sibling link is compared as a 64-bit bitfield value (cmpld) before narrowing to u32 (the clrrwi).
 * Route: LTCG (/Oc). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;

/* 16-byte entry: three 20-bit links (MSB-first), two 2-bit flags, key, then a 27-bit link and a 5-bit kind. */
typedef struct Q5sNmo3Ent {
    u64 next : 20;  /* sibling link */
    u64 mid : 20;
    u64 lo : 20;
    u64 fa : 2;
    u64 fb : 2;
    u32 key;        /* +0x8 */
    u32 child : 27; /* +0xc: first child */
    u32 kind : 5;
} Q5sNmo3Ent;
typedef struct Q5sNmo3EntTab { u8 pad0[0x2c]; Q5sNmo3Ent *ents; } Q5sNmo3EntTab;

#define Q5S_NMO3_NULL_ID 0xFFFFF

/* Swing_DLL.xex 0x8860A2A8 */
u32 ts4_ent_find_child_key_8860A2A8(Q5sNmo3EntTab *t, const u32 *key, u32 id)
{
    u32 c = t->ents[id].child;
    while (c != Q5S_NMO3_NULL_ID) {
        u64 v;
        if (t->ents[c].key == *key)
            return c;
        v = t->ents[c].next;
        c = (u32)(v == Q5S_NMO3_NULL_ID ? Q5S_NMO3_NULL_ID : v);
    }
    return c;
}
