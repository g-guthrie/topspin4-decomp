/* Swing_DLL.xex 0x882678F8: STLport __introsort_loop over 8-byte {key, value} records ordered by unsigned key
 * (eng). While more than 16 records remain: depth exhausted -> ts4_kv8_partial_sort_882690E0 (heap sort) and
 * return; else median-of-three pivot (by value), inlined unguarded partition, recurse on the right part, loop
 * on the left. The comparator is an empty functor passed by value.
 * Sisters: q5f2c_eng_rec68_introsort_loop.cpp (0x68-byte records), q5s_eng_r10_kv8_partial_sort.cpp. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
struct Q5f1gKv {
    u32 key;
    u32 val;
};
struct Q5f1gKvLess {
    bool operator()(const Q5f1gKv &a, const Q5f1gKv &b) const { return a.key < b.key; }
};
extern "C" void ts4_kv8_partial_sort_882690E0(Q5f1gKv *first, Q5f1gKv *mid, Q5f1gKv *last, Q5f1gKvLess comp);
extern "C" void ts4_kv8_introsort_loop_882678F8(Q5f1gKv *first, Q5f1gKv *last, Q5f1gKv *tag, int depth_limit, Q5f1gKvLess comp);

static __forceinline const Q5f1gKv &q5f1g_median(const Q5f1gKv &a, const Q5f1gKv &b, const Q5f1gKv &c, Q5f1gKvLess q5f1g_less)
{
    if (q5f1g_less(a, b))
        if (q5f1g_less(b, c)) return b;
        else if (q5f1g_less(a, c)) return c;
        else return a;
    else if (q5f1g_less(a, c)) return a;
    else if (q5f1g_less(b, c)) return c;
    else return b;
}

static __forceinline Q5f1gKv *q5f1g_unguarded_partition(Q5f1gKv *first, Q5f1gKv *last, Q5f1gKv pivot, Q5f1gKvLess comp)
{
    for (;;) {
        while (comp(*first, pivot)) ++first;
        --last;
        while (comp(pivot, *last)) --last;
        if (!(first < last)) return first;
        { Q5f1gKv t = *first; *first = *last; *last = t; }
        ++first;
    }
}

extern "C" void ts4_kv8_introsort_loop_882678F8(Q5f1gKv *first, Q5f1gKv *last, Q5f1gKv *tag, int depth_limit, Q5f1gKvLess comp)
{
    (void)tag;
    while (last - first > 16) {
        if (depth_limit == 0) {
            ts4_kv8_partial_sort_882690E0(first, last, last, comp);
            return;
        }
        --depth_limit;
        Q5f1gKv *cut = q5f1g_unguarded_partition(first, last, q5f1g_median(*first, *(first + (last - first) / 2), *(last - 1), comp), comp);
        ts4_kv8_introsort_loop_882678F8(cut, last, (Q5f1gKv *)0, depth_limit, comp);
        last = cut;
    }
}
