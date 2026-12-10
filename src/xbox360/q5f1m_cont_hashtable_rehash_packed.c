/* q5f1m_cont: bucketed hash table rehash, 0x8818F060 (plain route, no flags).
 * Sister of 0x881EFE08 (cx25_core_d.c): same table layout, byte-packed node with the chain at +6 and the hash at +0xA. */
typedef unsigned int u32;
typedef unsigned char u8;
extern void ts4_handler_run_node_881992A8(u32, void *);
extern u32 fn_881F0388(void *ht, u32 n);
extern void ts4_ratio_counts_reset_881C5AA8(void *ht, u32 n, u32 flag);
extern void *ts4_dispatch2_88199068(u32 z, u32 bytes, void *tag);
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5f1mRpTag { u32 a; u32 b; } Q5f1mRpTag;

#pragma pack(push, 1)
typedef struct Q5f1mRpNodeA { u8 pad[6]; struct Q5f1mRpNodeA *chain; u32 val; } Q5f1mRpNodeA;
#pragma pack(pop)
typedef struct Q5f1mRpHTA {
    void *freelist; u32 p4; u32 p8; u32 pc; u32 p10;
    Q5f1mRpNodeA **buckets; u32 count; u32 nbuckets;
    float f20; float f24; float f28; u32 highmark; u32 lowmark; u32 depth;
} Q5f1mRpHTA;

/* 0x8818F060: change the bucket count (0 = pick one from the element count) and relink every node; chain at +6 */
void ts4_hashtable_rehash_8818F060(Q5f1mRpHTA *ht, u32 n)
{
    Q5f1mRpNodeA **nb;
    u32 i;
    Q5f1mRpTag tag;
    float fn;
    u32 bytes;
    u32 low;
    if (n == 0) n = fn_881F0388(ht, ht->count);
    if (n == ht->nbuckets) return;
    if (ht->buckets == 0) {
        ts4_ratio_counts_reset_881C5AA8(ht, n, 0);
        return;
    }
    bytes = n * 4;
    if (n > 0x3fffffffu) bytes = 0xffffffffu;
    tag.a = 1000;
    tag.b = 0;
    nb = (Q5f1mRpNodeA **)ts4_dispatch2_88199068(0, bytes, &tag);
    memset(nb, 0, n << 2);
    for (i = 0; i < ht->nbuckets; i++) {
        Q5f1mRpNodeA *node = ht->buckets[i];
        while (node != 0) {
            Q5f1mRpNodeA *nx = node->chain;
            u32 idx = node->val % n;
            node->chain = nb[idx];
            nb[idx] = node;
            node = nx;
        }
    }
    if (ht->buckets != 0) ts4_handler_run_node_881992A8(0, ht->buckets);
    fn = (float)n;
    low = (u32)(ht->f24 * fn);
    ht->buckets = nb;
    ht->nbuckets = n;
    ht->highmark = (u32)(ht->f28 * fn);
    ht->lowmark = low;
    if (low < 0x11) ht->lowmark = 0;
}
