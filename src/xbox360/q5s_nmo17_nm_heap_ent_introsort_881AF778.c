/* 0x881AF778 introsort loop (the STLport __introsort_loop shape) over 0x18-byte entries, "greater" on the signed
 * key at +8: while more than 16 entries remain, falls back to ts4_heap_ent_partial_sort_881B0558 when the depth
 * budget is spent, else partitions around the median-of-three (copied by value) with the out-of-line unguarded
 * partition ts4_heap_ent_partition_881AFF28, recurses on the right part and loops on the left. Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo17HeapEnt {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
    u32 c, d; /* +0x0C */
    u8 e;     /* +0x14 */
} Q5sNmo17HeapEnt;
typedef struct Q5sNmo17HeapEntPred { u8 unused; } Q5sNmo17HeapEntPred;
void ts4_heap_ent_partial_sort_881B0558(Q5sNmo17HeapEnt *first, Q5sNmo17HeapEnt *mid, Q5sNmo17HeapEnt *last,
                                        Q5sNmo17HeapEntPred pred);
Q5sNmo17HeapEnt *ts4_heap_ent_partition_881AFF28(Q5sNmo17HeapEnt *first, Q5sNmo17HeapEnt *last, Q5sNmo17HeapEnt pivot);
static __inline const Q5sNmo17HeapEnt *q5s_nmo17_heap_ent_median(const Q5sNmo17HeapEnt *a, const Q5sNmo17HeapEnt *b,
                                                                  const Q5sNmo17HeapEnt *c)
{
    if (a->key > b->key) {
        if (b->key > c->key) return b;
        else if (a->key > c->key) return c;
        else return a;
    } else if (a->key > c->key) return a;
    else if (b->key > c->key) return c;
    else return b;
}
void ts4_heap_ent_introsort_loop_881AF778(Q5sNmo17HeapEnt *first, Q5sNmo17HeapEnt *last, Q5sNmo17HeapEnt *unused,
                                          int depth, Q5sNmo17HeapEntPred pred)
{
    (void)unused;
    while (last - first > 16) {
        Q5sNmo17HeapEnt *cut;
        if (depth == 0) {
            ts4_heap_ent_partial_sort_881B0558(first, last, last, pred);
            return;
        }
        --depth;
        cut = ts4_heap_ent_partition_881AFF28(first, last, *q5s_nmo17_heap_ent_median(first, first + (last - first) / 2, last - 1));
        ts4_heap_ent_introsort_loop_881AF778(cut, last, 0, depth, pred);
        last = cut;
    }
}
