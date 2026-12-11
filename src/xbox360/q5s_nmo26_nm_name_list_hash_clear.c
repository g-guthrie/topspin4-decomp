/* Clear for a string-keyed bucket hash table whose node holds {name, free
 * list, next}: same shape as q5s_nmo26_nm_name_hash_clear.c, but each node's
 * embedded free list (+0x04) is first handed back through
 * ts4_free_list_release_881E1D70 before the name string is released and the
 * node is pushed on the table's free list.
 *   0x881EF270: node {name, flist, next}  rehash 0x881EFE08
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_name_list_hash_clear_881EF270=0x881EF270 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sNmo26HlNodeC { char *name; void *flist; struct Q5sNmo26HlNodeC *next; } Q5sNmo26HlNodeC;
typedef struct Q5sNmo26HlTable {
    void *free_list;
    char pad4[0x10];
    void **buckets;
    u32 count;
    u32 nbuckets;
    char pad20[0xc];
    u32 n_max;
    u32 n_min;
    u32 busy;
} Q5sNmo26HlTable;

extern void ts4_handler_run_node_881992A8(u32 ctx, void *mem);
extern u32 fn_881F0388(Q5sNmo26HlTable *t, u32 n);
extern void ts4_hashtable_rehash_881EFE08(Q5sNmo26HlTable *t, u32 n);
extern void ts4_ratio_counts_reset_881C5AA8(Q5sNmo26HlTable *t, u32 n, u32 flag);
extern void ts4_free_list_release_881E1D70(void *fl);

static __forceinline void q5s_nmo26_hl_free_c(Q5sNmo26HlTable *t, Q5sNmo26HlNodeC *node)
{
    ts4_free_list_release_881E1D70(&node->flist);
    ts4_str_release(node->name);
    *(void **)node = t->free_list;
    t->free_list = node;
    t->count = t->count - 1;
    if (t->count < t->n_min && t->busy == 0)
        ts4_hashtable_rehash_881EFE08(t, fn_881F0388(t, t->count));
}

void ts4_name_list_hash_clear_881EF270(Q5sNmo26HlTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5sNmo26HlNodeC *cur = (Q5sNmo26HlNodeC *)t->buckets[i];
            while (cur != 0) {
                Q5sNmo26HlNodeC *node = cur;
                cur = cur->next;
                q5s_nmo26_hl_free_c(t, node);
            }
        }
    }
    if (t->buckets != 0) ts4_handler_run_node_881992A8(0, t->buckets);
    t->buckets = 0;
    t->count = 0;
    if (t->busy == 0)
        ts4_ratio_counts_reset_881C5AA8(t, fn_881F0388(t, 0), 0);
    t->busy = t->busy - 1;
}
