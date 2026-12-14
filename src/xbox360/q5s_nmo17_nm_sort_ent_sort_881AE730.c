#include "host_compat.h"
/* 0x881AE730 std::sort over 12-byte sort entries {a, b, int key} ordered by key (STLport sort shape): when
 * the range is not empty, run the introsort loop fn_881AF9E8 with depth 2*floor(log2(n)), then the final
 * insertion sort: ts4_sort_ent_insertion_sort_881B0400 on the first 16 entries and an inlined unguarded
 * insertion sort (ts4_sort_ent_linear_insert_881B0C78 per entry) on the rest, or the insertion sort on the
 * whole range when n <= 16. The empty comparator is an uninitialised one-byte temporary; the target passes
 * it (unused) as the third argument of 881B0400, so this file declares 881B0400 with that argument.
 * Route: LTCG, /Oc, no context (nmo17). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5sNmo17K12 {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
} Q5sNmo17K12;
typedef struct Q5sNmo17K12Pred { unsigned char unused; } Q5sNmo17K12Pred;
void fn_881AF9E8(Q5sNmo17K12 *first, Q5sNmo17K12 *last, Q5sNmo17K12 *unused, int depth, Q5sNmo17K12Pred pred);
void ts4_sort_ent_insertion_sort_881B0400(Q5sNmo17K12 *first, Q5sNmo17K12 *last, Q5sNmo17K12Pred pred);
void ts4_sort_ent_linear_insert_881B0C78(Q5sNmo17K12 *last, Q5sNmo17K12 val);
static __inline int q5s_nmo17_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1) ++k;
    return k;
}
static __forceinline void q5s_nmo17_k12_final_isort(Q5sNmo17K12 *first, Q5sNmo17K12 *last, Q5sNmo17K12Pred pred)
{
    Q5sNmo17K12Pred c = pred;
    if (last - first > 16) {
        Q5sNmo17K12 *i;
        ts4_sort_ent_insertion_sort_881B0400(first, first + 16, c);
        for (i = first + 16; i != last; ++i) ts4_sort_ent_linear_insert_881B0C78(i, *i);
    } else
        ts4_sort_ent_insertion_sort_881B0400(first, last, c);
}
void ts4_sort_ent_sort_881AE730(Q5sNmo17K12 *first, Q5sNmo17K12 *last)
{
    if (first != last) {
        {
            Q5sNmo17K12Pred p1 TS4_DEFAULT_STORAGE;
            fn_881AF9E8(first, last, 0, q5s_nmo17_lg(last - first) * 2, p1);
        }
        {
            Q5sNmo17K12Pred p2 TS4_DEFAULT_STORAGE;
            q5s_nmo17_k12_final_isort(first, last, p2);
        }
    }
}
