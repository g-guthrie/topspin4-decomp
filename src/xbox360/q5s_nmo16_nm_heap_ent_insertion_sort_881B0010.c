/* 0x881B0010 insertion sort (the VC9 std::_Insertion_sort1 shape) over 0x18-byte entries, descending on the signed
 * key at +8: each entry is copied by value (block copy into a stack temp); if its key beats the first entry's, the
 * range [first, next) is shifted up one slot with a count-driven copy_backward and the entry goes to *first,
 * otherwise the already-matched unguarded insert ts4_e24_linear_insert_881B0A28 (cx24_core_a.c) places it.
 * The copy_backward must be a separate inline helper; written inline in the loop body the strength reduction
 * of the shifted copy differs. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16HeapEnt {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
    u32 c, d; /* +0x0C */
    u8 e;     /* +0x14 */
} Q5sNmo16HeapEnt;
Q5sNmo16HeapEnt *ts4_e24_linear_insert_881B0A28(Q5sNmo16HeapEnt *last, Q5sNmo16HeapEnt v);
static __inline void q5s_nmo16_heap_ent_copy(Q5sNmo16HeapEnt *d, const Q5sNmo16HeapEnt *s)
{ d->a = s->a; d->b = s->b; d->key = s->key; d->c = s->c; d->d = s->d; d->e = s->e; }
static __inline Q5sNmo16HeapEnt *q5s_nmo16_heap_ent_copy_backward(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *last,
                                                                  Q5sNmo16HeapEnt *dest)
{
    int n;
    for (n = last - first; n > 0; --n)
        q5s_nmo16_heap_ent_copy(--dest, --last);
    return dest;
}
void ts4_heap_ent_insertion_sort_881B0010(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *last)
{
    Q5sNmo16HeapEnt *next;
    if (first == last) return;
    for (next = first; ++next != last; ) {
        Q5sNmo16HeapEnt *next1 = next;
        Q5sNmo16HeapEnt val = *next;
        if (val.key > first->key) {
            q5s_nmo16_heap_ent_copy_backward(first, next, ++next1);
            q5s_nmo16_heap_ent_copy(first, &val);
        } else {
            ts4_e24_linear_insert_881B0A28(next1, val);
        }
    }
}
