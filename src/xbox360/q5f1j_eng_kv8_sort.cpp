#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
struct Q5f1jKv {
    u32 key;
    u32 val;
};
struct Q5f1jKvLess {
    Q5f1jKvLess() {}
    bool operator()(const Q5f1jKv &a, const Q5f1jKv &b) const { return a.key < b.key; }
};
extern "C" void ts4_kv8_introsort_loop_882678F8(Q5f1jKv *first, Q5f1jKv *last, Q5f1jKv *tag, int depth_limit, Q5f1jKvLess comp);
extern "C" void fn_88269028(Q5f1jKv *first, Q5f1jKv *last, Q5f1jKvLess comp);

static __forceinline int q5f1j_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1) ++k;
    return k;
}
static __forceinline void q5f1j_linear_insert(Q5f1jKv *last, Q5f1jKv val, Q5f1jKvLess comp)
{
    Q5f1jKv *next = last;
    --next;
    while (comp(val, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
static __forceinline void q5f1j_final_isort(Q5f1jKv *first, Q5f1jKv *last, Q5f1jKvLess comp)
{
    if (last - first > 16) {
        fn_88269028(first, first + 16, comp);
        for (Q5f1jKv *i = first + 16; i != last; ++i) q5f1j_linear_insert(i, *i, comp);
    } else
        fn_88269028(first, last, comp);
}
static __forceinline void q5f1j_sort(Q5f1jKv *first, Q5f1jKv *last, Q5f1jKvLess comp)
{
    if (first != last) {
        ts4_kv8_introsort_loop_882678F8(first, last, (Q5f1jKv *)0, q5f1j_lg(last - first) * 2, Q5f1jKvLess());
        q5f1j_final_isort(first, last, Q5f1jKvLess());
    }
}
extern "C" void ts4_kv8_sort_88265FD0(Q5f1jKv *first, Q5f1jKv *last)
{
    Q5f1jKvLess comp;
    q5f1j_sort(first, last, comp);
}
