#include "host_compat.h"
/* 0x881BAF28 unguarded linear insert over the 0x94-byte records of ts4_sort_partition_rec94_881BA8F0, called by
 * ts4_r94_insert_step_881BAD10 with a stack copy of the value: while the value orders before the previous record
 * (keys compared from k2 down; the previous record's k2 is read first), that record is moved up one slot (memcpy of
 * the 0x80-byte name, then a, b and a struct copy of the key); the value is then stored in the hole. The hole pointer
 * is the `last` parameter itself (a separate `next` local moves `mr r30,r3` in the prologue). Route: LTCG, /Oc, no
 * context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo17R94Key { u32 k0, k1, k2; } Q5sNmo17R94Key;
typedef struct Q5sNmo17R94 { char name[0x80]; u32 a, b; Q5sNmo17R94Key key; } Q5sNmo17R94;
TS4_UNUSED_HELPER static __inline u8 q5s_nmo17_r94_less(const Q5sNmo17R94Key *a, const Q5sNmo17R94Key *b)
{
    if (a->k2 < b->k2) return 1;
    if (a->k2 == b->k2) {
        if (b->k1 > a->k1) return 1;
        if (a->k1 == b->k1) return a->k0 < b->k0;
    }
    return 0;
}
static __inline void q5s_nmo17_r94_copy(Q5sNmo17R94 *d, const Q5sNmo17R94 *s)
{
    memcpy(d->name, s->name, 0x80);
    d->a = s->a; d->b = s->b; d->key = s->key;
}
static __inline u8 q5s_nmo17_r94_less2(const Q5sNmo17R94Key *b, const Q5sNmo17R94Key *a)
{
    u32 bk2 = b->k2;
    u32 ak2 = a->k2;
    if (ak2 < bk2) return 1;
    if (ak2 == bk2) {
        if (b->k1 > a->k1) return 1;
        if (a->k1 == b->k1) return a->k0 < b->k0;
    }
    return 0;
}
void ts4_r94_linear_insert_881BAF28(Q5sNmo17R94 *last, const Q5sNmo17R94 *val)
{
    Q5sNmo17R94 *first = last - 1;
    while (q5s_nmo17_r94_less2(&first->key, &val->key)) {
        q5s_nmo17_r94_copy(last, first);
        last = first;
        --first;
    }
    q5s_nmo17_r94_copy(last, val);
}
