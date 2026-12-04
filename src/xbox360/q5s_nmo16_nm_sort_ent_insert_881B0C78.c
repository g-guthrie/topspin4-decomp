/* 0x881B0C78 unguarded linear insertion step for an array of 12-byte entries ordered by the signed key at +8
 * (the std::_Unguarded_linear_insert shape): the entry is passed by value (packed into r4/r5 and spilled with std),
 * earlier entries with a larger key are shifted up one slot, and the entry is stored into the hole.
 * The final key store goes through a pointer taken before the a/b stores so it is emitted last (lever N).
 * Route: LTCG, /Oc, no context (nmo16). */
typedef unsigned int u32;
typedef struct Q5sNmo16SortEnt {
    u32 a, b; /* +0x0, +0x4 */
    int key;  /* +0x8 */
} Q5sNmo16SortEnt;
void ts4_sort_ent_linear_insert_881B0C78(Q5sNmo16SortEnt *last, Q5sNmo16SortEnt val)
{
    Q5sNmo16SortEnt *next = last;
    --next;
    while (val.key < next->key) {
        *last = *next;
        last = next;
        --next;
    }
    {
        int *pk = &last->key;
        last->a = val.a;
        last->b = val.b;
        *pk = val.key;
    }
}
