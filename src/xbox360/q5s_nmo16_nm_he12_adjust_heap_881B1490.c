/* 0x881B1490 heap adjust (the std::_Adjust_heap shape with an inlined _Push_heap) over 12-byte entries ordered by
 * the signed key at +8 with "less" (a max-heap): the hole walks down to the larger child until the bottom, takes the
 * lone last child when idx == bottom, then the entry passed by value (r6/r7) sifts back up from there to `top`.
 * The push helper must be force-inlined (plain __inline leaves a call), and the lone-child case indexes through idx.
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

void ts4_he12_adjust_heap_881B1490(Q5sNmo16HE12 *first, int hole, int bottom, Q5sNmo16HE12 val)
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
