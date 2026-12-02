/* 0x881B1600 heap sift-up (the std::_Push_heap shape with a "greater key" predicate, i.e. a min-heap on the signed
 * key at +8) over an array of 0x18-byte entries: while the hole is above `top` and its parent's key is greater than
 * the new entry's key, the parent moves down into the hole; the entry (passed by value in r6..r8) fills the hole.
 * Entries are copied member by member (the trailing byte at +0x14 is copied with lbz/stb, padding is not touched).
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo16HeapEnt {
    u32 a, b; /* +0x00 */
    int key;  /* +0x08 */
    u32 c, d; /* +0x0C */
    u8 e;     /* +0x14 */
} Q5sNmo16HeapEnt;
static __inline void q5s_nmo16_heap_ent_copy(Q5sNmo16HeapEnt *d, const Q5sNmo16HeapEnt *s)
{
    d->a = s->a;
    d->b = s->b;
    d->key = s->key;
    d->c = s->c;
    d->d = s->d;
    d->e = s->e;
}
void ts4_heap_ent_push_881B1600(Q5sNmo16HeapEnt *first, int hole, int top, Q5sNmo16HeapEnt val)
{
    int idx;
    for (idx = (hole - 1) / 2; hole > top && first[idx].key > val.key; idx = (hole - 1) / 2) {
        q5s_nmo16_heap_ent_copy(&first[hole], &first[idx]);
        hole = idx;
    }
    q5s_nmo16_heap_ent_copy(&first[hole], &val);
}
