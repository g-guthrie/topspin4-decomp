/* 0x881B0400 insertion sort (the VC9 std::_Insertion_sort1 shape) over 12-byte entries, ascending on the signed key
 * at +8: entries with a key below the first entry's shift [first, next) up one slot (count-driven copy_backward
 * helper) and go to *first; the rest go through ts4_sort_ent_linear_insert_881B0C78
 * (q5s_nmo16_nm_sort_ent_insert_881B0C78.c). Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef struct Q5sNmo16SortEnt {
    u32 a, b; /* +0x0, +0x4 */
    int key;  /* +0x8 */
} Q5sNmo16SortEnt;
void ts4_sort_ent_linear_insert_881B0C78(Q5sNmo16SortEnt *last, Q5sNmo16SortEnt val);
static __inline void q5s_nmo16_sort_ent_copy(Q5sNmo16SortEnt *d, const Q5sNmo16SortEnt *s)
{ d->a = s->a; d->b = s->b; d->key = s->key; }
static __inline Q5sNmo16SortEnt *q5s_nmo16_sort_ent_copy_backward(Q5sNmo16SortEnt *first, Q5sNmo16SortEnt *last,
                                                                  Q5sNmo16SortEnt *dest)
{
    int n;
    for (n = last - first; n > 0; --n)
        q5s_nmo16_sort_ent_copy(--dest, --last);
    return dest;
}
void ts4_sort_ent_insertion_sort_881B0400(Q5sNmo16SortEnt *first, Q5sNmo16SortEnt *last)
{
    Q5sNmo16SortEnt *next;
    if (first == last) return;
    for (next = first; ++next != last; ) {
        Q5sNmo16SortEnt *next1 = next;
        Q5sNmo16SortEnt val = *next;
        if (val.key < first->key) {
            q5s_nmo16_sort_ent_copy_backward(first, next, ++next1);
            q5s_nmo16_sort_ent_copy(first, &val);
        } else {
            ts4_sort_ent_linear_insert_881B0C78(next1, val);
        }
    }
}
