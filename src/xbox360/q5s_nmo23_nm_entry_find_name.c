/*
 * Find an entry by name in the entry list at self+0x10 ({?, Entry **items, u32 count}): two
 * ref-counted strings are equal when their lengths (header word at -0x0c) match and
 * fn_885630C0(a, b, len) returns 0. Returns the entry or 0.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_entry_find_name.c
 *          ts4_entry_find_name_881F23F0=0x881F23F0 --flags /Oc   -> MATCH size 0xa4 (ltcg)
 * Shape: the count is re-read through self->list each pass and compared with `!=` (with `<` the loop
 * tests are ble/blt: 3 off); the test reads the element through a loop-body local
 * `it = l->items; it[i]` while the return uses `l->items[i]`, which gives the base-first lwzx
 * (both through `l->items[i]`: lwzx index-first, 1 off; signed i gives cmpw: 3 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo23FiEnt { u32 pad0, pad4; char *name; /* +0x08 */ } Q5sNmo23FiEnt;
typedef struct Q5sNmo23FiList { u32 pad0; Q5sNmo23FiEnt **items; u32 count; } Q5sNmo23FiList;
typedef struct Q5sNmo23FiSelf { char pad[0x10]; Q5sNmo23FiList *list; /* +0x10 */ } Q5sNmo23FiSelf;

extern int fn_885630C0(const void *a, const void *b, int n);

#ifdef _MSC_VER
#define Q5S_NMO23_FI_INLINE static __inline
#else
#define Q5S_NMO23_FI_INLINE static inline
#endif

Q5S_NMO23_FI_INLINE int q5s_nmo23_fi_len(const char *s)
{
    return ((const int *)s)[-3];
}

Q5S_NMO23_FI_INLINE u8 q5s_nmo23_fi_eq(char *const *a, char *const *b)
{
    if (q5s_nmo23_fi_len(*a) != q5s_nmo23_fi_len(*b))
        return 0;
    return fn_885630C0(*a, *b, q5s_nmo23_fi_len(*a)) == 0;
}

Q5sNmo23FiEnt *ts4_entry_find_name_881F23F0(Q5sNmo23FiSelf *self, char *const *key)
{
    Q5sNmo23FiList *l = self->list;
    u32 i;
    for (i = 0; i != self->list->count; i++) {
        Q5sNmo23FiEnt **it = l->items;
        if (q5s_nmo23_fi_eq(&it[i]->name, key))
            return l->items[i];
    }
    return 0;
}
