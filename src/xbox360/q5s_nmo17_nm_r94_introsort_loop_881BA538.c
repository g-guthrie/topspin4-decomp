/* 0x881BA538 introsort loop (the VC9 std::_Sort shape) over the 0x94-byte records of
 * ts4_sort_partition_rec94_881BA8F0: while more than 16 records remain, falls back to fn_881BAB78 (partial sort /
 * heap sort) when the depth budget is spent, else copies the median-of-three (ts4_key3_median_881BA7F0, declared
 * here with the by-value predicate the caller leaves in r6) into a stack pivot, partitions, recurses on the right part
 * and loops on the left. The pivot copy reads the five tail words into locals and stores k2 first (the target's
 * load/store grouping); a helper copy interleaves them. Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo17R94Key { u32 k0, k1, k2; } Q5sNmo17R94Key;
typedef struct Q5sNmo17R94 { char name[0x80]; u32 a, b; Q5sNmo17R94Key key; } Q5sNmo17R94;
typedef struct Q5sNmo17R94Pred { u8 unused; } Q5sNmo17R94Pred;
const Q5sNmo17R94 *ts4_key3_median_881BA7F0(const Q5sNmo17R94 *a, const Q5sNmo17R94 *b, const Q5sNmo17R94 *c, Q5sNmo17R94Pred pred);
Q5sNmo17R94 *ts4_sort_partition_rec94_881BA8F0(Q5sNmo17R94 *first, Q5sNmo17R94 *last, const Q5sNmo17R94 *pivot);
void fn_881BAB78(Q5sNmo17R94 *first, Q5sNmo17R94 *mid, Q5sNmo17R94 *last, Q5sNmo17R94Pred pred);
void ts4_r94_introsort_loop_881BA538(Q5sNmo17R94 *first, Q5sNmo17R94 *last, Q5sNmo17R94 *unused, int depth, Q5sNmo17R94Pred pred)
{
    (void)unused;
    while (last - first > 16) {
        Q5sNmo17R94 *cut;
        Q5sNmo17R94 pivot;
        if (depth == 0) {
            fn_881BAB78(first, last, last, pred);
            return;
        }
        --depth;
        {
            const Q5sNmo17R94 *m = ts4_key3_median_881BA7F0(first, first + (last - first) / 2, last - 1, pred);
            u32 a, b, k0, k1, k2;
            memcpy(pivot.name, m->name, 0x80);
            a = m->a; b = m->b; k0 = m->key.k0; k1 = m->key.k1; k2 = m->key.k2;
            pivot.key.k2 = k2; pivot.a = a; pivot.b = b; pivot.key.k0 = k0; pivot.key.k1 = k1;
        }
        cut = ts4_sort_partition_rec94_881BA8F0(first, last, &pivot);
        ts4_r94_introsort_loop_881BA538(cut, last, 0, depth, pred);
        last = cut;
    }
}
