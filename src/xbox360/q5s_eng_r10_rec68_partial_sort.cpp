/* eng r10: STLport __partial_sort over the 0x68-byte records ordered by the float key at +0x2C
   (same record as q5s_eng_rec68_heap.cpp); pop_heap stays a call (LTCG, /Oc). */
#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sEngP68Rec {
    char pad_000[0x2c];
    float key;
    char pad_030[0x38];
};
struct Q5sEngP68Less {
    bool operator()(const Q5sEngP68Rec &a, const Q5sEngP68Rec &b) const { return a.key < b.key; }
};

extern "C" void ts4_rec68_make_heap_88271690(Q5sEngP68Rec *first, Q5sEngP68Rec *last, Q5sEngP68Less *comp);
extern "C" void ts4_rec68_pop_heap_88271568(Q5sEngP68Rec *first, Q5sEngP68Rec *last, Q5sEngP68Rec *result,
                                            Q5sEngP68Rec value, Q5sEngP68Less comp);

static inline void q5s_eng_p68_make_heap(Q5sEngP68Rec *first, Q5sEngP68Rec *last, Q5sEngP68Less comp)
{
    if (last - first < 2)
        return;
    ts4_rec68_make_heap_88271690(first, last, &comp);
}

static __forceinline void q5s_eng_p68_sort_heap(Q5sEngP68Rec *first, Q5sEngP68Rec *last, Q5sEngP68Less comp)
{
    while (last - first > 1) {
        ts4_rec68_pop_heap_88271568(first, last - 1, last - 1, *(last - 1), comp);
        --last;
    }
}

/* 0x88271360 */
extern "C" void ts4_rec68_partial_sort_88271360(Q5sEngP68Rec *first, Q5sEngP68Rec *middle, Q5sEngP68Rec *last,
                                                Q5sEngP68Less comp)
{
    q5s_eng_p68_make_heap(first, middle, comp);
    for (Q5sEngP68Rec *i = middle; i < last; ++i) {
        if (comp(*i, *first))
            ts4_rec68_pop_heap_88271568(first, middle, i, *i, comp);
    }
    q5s_eng_p68_sort_heap(first, middle, comp);
}
