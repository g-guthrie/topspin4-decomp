/* 0x881FBB40: clear a bucketed hash table (node link at +0x08); sister of 0x88199F00
 * (q5s_nmo22_nm_hash_clear.c) with the node release ts4_if_call_seq_u32_off4_881FBD90. */
typedef unsigned int u32;
typedef struct Q5f1jHcNode { char pad0[0x8]; struct Q5f1jHcNode *next; } Q5f1jHcNode;
typedef struct Q5f1jHcTable {
    char pad0[0x14];
    Q5f1jHcNode **buckets;
    u32 count;
    u32 nbuckets;
    char pad20[4];
    float ratio_a;
    float ratio_b;
    u32 n_b;
    u32 n_a;
    u32 busy;
} Q5f1jHcTable;
extern void ts4_handler_run_node_881992A8(u32 ctx, void *mem);
extern void ts4_if_call_seq_u32_off4_881FBD90(Q5f1jHcTable *t, Q5f1jHcNode *node);
extern u32 fn_881F0388(Q5f1jHcTable *t, u32 flag);
static __inline void q5f1j_hc_resize(Q5f1jHcTable *t, u32 n)
{
    float f;
    t->nbuckets = n;
    f = (float)t->nbuckets;
    t->n_b = (u32)(t->ratio_b * f);
    t->n_a = (u32)(t->ratio_a * f);
    if (t->n_a < 17) t->n_a = 0;
}
void ts4_clear_bucket_table_881FBB40(Q5f1jHcTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5f1jHcNode *cur = t->buckets[i];
            while (cur != 0) {
                Q5f1jHcNode *node = cur;
                cur = cur->next;
                ts4_if_call_seq_u32_off4_881FBD90(t, node);
            }
        }
    }
    if (t->buckets != 0) ts4_handler_run_node_881992A8(0, t->buckets);
    t->buckets = 0;
    t->count = 0;
    {
        u32 busy = t->busy;
        if (busy == 0) q5f1j_hc_resize(t, fn_881F0388(t, 0));
        t->busy = busy - 1;
    }
}
