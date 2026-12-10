/* Swing_DLL.xex 0x88270470: STLport __introsort_loop over 0x68-byte records ordered by the float key at +0x2C
 * (eng). While more than 16 records remain: depth exhausted -> ts4_rec68_partial_sort_88271360 (heap sort) and
 * return; else median-of-three pivot (inlined key compares) passed by value to the unguarded partition
 * 0x88270B80, recurse on the right part, loop on the left. The comparator is an empty functor passed by value (its dead byte is still handed on in r7/r6).
 * Sisters: q5s_eng_sort68.cpp (partition, insert), q5s_eng_r10_rec68_partial_sort.cpp. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Ts4Rec68 {
    char pad_000[0x2c];
    float key;                                   /* +0x2C sort key */
    char pad_030[0x38];
};
struct Q5f2cRec68Less {
    bool operator()(const Ts4Rec68 &a, const Ts4Rec68 &b) const { return a.key < b.key; }
};
extern "C" Ts4Rec68 *ts4_rec68_unguarded_partition_88270B80(Ts4Rec68 *first, Ts4Rec68 *last, Ts4Rec68 pivot);
extern "C" void ts4_rec68_partial_sort_88271360(Ts4Rec68 *first, Ts4Rec68 *mid, Ts4Rec68 *last, Q5f2cRec68Less comp);
extern "C" void ts4_rec68_introsort_loop_88270470(Ts4Rec68 *first, Ts4Rec68 *last, Ts4Rec68 *tag, int depth_limit, Q5f2cRec68Less comp);

static __forceinline const Ts4Rec68 &q5f2c_median(const Ts4Rec68 &a, const Ts4Rec68 &b, const Ts4Rec68 &c, Q5f2cRec68Less q5f2c_less)
{
    if (q5f2c_less(a, b))
        if (q5f2c_less(b, c)) return b;
        else if (q5f2c_less(a, c)) return c;
        else return a;
    else if (q5f2c_less(a, c)) return a;
    else if (q5f2c_less(b, c)) return c;
    else return b;
}

extern "C" void ts4_rec68_introsort_loop_88270470(Ts4Rec68 *first, Ts4Rec68 *last, Ts4Rec68 *tag, int depth_limit, Q5f2cRec68Less comp)
{
    (void)tag;
    while (last - first > 16) {
        if (depth_limit == 0) {
            ts4_rec68_partial_sort_88271360(first, last, last, comp);
            return;
        }
        --depth_limit;
        Ts4Rec68 *cut = ts4_rec68_unguarded_partition_88270B80(first, last, q5f2c_median(*first, *(first + (last - first) / 2), *(last - 1), comp));
        ts4_rec68_introsort_loop_88270470(cut, last, (Ts4Rec68 *)0, depth_limit, comp);
        last = cut;
    }
}
