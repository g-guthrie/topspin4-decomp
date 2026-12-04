/* 0x881BAA98 insertion-sort driver over the 0x94-byte records of ts4_sort_partition_rec94_881BA8F0: for each entry
 * after the first, the entry is copied to a stack value (memcpy of the 0x80-byte name, then the five tail words
 * copied through post-incremented word pointers, which gives the separate `next - 4` induction pointer and the
 * closing lwzu) and handed by address, with the by-value predicate, to the out-of-line per-entry insert
 * ts4_r94_insert_step_881BAD10. Route: LTCG, /Oc, no context (nmo17). */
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
void ts4_r94_insert_step_881BAD10(Q5sNmo17R94 *first, Q5sNmo17R94 *next, const Q5sNmo17R94 *val, Q5sNmo17R94Pred pred);
void ts4_r94_insertion_sort_881BAA98(Q5sNmo17R94 *first, Q5sNmo17R94 *last, Q5sNmo17R94Pred pred)
{
    Q5sNmo17R94 *next;
    if (first == last) return;
    for (next = first; ++next != last; ) {
        Q5sNmo17R94 val;
        const u32 *sp = &next->a;
        u32 *dp = &val.a;
        memcpy(val.name, next->name, 0x80);
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp = *sp;
        ts4_r94_insert_step_881BAD10(first, next, &val, pred);
    }
}
