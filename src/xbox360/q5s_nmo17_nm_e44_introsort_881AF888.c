/* 0x881AF888 introsort loop (the STLport __introsort_loop shape) over 0x2C-byte entries with the out-of-line
 * predicate ts4_if_get_u32_offc_881B04C0: depth fallback ts4_e44_partial_sort_881B06D8, median-of-three pivot passed
 * by value (with the one-byte comparator on the stack) to the unguarded partition fn_881B0118, recursion on the right
 * part. Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo17E44 {
    u32 f0;   /* +0x00 */
    u8 b4;    /* +0x04 */
    u32 w[9]; /* +0x08..+0x28 */
} Q5sNmo17E44;
typedef struct Q5sNmo17E44Pred { u8 unused; } Q5sNmo17E44Pred;
u32 ts4_if_get_u32_offc_881B04C0(const Q5sNmo17E44 *a, const Q5sNmo17E44 *b);
void ts4_e44_partial_sort_881B06D8(Q5sNmo17E44 *first, Q5sNmo17E44 *mid, Q5sNmo17E44 *last, Q5sNmo17E44Pred pred);
Q5sNmo17E44 *fn_881B0118(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44 pivot, Q5sNmo17E44Pred pred);
static __inline const Q5sNmo17E44 *q5s_nmo17_e44_median(const Q5sNmo17E44 *a, const Q5sNmo17E44 *b,
                                                         const Q5sNmo17E44 *c)
{
    if ((u8)ts4_if_get_u32_offc_881B04C0(a, b)) {
        if ((u8)ts4_if_get_u32_offc_881B04C0(b, c)) return b;
        else if ((u8)ts4_if_get_u32_offc_881B04C0(a, c)) return c;
        else return a;
    } else if ((u8)ts4_if_get_u32_offc_881B04C0(a, c)) return a;
    else if ((u8)ts4_if_get_u32_offc_881B04C0(b, c)) return c;
    else return b;
}
void ts4_e44_introsort_loop_881AF888(Q5sNmo17E44 *first, Q5sNmo17E44 *last, Q5sNmo17E44 *unused, int depth,
                                     Q5sNmo17E44Pred pred)
{
    (void)unused;
    while (last - first > 16) {
        Q5sNmo17E44 *cut;
        if (depth == 0) {
            ts4_e44_partial_sort_881B06D8(first, last, last, pred);
            return;
        }
        --depth;
        cut = fn_881B0118(first, last, *q5s_nmo17_e44_median(first, first + (last - first) / 2, last - 1), pred);
        ts4_e44_introsort_loop_881AF888(cut, last, 0, depth, pred);
        last = cut;
    }
}
