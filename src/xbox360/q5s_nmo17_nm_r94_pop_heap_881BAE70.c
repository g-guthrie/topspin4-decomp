/* 0x881BAE70 pop-heap step (the VC9 std::_Pop_heap shape) over the 0x94-byte records of
 * ts4_sort_partition_rec94_881BA8F0: the heap top is copied to *dest (memcpy of the 0x80-byte name plus five words),
 * the value is copied to a stack record and fn_881BB128 (adjust-heap) re-sifts it from hole 0 over last - first
 * records. Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo17R94Key { u32 k0, k1, k2; } Q5sNmo17R94Key;
typedef struct Q5sNmo17R94 { char name[0x80]; u32 a, b; Q5sNmo17R94Key key; } Q5sNmo17R94;
typedef struct Q5sNmo17R94Pred { u8 unused; } Q5sNmo17R94Pred;
void fn_881BB128(Q5sNmo17R94 *first, int hole, int bottom, const Q5sNmo17R94 *val, Q5sNmo17R94Pred pred);
static __inline void q5s_nmo17_r94_copy(Q5sNmo17R94 *d, const Q5sNmo17R94 *s)
{
    memcpy(d->name, s->name, 0x80);
    d->a = s->a; d->b = s->b; d->key.k0 = s->key.k0; d->key.k1 = s->key.k1; d->key.k2 = s->key.k2;
}
void ts4_r94_pop_heap_881BAE70(Q5sNmo17R94 *first, Q5sNmo17R94 *last, Q5sNmo17R94 *dest, const Q5sNmo17R94 *val,
                 Q5sNmo17R94Pred pred)
{
    Q5sNmo17R94 tmp;
    q5s_nmo17_r94_copy(dest, first);
    q5s_nmo17_r94_copy(&tmp, val);
    fn_881BB128(first, 0, last - first, &tmp, pred);
}
