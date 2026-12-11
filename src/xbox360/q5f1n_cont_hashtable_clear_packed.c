/* q5f1n_cont: bucketed hash table clear, 0x8818ECC0 (plain route, /Oc).
 * Sister of 0x881EEE60 (cw9_hashtable.c): same table layout, byte-packed node with the chain at +6 and no per-node
 * teardown. Every node goes back on the free list, the bucket array is released and the table is re-seeded. */
typedef unsigned int u32;
typedef unsigned char u8;
extern void ts4_handler_run_node_881992A8(u32, void *);
extern u32 fn_881F0388(void *ht, u32 n);
extern void ts4_ratio_counts_reset_881C5AA8(void *ht, u32 n, u32 flag);
extern void ts4_hashtable_rehash_8818F060(void *ht, u32 n);

#pragma pack(push, 1)
typedef struct Q5f1nHcNode { void *link; u8 pad[2]; struct Q5f1nHcNode *chain; u32 val; } Q5f1nHcNode;
#pragma pack(pop)
typedef struct Q5f1nHcTable {
    void *freelist; u32 p4; u32 p8; u32 pc; u32 p10;
    Q5f1nHcNode **buckets; u32 count; u32 nbuckets;
    float f20; float f24; float f28; u32 highmark; u32 lowmark; u32 depth;
} Q5f1nHcTable;

/* 0x8818ECC0: return every node to the free list, free the bucket array, reset the counts */
void fn_8818ECC0(Q5f1nHcTable *ht)
{
    u32 i;
    ht->depth++;
    if (ht->buckets != 0) {
        for (i = 0; i < ht->nbuckets; i++) {
            Q5f1nHcNode *n = ht->buckets[i];
            while (n != 0) {
                Q5f1nHcNode *cur = n;
                n = n->chain;
                cur->link = ht->freelist;
                ht->freelist = cur;
                ht->count--;
                if (ht->count < ht->lowmark && ht->depth == 0)
                    ts4_hashtable_rehash_8818F060(ht, fn_881F0388(ht, ht->count));
            }
        }
    }
    if (ht->buckets != 0) ts4_handler_run_node_881992A8(0, ht->buckets);
    ht->buckets = 0;
    ht->count = 0;
    if (ht->depth == 0) ts4_ratio_counts_reset_881C5AA8(ht, fn_881F0388(ht, 0), 0);
    ht->depth--;
}
