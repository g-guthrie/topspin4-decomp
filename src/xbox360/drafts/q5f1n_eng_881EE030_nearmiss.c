/* nearmiss: 2 off (perm not run: operand-order class); LTCG /Oc:
 * python3 tools/fn_check_ltcg.py <this> fn_881EE030=0x881EE030 --flags /Oc --auto-context
 * (the context must hold ts4_string_table_find_881FBA58, src/xbox360/dg1_string_table_find.c: with its body visible
 * the compiler knows the three out words are not captured, so o.hash / o.bucket are read late, in place, and are not
 * re-read after the node stores - exactly the target. The plain route needs named copies for that.)
 * Blocker: bucket `lwzx r6,r8,r9` / `stwx r30,r8,r5` are (index, base) in the target, (base, index) here. Same open
 * class as drafts/q5f1l_eng_intern_insert_881DAE78_nearmiss.cpp. Facts:
 *  - the out-of-line inserts of the same table (0x881EEBB0, 0x88190490; idx is a real parameter) have the target
 *    order, the matched sister 0x881EE128 (cw8_core_c.c, `off` local) has ours;
 *  - plain route, index read in place (`t->buckets[o.bucket]` or `*idx` in a pointer-parameter helper) gives the
 *    target order but re-reads the index after the n->chain store; any named copy (local, inline by-value
 *    parameter, block local, first-assigned local) gives ours;
 *  - LTCG: in-place, by-value insert helper, pointer helper, link helper all give the same 2 off; 1-8 pad locals in
 *    the caller or in the helper, five spellings of the indexed access: no change; a cross-module insert is not
 *    inlined; __restrict on n also drops the bucket-array reload (18 off). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5f1nHsSvc;
typedef struct Q5f1nHsSvcVt { void *s[4]; char *(*get_block)(struct Q5f1nHsSvc *); } Q5f1nHsSvcVt;
typedef struct Q5f1nHsSvc { const Q5f1nHsSvcVt *vt; } Q5f1nHsSvc;
extern Q5f1nHsSvc *fn_881519D0(void);

typedef struct Q5f1nHsNode { u32 key; char *text; struct Q5f1nHsNode *chain; u32 hash; } Q5f1nHsNode;
typedef struct Q5f1nHsTable {
    u8 pad0[0x14];
    Q5f1nHsNode **buckets;
    u32 count;
    u32 nbuckets;
    u32 pad20[3];
    u32 highmark;
    u32 lowmark;
    u32 depth;
} Q5f1nHsTable;
extern Q5f1nHsNode *ts4_string_table_find_881FBA58(void *table, void *key, u32 *c, u32 *b, u32 *a);
extern void ts4_ratio_counts_reset_881C5AA8(Q5f1nHsTable *t, u32 n, u32 flag);
extern Q5f1nHsNode *ts4_node_pool_alloc_8818F1D8(Q5f1nHsTable *t);
extern void *fn_8818EB10(void *node, const void *key);
extern u32 fn_881F0388(Q5f1nHsTable *t);
extern void ts4_hashtable_rehash_881EFE08(Q5f1nHsTable *t, u32 n);

void *fn_881EE030(Q5f1nHsTable *t, const void *key)
{
    struct { u32 hash; u32 bucket; u32 extra; } o;
    Q5f1nHsNode *n = ts4_string_table_find_881FBA58(t, (void *)key, &o.bucket, &o.hash, &o.extra);
    if (n == 0) {
        if (t->buckets == 0)
            ts4_ratio_counts_reset_881C5AA8(t, t->nbuckets, 1);
        n = ts4_node_pool_alloc_8818F1D8(t);
        if (n != 0) {
            Q5f1nHsSvc *s;
            fn_8818EB10(n, key);
            s = fn_881519D0();
            n->text = s->vt->get_block(s) + 0x10;
            n->hash = o.hash;
        }
        t->count++;
        n->chain = t->buckets[o.bucket];
        t->buckets[o.bucket] = n;
        if (t->count > t->highmark && t->depth == 0)
            ts4_hashtable_rehash_881EFE08(t, fn_881F0388(t));
    }
    return (char *)n + 4;
}
