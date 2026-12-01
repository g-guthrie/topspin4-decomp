/* eng r10: STLport __partial_sort over 8-byte {key, value} records ordered by unsigned key (LTCG, /Oc). */
typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Q5sEngPsKv {
    u32 key;
    u32 val;
};
struct Q5sEngPsLess {
    bool operator()(const Q5sEngPsKv &a, const Q5sEngPsKv &b) const { return a.key < b.key; }
};

extern "C" void ts4_kv8_make_heap_882691C8(Q5sEngPsKv *first, Q5sEngPsKv *last, Q5sEngPsLess *comp);
extern "C" void ts4_keyval_adjust_heap_88269310(Q5sEngPsKv *first, int hole, int bottom, Q5sEngPsKv value, Q5sEngPsLess comp);

static inline void q5s_eng_ps_make_heap(Q5sEngPsKv *first, Q5sEngPsKv *last, Q5sEngPsLess comp)
{
    if (last - first < 2)
        return;
    ts4_kv8_make_heap_882691C8(first, last, &comp);
}

static inline void q5s_eng_ps_pop_heap(Q5sEngPsKv *first, Q5sEngPsKv *last, Q5sEngPsKv *result, Q5sEngPsKv value,
                                       Q5sEngPsLess comp)
{
    *result = *first;
    ts4_keyval_adjust_heap_88269310(first, 0, (int)(last - first), value, comp);
}

static __forceinline void q5s_eng_ps_sort_heap(Q5sEngPsKv *first, Q5sEngPsKv *last, Q5sEngPsLess comp)
{
    while (last - first > 1) {
        q5s_eng_ps_pop_heap(first, last - 1, last - 1, *(last - 1), comp);
        --last;
    }
}

/* 0x882690E0 */
extern "C" void ts4_kv8_partial_sort_882690E0(Q5sEngPsKv *first, Q5sEngPsKv *middle, Q5sEngPsKv *last, Q5sEngPsLess comp)
{
    q5s_eng_ps_make_heap(first, middle, comp);
    for (Q5sEngPsKv *i = middle; i < last; ++i) {
        if (comp(*i, *first))
            q5s_eng_ps_pop_heap(first, middle, i, *i, comp);
    }
    q5s_eng_ps_sort_heap(first, middle, comp);
}
