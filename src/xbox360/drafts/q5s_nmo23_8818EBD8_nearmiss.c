/* nearmiss: 2 off (LTCG /Oc); nmo23 2026-12-03. 0x8818EBD8: string-key hash find-or-insert (ts4_hash_find_8818EEA0,
 * grow via fn_881C5AA8 when no buckets, node from ts4_node_pool_alloc_8818F1D8, rehash fn_8818F060 past the limit),
 * stores the u16 id at +4 on both paths.
 * Residue: lwzx/stwx operand order (target index-first `lwzx r6,r8,r9` / `stwx r30,r8,r5`, ours base-first)
 * whenever the shifted bucket is CSE'd; plain t->buckets[o.bucket] gives index-first but reloads o.bucket for
 * the store. Tried: byte offset local (both orders), integer-base `(char*)(b<<2)+(u32)base`, address-taken
 * bucket/buckets copies, lever BG pointer copy, C++ member link helper, inline helper with index param,
 * __restrict node/table, volatile next store / bucket, non-LTCG fn_check. Work dir work/q5/tmp_nm/nmo23/hf.
 * check: work/q5/tmp_nm/nmo23/chk.sh <this> fn_8818EBD8=0x8818EBD8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned short u16;
#pragma pack(push, 1)
typedef struct Q5sNmo23HfNode { const char *key; u16 id; struct Q5sNmo23HfNode *next; u32 hash; } Q5sNmo23HfNode;
#pragma pack(pop)
typedef struct Q5sNmo23HfTab { char pad[0x14]; Q5sNmo23HfNode **buckets; u32 count; u32 nbuckets; u32 f20; char pad24[8]; u32 limit; u32 f30; u32 locked; } Q5sNmo23HfTab;
extern Q5sNmo23HfNode *ts4_hash_find_8818EEA0(Q5sNmo23HfTab *self, const char **keyp, u32 *bucket_out, u32 *hash_out, Q5sNmo23HfNode **prev_out);
extern void fn_881C5AA8(Q5sNmo23HfTab *t, u32 n, int flag);
extern Q5sNmo23HfNode *ts4_node_pool_alloc_8818F1D8(Q5sNmo23HfTab *t);
extern u32 fn_881F0388(Q5sNmo23HfTab *t);
extern void fn_8818F060(Q5sNmo23HfTab *t, u32 n);
Q5sNmo23HfNode *fn_8818EBD8(Q5sNmo23HfTab *t, const char **key, u16 id)
{
    struct { u32 hash; u32 bucket; Q5sNmo23HfNode *prev; } o;
    Q5sNmo23HfNode *n = ts4_hash_find_8818EEA0(t, key, &o.bucket, &o.hash, &o.prev);
    if (n == 0) {
        u32 off;
        if (t->buckets == 0)
            fn_881C5AA8(t, t->nbuckets, 1);
        n = ts4_node_pool_alloc_8818F1D8(t);
        if (n != 0) {
            const char *k = *key; u32 h = o.hash;
            n->key = k;
            n->hash = h;
        }
        off = o.bucket * 4;
        t->count = t->count + 1;
        n->next = *(Q5sNmo23HfNode **)(off + (char *)t->buckets);
        *(Q5sNmo23HfNode **)((char *)t->buckets + off) = n;
        if (t->count > t->limit && t->locked == 0)
            fn_8818F060(t, fn_881F0388(t));
    }
    n->id = id;
    return n;
}
