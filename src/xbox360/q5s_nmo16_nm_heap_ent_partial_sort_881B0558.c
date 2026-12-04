/* 0x881B0558 partial sort (the VC9 std::_Partial_sort shape) over 0x18-byte entries, "greater" on the signed key
 * at +8 (inlined): heap build on [first, mid) via ts4_heap_ent_make_heap_881B0CD8 (address of a comparator copy
 * taken before the n >= 2 test), then every later entry with a larger key than the top is swapped in with the
 * inlined pop step (copy *first to the slot, re-adjust with ts4_heap_ent_adjust_881B0E60 passing the comparator
 * byte by value), then sort_heap with the same pop step. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16HeapEnt {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
    u32 c, d; /* +0x0C */
    u8 e;     /* +0x14 */
} Q5sNmo16HeapEnt;
typedef struct Q5sNmo16HeapEntPred { u8 unused; } Q5sNmo16HeapEntPred;
void ts4_heap_ent_make_heap_881B0CD8(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *last, const Q5sNmo16HeapEntPred *pred);
void ts4_heap_ent_adjust_881B0E60(Q5sNmo16HeapEnt *first, int hole, int bottom, Q5sNmo16HeapEnt val,
                                  Q5sNmo16HeapEntPred pred);
static __inline void q5s_nmo16_heap_ent_copy(Q5sNmo16HeapEnt *d, const Q5sNmo16HeapEnt *s)
{ d->a = s->a; d->b = s->b; d->key = s->key; d->c = s->c; d->d = s->d; d->e = s->e; }
static __inline void q5s_nmo16_heap_ent_pop(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *last, Q5sNmo16HeapEnt *dest,
                                            Q5sNmo16HeapEnt val, Q5sNmo16HeapEntPred pred)
{
    q5s_nmo16_heap_ent_copy(dest, first);
    ts4_heap_ent_adjust_881B0E60(first, 0, last - first, val, pred);
}
void ts4_heap_ent_partial_sort_881B0558(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *mid, Q5sNmo16HeapEnt *last,
                                        Q5sNmo16HeapEntPred pred)
{
    Q5sNmo16HeapEnt *next;
    Q5sNmo16HeapEntPred heap_pred = pred;
    if (mid - first >= 2)
        ts4_heap_ent_make_heap_881B0CD8(first, mid, &heap_pred);
    for (next = mid; next < last; ++next)
        if (next->key > first->key)
            q5s_nmo16_heap_ent_pop(first, mid, next, *next, pred);
    for (; mid - first > 1; --mid)
        q5s_nmo16_heap_ent_pop(first, mid - 1, mid - 1, *(mid - 1), pred);
}
