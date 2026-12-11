/* Swing_DLL.xex 0x888E3C90: find the entry (0x44 bytes, vector at +0x2C) whose id (+0x34) equals the id argument. Look
 * its player (+0x0C) up in the global hash table (hash 0x00DEEEF6, key {0, player, 1}, null handle) and, when
 * the record's code (+0xEC) is flagged in the GameDB player list (ts4_glue_player_list_flag_8884C028),
 * return the entry's +0x40; otherwise 0.
 * Codegen note: the vector is read through size()/at() inlines taking &self->v, with size() in the loop
 * condition: that gives the begin-first load order and the reload of begin inside the loop. Direct
 * (end - begin) with a hoisted count loads end first and keeps begin in a register (49 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "ga3_types.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2gPlKey { u32 kind; u32 value; u32 count; } Q5f2gPlKey;
typedef struct Q5f2gPlHandle { u32 node; u32 offset; u32 extra; } Q5f2gPlHandle;
typedef struct Q5f2gPlRec { char pad[0xec]; u32 code; } Q5f2gPlRec;
typedef struct Q5f2gPlTable Q5f2gPlTable;
typedef struct Q5f2gPlEntry { char p0[0xc]; u32 player; char p10[0x24]; int id; char p38[8]; u32 result; } Q5f2gPlEntry;
typedef struct Q5f2gPlVec { Q5f2gPlEntry *begin; Q5f2gPlEntry *end; } Q5f2gPlVec;
typedef struct Q5f2gPlOwner { char pad[0x2c]; Q5f2gPlVec v; } Q5f2gPlOwner;
static __forceinline int q5f2g_pl_vec_size(Q5f2gPlVec *v) { return (int)(v->end - v->begin); }
static __forceinline Q5f2gPlEntry *q5f2g_pl_vec_at(Q5f2gPlVec *v, int i) { return &v->begin[i]; }
extern Q5f2gPlTable *lbl_88D458F0;
extern Q5f2gPlRec *ts4_hash_find_arg_88180F08(Q5f2gPlTable *table, struct Ga3Id hash, Q5f2gPlKey *key, Q5f2gPlHandle handle);
extern u8 ts4_glue_player_list_flag_8884C028(const u32 *code);
u32 ts4_pub_entry_result_if_listed_888E3C90(Q5f2gPlOwner *self, int id);

/* Inline copy of ts4_hash_find_00deeef6_88848B50 (q5h1_hash_find.c): key {0, v, 1}, null handle. */
static __forceinline Q5f2gPlRec *q5f2g_pl_find_player(u32 v)
{
    Q5f2gPlKey key;
    Q5f2gPlHandle none;
    struct Ga3Id hash;
    key.value = v;
    key.kind = 0;
    key.count = 1;
    none.node = 0;
    none.offset = 0xFFFFF;
    none.extra = 0;
    hash.value = 0x00DEEEF6u;
    return ts4_hash_find_arg_88180F08(lbl_88D458F0, hash, &key, none);
}
u32 ts4_pub_entry_result_if_listed_888E3C90(Q5f2gPlOwner *self, int id)
{
    u32 result = 0;
    int i;
    for (i = 0; i < q5f2g_pl_vec_size(&self->v); i++) {
        Q5f2gPlEntry *e = q5f2g_pl_vec_at(&self->v, i);
        if (id == e->id) {
            u32 code = q5f2g_pl_find_player(e->player)->code;
            if (ts4_glue_player_list_flag_8884C028(&code))
                result = e->result;
            break;
        }
    }
    return result;
}
