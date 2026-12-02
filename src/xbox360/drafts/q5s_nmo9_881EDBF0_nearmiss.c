/* nearmiss: 2 off (nmo9 2026-12-02, LTCG /Oc); blocker: operand order of the bucket lwzx/stwx.
 * Swing_DLL.xex 0x881EDBF0 (0xE8): string-keyed hash find-or-add (node 0x40: key copy via fn_8818EB10, f20/f30 zeroed,
 * hash at +0x3C, chain at +0x38); bump count and rehash (881EF828) when count > f2c and f34 == 0. Returns node+4.
 * Target `lwzx r6,r8,r9` / `stwx r30,r8,r5` (index register first); ours `lwzx r6,r9,r8` / `stwx r30,r5,r8`.
 * The hash/zero-store order was fixed by copying o.hash into a block local before the zero stores.
 * Tried (all 2 off): buckets[off], off[buckets], *(off+buckets), integer adds, (b<<2)+bk, inline accessor, slot
 * pointer, address-taken copy of off, one-word struct index, bk[1] array, signed index, separate locals vs struct,
 * declaration orders, C++ member form (lever K), __restrict n (worse), placement-new ctor (worse), /O1 and /Os (19).
 * The direct `t->buckets[o.bucket]` gives the index-first operand order but reloads o.bucket after the store (24). */
typedef unsigned int u32;
typedef struct Q5sNmo9HiNode { u32 key; u32 pad4[7]; u32 f20; u32 pad24[3]; u32 f30; u32 pad34; u32 chain; u32 hash; } Q5sNmo9HiNode;
typedef struct Q5sNmo9HiTable {
    unsigned char pad0[0x14];
    Q5sNmo9HiNode **buckets;
    u32 count;
    u32 pad1c;
    u32 pad20[3];
    u32 f2c;
    u32 pad30;
    u32 f34;
} Q5sNmo9HiTable;
extern Q5sNmo9HiNode *ts4_string_table_find_881EEC90(Q5sNmo9HiTable *t, const void *key, u32 *bucket, u32 *hash, u32 *extra);
extern void fn_881C5AA8(Q5sNmo9HiTable *t, u32 n, u32 flag);
extern Q5sNmo9HiNode *ts4_node_pool_alloc_8818F1D8(Q5sNmo9HiTable *t);
extern void *fn_8818EB10(void *node, const void *key);
extern u32 fn_881F0388(Q5sNmo9HiTable *t);
extern void ts4_hashtable_rehash_881EF828(Q5sNmo9HiTable *t, u32 n);

void *ts4_htable_find_or_add_881EDBF0(Q5sNmo9HiTable *t, const void *key)
{
    struct { u32 hash; u32 bucket; u32 extra; } o;
    Q5sNmo9HiNode *n = ts4_string_table_find_881EEC90(t, key, &o.bucket, &o.hash, &o.extra);
    if (n == 0) {
        u32 off;
        if (t->buckets == 0)
            fn_881C5AA8(t, t->pad1c, 1);
        n = ts4_node_pool_alloc_8818F1D8(t);
        if (n != 0) {
            u32 h;
            fn_8818EB10(n, key);
            h = o.hash;
            n->f20 = 0;
            n->f30 = 0;
            n->hash = h;
        }
        off = o.bucket * 4;
        t->count = t->count + 1;
        n->chain = *(u32 *)(off + (char *)t->buckets);
        *(Q5sNmo9HiNode **)((char *)t->buckets + off) = n;
        if (t->count > t->f2c && t->f34 == 0)
            ts4_hashtable_rehash_881EF828(t, fn_881F0388(t));
    }
    return (char *)n + 4;
}
