/* 0x88199F00: clear a bucketed hash table (node link at +0x08). Bumps the busy counter, releases every
 * chained node through ts4_if_call_seq_u32_off0_881F02C8, frees the bucket array, clears count and, when
 * the table is not otherwise busy, resizes to the prime from fn_881F0388(t, 0) (ts4_ratio_counts_reset_881C5AA8 with flag 0,
 * inlined: bucket count, then the two ratio-derived counts as ts4_ratio_counts_update_881C5BD8).
 * Route: LTCG, /Oc. The busy word is read once into a local before the resize and decremented from
 * that copy (the target keeps it in r30 across the call and duplicates the decrement per exit). */
typedef unsigned int u32;
typedef struct Q5sNmo22HcNode { char pad0[0x8]; struct Q5sNmo22HcNode *next; } Q5sNmo22HcNode;
typedef struct Q5sNmo22HcTable {
    char pad0[0x14];
    Q5sNmo22HcNode **buckets;
    u32 count;
    u32 nbuckets;
    char pad20[4];
    float ratio_a;
    float ratio_b;
    u32 n_b;
    u32 n_a;
    u32 busy;
} Q5sNmo22HcTable;
extern void ts4_handler_run_node_881992A8(u32 ctx, void *mem);
extern void ts4_if_call_seq_u32_off0_881F02C8(Q5sNmo22HcTable *t, Q5sNmo22HcNode *node);
extern u32 fn_881F0388(Q5sNmo22HcTable *t, u32 flag);
static __inline void q5s_nmo22_hc_resize(Q5sNmo22HcTable *t, u32 n)
{
    float f;
    t->nbuckets = n;
    f = (float)t->nbuckets;
    t->n_b = (u32)(t->ratio_b * f);
    t->n_a = (u32)(t->ratio_a * f);
    if (t->n_a < 17) t->n_a = 0;
}
void ts4_clear_bucket_table_88199F00(Q5sNmo22HcTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5sNmo22HcNode *cur = t->buckets[i];
            while (cur != 0) {
                Q5sNmo22HcNode *node = cur;
                cur = cur->next;
                ts4_if_call_seq_u32_off0_881F02C8(t, node);
            }
        }
    }
    if (t->buckets != 0) ts4_handler_run_node_881992A8(0, t->buckets);
    t->buckets = 0;
    t->count = 0;
    {
        u32 busy = t->busy;
        if (busy == 0) q5s_nmo22_hc_resize(t, fn_881F0388(t, 0));
        t->busy = busy - 1;
    }
}
