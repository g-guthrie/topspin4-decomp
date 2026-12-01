/* Q5S eng r9: quicksort partition step over 0x94-byte records keyed by three words compared from the last (most significant) down (Swing_DLL.xex), plain route, no flags. Swap is member-wise: memcpy of the 0x80-byte head plus five words. The size of the third memcpy sits in a named local: that alone puts li r5 before the stack address. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sEngSortKey3 { u32 k0, k1, k2; } Q5sEngSortKey3;
typedef struct Q5sEngSortRec94 { char name[0x80]; u32 a, b; Q5sEngSortKey3 key; } Q5sEngSortRec94;

static __inline u8 q5s_sortrec94_less(const Q5sEngSortKey3 *a, const Q5sEngSortKey3 *b)
{
    if (a->k2 < b->k2) return 1;
    if (a->k2 == b->k2) {
        if (b->k1 > a->k1) return 1;
        if (a->k1 == b->k1) return a->k0 < b->k0;
    }
    return 0;
}
static __inline void q5s_sortrec94_copy(Q5sEngSortRec94 *d, const Q5sEngSortRec94 *s)
{
    memcpy(d->name, s->name, 0x80);
    d->a = s->a; d->b = s->b; d->key.k0 = s->key.k0; d->key.k1 = s->key.k1; d->key.k2 = s->key.k2;
}

/* 0x881BA8F0: unguarded partition: returns the first element not less than pivot after swapping misplaced pairs */
Q5sEngSortRec94 *ts4_sort_partition_rec94_881BA8F0(Q5sEngSortRec94 *first, Q5sEngSortRec94 *last, const Q5sEngSortRec94 *pivot)
{
    for (;;) {
        Q5sEngSortRec94 tmp;
        while (q5s_sortrec94_less(&first->key, &pivot->key)) ++first;
        --last;
        while (q5s_sortrec94_less(&pivot->key, &last->key)) --last;
        if (!(first < last)) return first;
        q5s_sortrec94_copy(&tmp, first);
        q5s_sortrec94_copy(first, last);
        { u32 n = 0x80; memcpy(last->name, tmp.name, n); } last->a = tmp.a; last->b = tmp.b; last->key.k0 = tmp.key.k0; last->key.k1 = tmp.key.k1; last->key.k2 = tmp.key.k2;
        ++first;
    }
}
