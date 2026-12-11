/* nearmiss: 6 off (nmo9 2026-12-02, LTCG /Oc); blocker: bucket lwzx/stwx operand order (as 881EDBF0) plus a
 * hash/zero register swap (target hash r11, zero r10).
 * Swing_DLL.xex 0x8827A898: same find-or-add template as 881EDBF0 with a 0x10 node (key, val=0, chain, hash);
 * find 8827BA70, rehash 8827BD88. Tried: store order, pointer-to-field (lever N), hash copy into a block local,
 * the 881EDBF0 index variants; all 6 off. */
typedef unsigned int u32;
typedef struct Q5sNmo9HiNode { u32 key; u32 val; u32 chain; u32 hash; } Q5sNmo9HiNode;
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
extern Q5sNmo9HiNode *ts4_strhash_find_8827BA70(Q5sNmo9HiTable *t, const void *key, u32 *bucket, u32 *hash, u32 *extra);
extern void fn_881C5AA8(Q5sNmo9HiTable *t, u32 n, u32 flag);
extern Q5sNmo9HiNode *ts4_node_pool_alloc_8818F1D8(Q5sNmo9HiTable *t);
extern void *fn_8818EB10(void *node, const void *key);
extern u32 fn_881F0388(Q5sNmo9HiTable *t);
extern void fn_8827BD88(Q5sNmo9HiTable *t, u32 n);

void *ts4_htable_find_or_add_8827A898(Q5sNmo9HiTable *t, const void *key)
{
    struct { u32 hash; u32 bucket; u32 extra; } o;
    Q5sNmo9HiNode *n = ts4_strhash_find_8827BA70(t, key, &o.bucket, &o.hash, &o.extra);
    if (n == 0) {
        u32 off;
        if (t->buckets == 0)
            fn_881C5AA8(t, t->pad1c, 1);
        n = ts4_node_pool_alloc_8818F1D8(t);
        if (n != 0) {
            fn_8818EB10(n, key);
            n->val = 0;
            n->hash = o.hash;
        }
        off = o.bucket * 4;
        t->count = t->count + 1;
        n->chain = *(u32 *)(off + (char *)t->buckets);
        *(Q5sNmo9HiNode **)((char *)t->buckets + off) = n;
        if (t->count > t->f2c && t->f34 == 0)
            fn_8827BD88(t, fn_881F0388(t));
    }
    return (char *)n + 4;
}
