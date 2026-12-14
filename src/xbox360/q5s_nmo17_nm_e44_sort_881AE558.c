#include "host_compat.h"
/* 0x881AE558 std::sort over 0x2C-byte entries (STLport sort shape): when the range is not empty, run the
 * introsort loop ts4_e44_introsort_loop_881AF888 with depth 2*floor(log2(n)), then the final insertion
 * sort (insertion sort on the first 16 entries and the unguarded insertion sort on the rest, or the
 * insertion sort on the whole range when n <= 16). The comparator is an empty, uninitialised one-byte
 * object: the introsort gets one temporary, the final insertion sort another, read once after the call.
 * Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo17E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo17E44;
typedef struct Q5sNmo17E44Pred { u8 unused; } Q5sNmo17E44Pred;
void ts4_e44_introsort_loop_881AF888(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44 *unused, int depth,
                                     Q5sNmo17E44Pred pred);
void ts4_e44_insertion_sort_881B0290(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred);
void ts4_e44_unguarded_insertion_sort_881B07D0(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred);
static __inline int q5s_nmo17_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1) ++k;
    return k;
}
static __inline void q5s_nmo17_e44_final_isort(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred)
{
    Q5sNmo17E44Pred c = pred;
    if (last - first > 16) {
        ts4_e44_insertion_sort_881B0290(first, first + 16, c);
        ts4_e44_unguarded_insertion_sort_881B07D0(first + 16, last, c);
    } else
        ts4_e44_insertion_sort_881B0290(first, last, c);
}
void ts4_e44_sort_881AE558(Q5sNmo17E44 *first, Q5sNmo17E44 *last)
{
    if (first != last) {
        {
            Q5sNmo17E44Pred p1 TS4_DEFAULT_STORAGE;
            ts4_e44_introsort_loop_881AF888(first, last, 0, q5s_nmo17_lg(last - first) * 2, p1);
        }
        {
            Q5sNmo17E44Pred p2 TS4_DEFAULT_STORAGE;
            q5s_nmo17_e44_final_isort(first, last, p2);
        }
    }
}
