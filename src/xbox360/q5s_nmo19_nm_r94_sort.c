#include "host_compat.h"
/* Swing_DLL.xex 0x881B9C48 (size 0xf4): std::sort over the 0x94-byte records of
 * ts4_r94_introsort_loop_881BA538. For a non-empty range it runs the introsort
 * loop with depth 2*floor(log2(n)), then the final insertion sort: the
 * insertion sort ts4_r94_insertion_sort_881BAA98 on the first 16 records, and
 * an inlined unguarded insertion sort on the rest (stack copy of each record,
 * then ts4_r94_linear_insert_881BAF28). When n <= 16 it runs the insertion
 * sort on the whole range. The comparator is an empty one-byte object.
 * Matching notes: both helpers must be __forceinline (plain __inline stays
 * out of line here). The record copy is memcpy of the name and then a walking
 * word-pointer copy of the 5 tail words, as in 881BAA98; that walking copy is
 * what gives the `subi r31,r30,4` + `lwzu` second induction variable.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_r94_sort.c
 *        ts4_r94_sort_881B9C48=0x881B9C48 --flags /Oc
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo19R94Key { u32 k0, k1, k2; } Q5sNmo19R94Key;
typedef struct Q5sNmo19R94 { char name[0x80]; u32 a, b; Q5sNmo19R94Key key; } Q5sNmo19R94;
typedef struct Q5sNmo19R94Pred { u8 unused; } Q5sNmo19R94Pred;
void ts4_r94_introsort_loop_881BA538(Q5sNmo19R94 *first, Q5sNmo19R94 *last, Q5sNmo19R94 *unused, int depth,
                                     Q5sNmo19R94Pred pred);
void ts4_r94_insertion_sort_881BAA98(Q5sNmo19R94 *first, Q5sNmo19R94 *last, Q5sNmo19R94Pred pred);
void ts4_r94_linear_insert_881BAF28(Q5sNmo19R94 *last, const Q5sNmo19R94 *val);
static __inline int q5s_nmo19_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1) ++k;
    return k;
}
static __forceinline void q5s_nmo19_r94_unguarded_isort(Q5sNmo19R94 *first, Q5sNmo19R94 *last, Q5sNmo19R94Pred pred)
{
    Q5sNmo19R94 *it;
    (void)pred;
    for (it = first; it != last; ++it) {
        Q5sNmo19R94 v;
        const u32 *sp = &it->a;
        u32 *dp = &v.a;
        memcpy(v.name, it->name, 0x80);
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp++ = *sp++;
        *dp = *sp;
        ts4_r94_linear_insert_881BAF28(it, &v);
    }
}
static __forceinline void q5s_nmo19_r94_final_isort(Q5sNmo19R94 *first, Q5sNmo19R94 *last, Q5sNmo19R94Pred pred)
{
    Q5sNmo19R94Pred c = pred;
    if (last - first > 16) {
        ts4_r94_insertion_sort_881BAA98(first, first + 16, c);
        q5s_nmo19_r94_unguarded_isort(first + 16, last, c);
    } else
        ts4_r94_insertion_sort_881BAA98(first, last, c);
}
void ts4_r94_sort_881B9C48(Q5sNmo19R94 *first, Q5sNmo19R94 *last)
{
    if (first != last) {
        {
            Q5sNmo19R94Pred p1 TS4_DEFAULT_STORAGE;
            ts4_r94_introsort_loop_881BA538(first, last, 0, q5s_nmo19_lg(last - first) * 2, p1);
        }
        {
            Q5sNmo19R94Pred p2 TS4_DEFAULT_STORAGE;
            q5s_nmo19_r94_final_isort(first, last, p2);
        }
    }
}
