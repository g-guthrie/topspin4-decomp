/* 0x881BAD10 one insertion-sort step over the 0x94-byte records of ts4_sort_partition_rec94_881BA8F0, called by
 * ts4_r94_insertion_sort_881BAA98 with the entry and its stack copy: if the value orders before the first record
 * (keys compared from k2 down), the range [first, next) is shifted up one record (copy_backward, each record a
 * memcpy of the 0x80-byte name plus five words) and the value stored at the front; otherwise a fresh stack copy goes
 * to the unguarded linear insert ts4_r94_linear_insert_881BAF28. The value's k2 is read once into a local and reused for that copy
 * (the target keeps it in r31 across the memcpy); the first record's k2 is read first. In the shift loop the memcpy size
 * sits in a named local (li r5 before the source address, as in the partition sibling) and the two pointers are
 * decremented as separate statements, dest first. Route: LTCG, /Oc, no context (nmo17). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo17R94Key { u32 k0, k1, k2; } Q5sNmo17R94Key;
typedef struct Q5sNmo17R94 { char name[0x80]; u32 a, b; Q5sNmo17R94Key key; } Q5sNmo17R94;
typedef struct Q5sNmo17R94Pred { u8 unused; } Q5sNmo17R94Pred;
void ts4_r94_linear_insert_881BAF28(Q5sNmo17R94 *last, const Q5sNmo17R94 *val);
static __inline u8 q5s_nmo17_r94_less(u32 bk2, u32 ak2, const Q5sNmo17R94Key *a, const Q5sNmo17R94Key *b)
{
    if (ak2 < bk2) return 1;
    if (ak2 == bk2) {
        if (b->k1 > a->k1) return 1;
        if (a->k1 == b->k1) return a->k0 < b->k0;
    }
    return 0;
}
static __inline void q5s_nmo17_r94_copy(Q5sNmo17R94 *d, const Q5sNmo17R94 *s)
{
    memcpy(d->name, s->name, 0x80);
    d->a = s->a; d->b = s->b; d->key.k0 = s->key.k0; d->key.k1 = s->key.k1; d->key.k2 = s->key.k2;
}
static __forceinline Q5sNmo17R94 *q5s_nmo17_r94_copy_backward(Q5sNmo17R94 *first, Q5sNmo17R94 *last,
                                                              Q5sNmo17R94 *dest)
{
    int n = last - first;
    if (n > 0) {
        do {
            --dest;
            --last;
            {
                u32 sz = 0x80;
                memcpy(dest->name, last->name, sz);
            }
            dest->a = last->a; dest->b = last->b;
            dest->key.k0 = last->key.k0; dest->key.k1 = last->key.k1; dest->key.k2 = last->key.k2;
        } while (--n > 0);
    }
    return dest;
}
void ts4_r94_insert_step_881BAD10(Q5sNmo17R94 *first, Q5sNmo17R94 *next, const Q5sNmo17R94 *val,
                                   Q5sNmo17R94Pred pred)
{
    u32 fk2 = first->key.k2;
    u32 k2 = val->key.k2;
    (void)pred;
    if (q5s_nmo17_r94_less(fk2, k2, &val->key, &first->key)) {
        q5s_nmo17_r94_copy_backward(first, next, next + 1);
        q5s_nmo17_r94_copy(first, val);
    } else {
        Q5sNmo17R94 tmp;
        memcpy(tmp.name, val->name, 0x80);
        tmp.a = val->a; tmp.b = val->b; tmp.key.k0 = val->key.k0; tmp.key.k1 = val->key.k1; tmp.key.k2 = k2;
        ts4_r94_linear_insert_881BAF28(next, &tmp);
    }
}
