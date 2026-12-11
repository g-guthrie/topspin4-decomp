/* Chained string hash table (layout as dg1_string_table_find.c, node kind D: next +0x8, hash +0xC)
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

typedef struct Ts4StrNodeD {
    const char *name;
    u32 pad_04;
    struct Ts4StrNodeD *next;                    /* +0x8 */
    u32 hash;                                    /* +0xC */
} Ts4StrNodeD;

typedef struct Ts4StrTable {
    u32 pad00[5];
    Ts4StrNodeD **buckets;                       /* +0x14 */
    u32 pad18;
    u32 bucket_count;                            /* +0x1C */
} Ts4StrTable;

extern Ts4StrNodeD *ts4_string_table_find_881FBA58(Ts4StrTable *t, const char **key_ptr, u32 *bucket_out,
                                                   u32 *hash_out, Ts4StrNodeD **prev_out);
extern void ts4_if_call_seq_fn_881FBE68_881EFF80(Ts4StrTable *t, Ts4StrNodeD *n);   /* free node */

/* 0x881EDF80: unlink and free the entry for *key_ptr; returns 1 if it existed. */
int ts4_string_table_erase_881EDF80(Ts4StrTable *t, const char **key_ptr)
{
    u32 bucket;
    u32 hash;
    Ts4StrNodeD *prev = 0;
    Ts4StrNodeD *n = ts4_string_table_find_881FBA58(t, key_ptr, &bucket, &hash, &prev);
    if (n == 0)
        return 0;
    if (prev == 0)
        t->buckets[n->hash % t->bucket_count] = n->next;
    else
        prev->next = n->next;
    ts4_if_call_seq_fn_881FBE68_881EFF80(t, n);
    return 1;
}
