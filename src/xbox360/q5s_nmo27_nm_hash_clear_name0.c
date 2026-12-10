/* 0x881C5950: clear for a string-keyed bucket hash table whose node is
 * {name, ?, next @+8}: bump the busy counter, walk every chain, release each
 * node's name, push the node on the free list (+0x00), decrement count and
 * shrink through ts4_hashtable_rehash_881EFE08 when count drops below n_min
 * and the table is not busy; then free the bucket array, zero count and, when
 * not busy, reset the size via ts4_ratio_counts_reset_881C5AA8(t, fn_881F0388(t, 0), 0).
 * Route: ltcg, /Oc. Same shape as q5s_nmo26_nm_name_hash_clear.c (node layout
 * differs). Name stays fn_: fam4_refstr_000.c and fam4_v_000.c call it. */
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_hc_u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sNmo27HcNodeA { char *name; q5s_nmo27_hc_u32 pad; struct Q5sNmo27HcNodeA *next; } Q5sNmo27HcNodeA;
typedef struct Q5sNmo27HcNodeB { char *name; char pad4[0x28]; struct Q5sNmo27HcNodeB *next; } Q5sNmo27HcNodeB;
typedef struct Q5sNmo27HcTable {
    void *free_list;
    char pad4[0x10];
    void **buckets;
    q5s_nmo27_hc_u32 count;
    q5s_nmo27_hc_u32 nbuckets;
    char pad20[0xc];
    q5s_nmo27_hc_u32 n_max;
    q5s_nmo27_hc_u32 n_min;
    q5s_nmo27_hc_u32 busy;
} Q5sNmo27HcTable;

extern void ts4_handler_run_node_881992A8(q5s_nmo27_hc_u32 ctx, void *mem);
extern q5s_nmo27_hc_u32 fn_881F0388(Q5sNmo27HcTable *t, q5s_nmo27_hc_u32 n);
extern void ts4_hashtable_rehash_881EFE08(Q5sNmo27HcTable *t, q5s_nmo27_hc_u32 n);
extern void ts4_ratio_counts_reset_881C5AA8(Q5sNmo27HcTable *t, q5s_nmo27_hc_u32 n, q5s_nmo27_hc_u32 flag);

static __forceinline void q5s_nmo27_hc_free_a(Q5sNmo27HcTable *t, Q5sNmo27HcNodeA *node)
{
    ts4_str_release(node->name);
    *(void **)node = t->free_list;
    t->free_list = node;
    t->count = t->count - 1;
    if (t->count < t->n_min && t->busy == 0)
        ts4_hashtable_rehash_881EFE08(t, fn_881F0388(t, t->count));
}

/* 0x881C5950 */
void fn_881C5950(Q5sNmo27HcTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        q5s_nmo27_hc_u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5sNmo27HcNodeA *cur = (Q5sNmo27HcNodeA *)t->buckets[i];
            while (cur != 0) {
                Q5sNmo27HcNodeA *node = cur;
                cur = cur->next;
                q5s_nmo27_hc_free_a(t, node);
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

