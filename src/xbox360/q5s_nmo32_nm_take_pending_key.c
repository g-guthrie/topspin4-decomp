/* Swing_DLL.xex 0x887E6F68: take the pending key (owner->blk+0x220, cleared) or *key, find the 0x34 rel-table
 * entry by key and attach it (flag 1); returns the entry. LTCG: find callee given as flags(/Ob1) context so self
 * stays in r8 across the call. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoPk_Blk { char pad[0x220]; u32 pending; } NmoPk_Blk;
typedef struct NmoPk_Owner { char pad[0xa8]; NmoPk_Blk *blk; } NmoPk_Owner;
typedef struct NmoPk_Ent NmoPk_Ent;
extern NmoPk_Ent *ts4_reltbl_find_e34_by_key_887CE950(NmoPk_Owner *owner, u32 *key);
extern u8 ts4_attach_node_887E69C8(NmoPk_Owner *self, NmoPk_Ent *o, u8 flag);
NmoPk_Ent *ts4_take_pending_key_attach_887E6F68(NmoPk_Owner *self, u32 *key)
{
    u32 *slot = &self->blk->pending;
    u32 *src = key;
    u32 k;
    NmoPk_Ent *e;
    if (*slot)
        src = slot;
    k = *src;
    *slot = 0;
    e = ts4_reltbl_find_e34_by_key_887CE950(self, &k);
    if (e)
        ts4_attach_node_887E69C8(self, e, 1);
    return e;
}
