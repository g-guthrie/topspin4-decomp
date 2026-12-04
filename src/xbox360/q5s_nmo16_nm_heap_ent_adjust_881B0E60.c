/* 0x881B0E60 heap adjust (the std::_Adjust_heap shape, "greater key" predicate, min-heap on the signed key at +8)
 * over 0x18-byte entries: the hole walks down to the child with the smaller key, takes the lone last child when
 * idx == bottom, then calls the push step ts4_heap_ent_push_881B1600 (q5s_nmo16_nm_heap_ent_push_881B1600.c) with
 * the by-value entry still in r6..r8. The by-value one-byte comparator object (r9, from callers such as
 * 0x881B0558) is unused: the "greater" comparison is inlined and the push step does not take it. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16HeapEnt {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
    u32 c, d; /* +0x0C */
    u8 e;     /* +0x14 */
} Q5sNmo16HeapEnt;
typedef struct Q5sNmo16HeapEntPred { u8 unused; } Q5sNmo16HeapEntPred;
void ts4_heap_ent_push_881B1600(Q5sNmo16HeapEnt *first, int hole, int top, Q5sNmo16HeapEnt val);
static __inline void q5s_nmo16_heap_ent_copy(Q5sNmo16HeapEnt *d, const Q5sNmo16HeapEnt *s)
{
    d->a = s->a; d->b = s->b; d->key = s->key; d->c = s->c; d->d = s->d; d->e = s->e;
}
void ts4_heap_ent_adjust_881B0E60(Q5sNmo16HeapEnt *first, int hole, int bottom, Q5sNmo16HeapEnt val,
                                  Q5sNmo16HeapEntPred pred)
{
    int top = hole;
    int idx = 2 * hole + 2;
    (void)pred;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (first[idx].key > first[idx - 1].key) --idx;
        q5s_nmo16_heap_ent_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    if (idx == bottom) {
        q5s_nmo16_heap_ent_copy(&first[hole], &first[idx - 1]);
        hole = idx - 1;
    }
    ts4_heap_ent_push_881B1600(first, hole, top, val);
}
