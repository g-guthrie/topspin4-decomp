/* Swing_DLL.xex 0x8817FF10: std::sort (STLport shape) over an array of object-pointer words ordered by
 * ts4_obj_int4_cmp_888C05B0 (int at +4 of each object). Non-empty range: introsort loop with depth
 * 2*floor(log2(n)), then the final insertion sort: ts4_insertion_sort_int4_88186040 on the first 16 words and
 * an inlined unguarded insertion sort on the rest, or the insertion sort on the whole range when n <= 16.
 * Codegen notes: the comparator is bound to a named local in the outer function (gives the lis/addi r7 at
 * entry and the n/k registers of the log2 loop; passing the function name straight through is 17 off).
 * LTCG link without the comparator's own source (sm3_b.cpp): with it cl keeps r4/r5 live across the
 * compare calls, which the target does not. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef bool (*Q5f2cWordLess)(u32 a, u32 b);
extern "C" bool ts4_obj_int4_cmp_888C05B0(u32 a, u32 b);
extern "C" void ts4_introsort_loop_words_881853C0(u32 *first, u32 *last, u32 *tag, int depth_limit, Q5f2cWordLess comp);
extern "C" void ts4_insertion_sort_int4_88186040(u32 *first, u32 *last);

static __forceinline int q5f2c4_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1) ++k;
    return k;
}
static __forceinline void q5f2c4_linear_insert(u32 *last, u32 val, Q5f2cWordLess comp)
{
    u32 *next = last;
    --next;
    while (comp(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
static __forceinline void q5f2c4_final_isort(u32 *first, u32 *last, Q5f2cWordLess comp)
{
    if (last - first > 16) {
        ts4_insertion_sort_int4_88186040(first, first + 16);
        for (u32 *i = first + 16; i != last; ++i) q5f2c4_linear_insert(i, *i, comp);
    } else
        ts4_insertion_sort_int4_88186040(first, last);
}
static __forceinline void q5f2c4_sort(u32 *first, u32 *last, Q5f2cWordLess comp)
{
    if (first != last) {
        ts4_introsort_loop_words_881853C0(first, last, (u32 *)0, q5f2c4_lg(last - first) * 2, comp);
        q5f2c4_final_isort(first, last, comp);
    }
}
extern "C" void ts4_sort_words_int4_8817FF10(u32 *first, u32 *last)
{
    Q5f2cWordLess comp = ts4_obj_int4_cmp_888C05B0;
    q5f2c4_sort(first, last, comp);
}
