/* STLport __introsort_loop over an array of words with a by-value predicate (cont, r13). */
typedef unsigned int u32;
typedef bool (*Q5sContWordLess)(u32 a, u32 b);

extern "C" void ts4_make_heap_ptr_88186FF0(u32 *first, u32 *last, Q5sContWordLess comp);
extern "C" void ts4_heap_adjust_ptr_88186EE8(u32 *first, int hole, int len, u32 value, Q5sContWordLess comp);
extern "C" void ts4_introsort_loop_words_881853C0(u32 *first, u32 *last, u32 *tag, int depth_limit, Q5sContWordLess comp);

static inline const u32 &q5s_median(const u32 &a, const u32 &b, const u32 &c, Q5sContWordLess comp)
{
    if (comp(a, b))
        if (comp(b, c)) return b;
        else if (comp(a, c)) return c;
        else return a;
    else if (comp(a, c)) return a;
    else if (comp(b, c)) return c;
    else return b;
}

static inline u32 *q5s_unguarded_partition(u32 *first, u32 *last, u32 pivot, Q5sContWordLess comp)
{
    for (;;) {
        while (comp(*first, pivot)) ++first;
        --last;
        while (comp(pivot, *last)) --last;
        if (!(first < last)) return first;
        { u32 t = *first; *first = *last; *last = t; }
        ++first;
    }
}

static inline void q5s_make_heap(u32 *first, u32 *last, Q5sContWordLess comp)
{
    if (last - first < 2) return;
    ts4_make_heap_ptr_88186FF0(first, last, comp);
}

static inline void q5s_pop_heap(u32 *first, u32 *last, u32 *result, u32 value, Q5sContWordLess comp)
{
    *result = *first;
    ts4_heap_adjust_ptr_88186EE8(first, 0, (int)(last - first), value, comp);
}

static inline void q5s_sort_heap(u32 *first, u32 *last, Q5sContWordLess comp)
{
    while (last - first > 1) {
        q5s_pop_heap(first, last - 1, last - 1, *(last - 1), comp);
        --last;
    }
}

static inline void q5s_partial_sort(u32 *first, u32 *middle, u32 *last, Q5sContWordLess comp)
{
    q5s_make_heap(first, middle, comp);
    for (u32 *i = middle; i < last; ++i)
        if (comp(*i, *first))
            q5s_pop_heap(first, middle, i, *i, comp);
    q5s_sort_heap(first, middle, comp);
}

/* 0x881853C0 */
extern "C" void ts4_introsort_loop_words_881853C0(u32 *first, u32 *last, u32 *tag, int depth_limit, Q5sContWordLess comp)
{
    (void)tag;
    while (last - first > 16) {
        if (depth_limit == 0) {
            q5s_partial_sort(first, last, last, comp);
            return;
        }
        --depth_limit;
        u32 *cut = q5s_unguarded_partition(first, last, u32(q5s_median(*first, *(first + (last - first) / 2), *(last - 1), comp)), comp);
        ts4_introsort_loop_words_881853C0(cut, last, (u32 *)0, depth_limit, comp);
        last = cut;
    }
}
