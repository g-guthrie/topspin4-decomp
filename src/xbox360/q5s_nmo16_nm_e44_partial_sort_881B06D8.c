/* 0x881B06D8 partial sort (the VC9 std::_Partial_sort shape) over 0x2C-byte entries with the out-of-line predicate
 * ts4_if_get_u32_offc_881B04C0: builds a heap on [first, mid) with ts4_e44_make_heap_881B0F90 (which receives the
 * address of a copy of the one-byte comparator object, taken before the n >= 2 test as in the inlined
 * std::make_heap), pops every later entry that beats the top into the heap with ts4_e44_pop_heap_881B0AC0, then
 * sort_heaps [first, mid) with the same pop step. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08 */
} Q5sNmo16E44;
typedef struct Q5sNmo16E44Pred { u8 unused; } Q5sNmo16E44Pred;
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo16E44 *a, const Q5sNmo16E44 *b);
void ts4_e44_make_heap_881B0F90(Q5sNmo16E44 *first, Q5sNmo16E44 *last, const Q5sNmo16E44Pred *pred);
void ts4_e44_pop_heap_881B0AC0(Q5sNmo16E44 *first, Q5sNmo16E44 *last, Q5sNmo16E44 *dest, Q5sNmo16E44 val,
                               Q5sNmo16E44Pred pred);
void ts4_e44_partial_sort_881B06D8(Q5sNmo16E44 *first, Q5sNmo16E44 *mid, Q5sNmo16E44 *last, Q5sNmo16E44Pred pred)
{
    Q5sNmo16E44 *next;
    Q5sNmo16E44Pred heap_pred = pred;
    if (mid - first >= 2)
        ts4_e44_make_heap_881B0F90(first, mid, &heap_pred);
    for (next = mid; next < last; ++next)
        if ((u8)ts4_if_get_u32_offc_881B04C0(next, first))
            ts4_e44_pop_heap_881B0AC0(first, mid, next, *next, pred);
    for (; mid - first > 1; --mid)
        ts4_e44_pop_heap_881B0AC0(first, mid - 1, mid - 1, *(mid - 1), pred);
}
