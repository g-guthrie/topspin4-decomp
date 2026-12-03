/* q5s nmo23: 0x8818EA28: look up a string key in the owner's hash table (owner+0x14) with the thread slot
 * word swapped in (ts4_thread_slot_word_exchange_88198CE0, restored on both paths); returns the node's u16
 * id, or -1 when the key is absent. Route: LTCG, /Oc. The table address is held in a named local so it is
 * formed after the out-parameter addresses (addi r3 scheduling). Kept under its fn_ name (cw5_core_c.c and
 * fk_001.c call it by that name). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Q5sNmo23HlNode { u32 key; u16 id; } Q5sNmo23HlNode;
typedef struct Q5sNmo23HlOwner { char pad[0x14]; char table[1]; } Q5sNmo23HlOwner;
typedef struct Q5sNmo23HlObj { Q5sNmo23HlOwner *owner; u32 slot; } Q5sNmo23HlObj;
extern u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
extern Q5sNmo23HlNode *ts4_hash_find_8818EEA0(void *self, const char **keyp, u32 *bucket_out, u32 *hash_out,
                                              Q5sNmo23HlNode **prev_out);

int fn_8818EA28(Q5sNmo23HlObj *self, const char **key)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0(self->slot);
    void *tab = self->owner->table;
    const char *k = *key;
    Q5sNmo23HlNode *prev;
    u32 hash, bucket;
    Q5sNmo23HlNode *n = ts4_hash_find_8818EEA0(tab, &k, &bucket, &hash, &prev);
    if (n) {
        u16 v = n->id;
        ts4_thread_slot_word_exchange_88198CE0(old);
        return v;
    }
    ts4_thread_slot_word_exchange_88198CE0(old);
    return -1;
}
