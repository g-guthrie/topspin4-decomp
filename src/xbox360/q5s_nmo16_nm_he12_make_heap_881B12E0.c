/* 0x881B12E0 heap build (the std::_Make_heap shape) over 12-byte entries ordered by the signed key at +8 with
 * "less": starting at hole (n - 2) / 2 and walking down to 0, each entry is re-inserted with the adjust-heap step
 * (same body as the out-of-line 0x881B1490 in q5s_nmo16_nm_he12_adjust_heap_881B1490.c, force-inlined here).
 * The caller guarantees at least two entries (there is no n < 2 guard in the target).
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5S_NMO16_HEAP_INL static __forceinline
#else
#define Q5S_NMO16_HEAP_INL static inline
#endif
typedef struct Q5sNmo16HE12 {
    u32 a, b; /* +0x0, +0x4 */
    int key;  /* +0x8 */
} Q5sNmo16HE12;

static __inline void q5s_nmo16_he12_copy(Q5sNmo16HE12 *d, const Q5sNmo16HE12 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->key = s->key;
}

Q5S_NMO16_HEAP_INL void q5s_nmo16_he12_push(Q5sNmo16HE12 *first, int hole, int top, Q5sNmo16HE12 val)
{
    int idx;
    for (idx = (hole - 1) / 2; hole > top && first[idx].key < val.key; idx = (hole - 1) / 2) {
        q5s_nmo16_he12_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    q5s_nmo16_he12_copy(&first[hole], &val);
}

Q5S_NMO16_HEAP_INL void q5s_nmo16_he12_adjust(Q5sNmo16HE12 *first, int hole, int bottom, Q5sNmo16HE12 val)
{
    int top = hole;
    int idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (first[idx].key < first[idx - 1].key) --idx;
        q5s_nmo16_he12_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    if (idx == bottom) {
        q5s_nmo16_he12_copy(&first[hole], &first[idx - 1]);
        hole = idx - 1;
    }
    q5s_nmo16_he12_push(first, hole, top, val);
}

void ts4_he12_make_heap_881B12E0(Q5sNmo16HE12 *first, Q5sNmo16HE12 *last)
{
    int bottom = last - first;
    int hole = (bottom - 2) / 2;
    for (;;) {
        q5s_nmo16_he12_adjust(first, hole, bottom, first[hole]);
        if (hole == 0) break;
        --hole;
    }
}
