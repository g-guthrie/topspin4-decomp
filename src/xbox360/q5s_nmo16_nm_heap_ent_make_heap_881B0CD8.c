/* 0x881B0CD8 heap build (the std::_Make_heap shape) over 0x18-byte entries, min-heap on the signed key at +8:
 * from hole (n - 2) / 2 down to 0, first[hole] is copied by value (block copy into a stack temp) and re-inserted
 * with the adjust step (same body as 0x881B0E60 in q5s_nmo16_nm_heap_ent_adjust_881B0E60.c, force-inlined here),
 * which ends in a call to the push step ts4_heap_ent_push_881B1600. The comparator object arrives by address
 * (as from 0x881B0558) and is unused, the "greater" comparison being inlined. Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO16_HEAP_INL static __forceinline
#else
#define Q5S_NMO16_HEAP_INL static inline
#endif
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
Q5S_NMO16_HEAP_INL void q5s_nmo16_heap_ent_adjust(Q5sNmo16HeapEnt *first, int hole, int bottom, Q5sNmo16HeapEnt val)
{
    int top = hole;
    int idx = 2 * hole + 2;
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

void ts4_heap_ent_make_heap_881B0CD8(Q5sNmo16HeapEnt *first, Q5sNmo16HeapEnt *last, const Q5sNmo16HeapEntPred *pred)
{
    int bottom = last - first;
    int hole = (bottom - 2) / 2;
    (void)pred;
    for (;;) {
        q5s_nmo16_heap_ent_adjust(first, hole, bottom, first[hole]);
        if (hole == 0) break;
        --hole;
    }
}
