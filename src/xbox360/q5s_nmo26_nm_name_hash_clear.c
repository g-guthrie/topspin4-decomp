/* Clear for two string-keyed bucket hash tables (same table header as
 * q5s_nmo22_nm_hash_clear.c, but with the node erase inlined): bump the busy
 * counter, walk every chain, release each node's name string, push the node on
 * the table's free list (+0x00), decrement count and shrink through
 * ts4_hashtable_rehash_* when count drops below n_min (+0x30) and the table is
 * not busy; then free the bucket array, zero count and, when not busy, reset
 * the size via ts4_ratio_counts_reset_881C5AA8(t, fn_881F0388(t, 0), 0).
 *   0x881EF5F8: node {link, name, next}       rehash 0x881EFE08
 *   0x881EFB38: node {name, ..., next @+0x2C}  rehash 0x881EFC90
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_name_hash_clear_881EF5F8=0x881EF5F8 ts4_name_hash_clear_881EFB38=0x881EFB38 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sNmo26HkNodeA { struct Q5sNmo26HkNodeA *link; char *name; struct Q5sNmo26HkNodeA *next; } Q5sNmo26HkNodeA;
typedef struct Q5sNmo26HkNodeB { char *name; char pad4[0x28]; struct Q5sNmo26HkNodeB *next; } Q5sNmo26HkNodeB;
typedef struct Q5sNmo26HkTable {
    void *free_list;
    char pad4[0x10];
    void **buckets;
    u32 count;
    u32 nbuckets;
    char pad20[0xc];
    u32 n_max;
    u32 n_min;
    u32 busy;
} Q5sNmo26HkTable;

extern void ts4_handler_run_node_881992A8(u32 ctx, void *mem);
extern u32 fn_881F0388(Q5sNmo26HkTable *t, u32 n);
extern void ts4_hashtable_rehash_881EFE08(Q5sNmo26HkTable *t, u32 n);
extern void ts4_hashtable_rehash_881EFC90(Q5sNmo26HkTable *t, u32 n);
extern void ts4_ratio_counts_reset_881C5AA8(Q5sNmo26HkTable *t, u32 n, u32 flag);

static __forceinline void q5s_nmo26_hk_free_a(Q5sNmo26HkTable *t, Q5sNmo26HkNodeA *node)
{
    ts4_str_release(node->name);
    node->link = (Q5sNmo26HkNodeA *)t->free_list;
    t->free_list = node;
    t->count = t->count - 1;
    if (t->count < t->n_min && t->busy == 0)
        ts4_hashtable_rehash_881EFE08(t, fn_881F0388(t, t->count));
}

static __forceinline void q5s_nmo26_hk_free_b(Q5sNmo26HkTable *t, Q5sNmo26HkNodeB *node)
{
    ts4_str_release(node->name);
    *(void **)node = t->free_list;
    t->free_list = node;
    t->count = t->count - 1;
    if (t->count < t->n_min && t->busy == 0)
        ts4_hashtable_rehash_881EFC90(t, fn_881F0388(t, t->count));
}

/* 0x881EF5F8 */
void ts4_name_hash_clear_881EF5F8(Q5sNmo26HkTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5sNmo26HkNodeA *cur = (Q5sNmo26HkNodeA *)t->buckets[i];
            while (cur != 0) {
                Q5sNmo26HkNodeA *node = cur;
                cur = cur->next;
                q5s_nmo26_hk_free_a(t, node);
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

/* 0x881EFB38 */
void ts4_name_hash_clear_881EFB38(Q5sNmo26HkTable *t)
{
    t->busy = t->busy + 1;
    if (t->buckets != 0) {
        u32 i;
        for (i = 0; i < t->nbuckets; i++) {
            Q5sNmo26HkNodeB *cur = (Q5sNmo26HkNodeB *)t->buckets[i];
            while (cur != 0) {
                Q5sNmo26HkNodeB *node = cur;
                cur = cur->next;
                q5s_nmo26_hk_free_b(t, node);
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
