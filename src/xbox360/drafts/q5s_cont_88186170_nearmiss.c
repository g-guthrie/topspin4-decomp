/* nearmiss: 41 off (perm_auto best after 295 candidates); blocker: target hoists the pivot-copy loads (tmp at 0x54..) above the stores to *first at 0x38..0x40 in the swap; MSVC keeps source order.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_rec44_unguarded_partition_88186170=0x88186170 --context src/xbox360/pp1_pool_primer.c --flags /Oc */
/* std::sort helper for 0x44-byte records ordered by descending int key at +0x20:
 * unguarded partition around a pivot passed by value (cont, r8). */
typedef unsigned char u8;
typedef struct ContRec44 {
    int w00, w04, w08, w0c, w10, w14, w18, w1c;
    int key;      /* +0x20 */
    int w24, w28;
    u8 b2c, b2d, b2e, b2f;
    int w30, w34, w38, w3c, w40;
} ContRec44;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, unsigned int n);
#else
#include <string.h>
#define __forceinline inline
#endif

static __forceinline void rec44_assign(ContRec44 *d, const ContRec44 *o)
{
    d->w00 = o->w00; d->w04 = o->w04; d->w08 = o->w08; d->w0c = o->w0c; d->w10 = o->w10; d->w14 = o->w14; d->w18 = o->w18; d->w1c = o->w1c;
    d->key = o->key; d->w24 = o->w24; d->w28 = o->w28;
    d->b2c = o->b2c; d->b2d = o->b2d; d->b2e = o->b2e; d->b2f = o->b2f;
    d->w30 = o->w30; d->w34 = o->w34; d->w38 = o->w38; d->w3c = o->w3c; d->w40 = o->w40;
}
static __inline int rec44_greater(const ContRec44 *a, const ContRec44 *b) { return a->key > b->key; }

/* 0x88186170 */
ContRec44 *ts4_rec44_unguarded_partition_88186170(ContRec44 *first, ContRec44 *last, ContRec44 pivot)
{
    for (;;) {
        ContRec44 tmp;
        while (rec44_greater(first, &pivot))
            ++first;
        --last;
        while (rec44_greater(&pivot, last))
            --last;
        if (!(first < last))
            return first;
        memcpy(&tmp, first, sizeof tmp);
        first->w00 = last->w00;
        first->w04 = last->w04;
        first->w08 = last->w08;
        first->w0c = last->w0c;
        first->w10 = last->w10;
        first->w14 = last->w14;
        first->w18 = last->w18;
        first->w1c = last->w1c;
        first->key = last->key;
        first->w24 = last->w24;
        first->w28 = last->w28;
        first->b2c = last->b2c;
        first->b2d = last->b2d;
        first->b2e = last->b2e;
        first->b2f = last->b2f;
        first->w30 = last->w30;
        first->w34 = last->w34;
        first->w38 = last->w38;
        first->w3c = last->w3c;
        first->w40 = last->w40;
        last->w00 = tmp.w00;
        last->w04 = tmp.w04;
        last->w08 = tmp.w08;
        last->w0c = tmp.w0c;
        last->w10 = tmp.w10;
        last->w14 = tmp.w14;
        last->w18 = tmp.w18;
        last->w1c = tmp.w1c;
        last->key = tmp.key;
        last->w24 = tmp.w24;
        last->w28 = tmp.w28;
        last->b2c = tmp.b2c;
        last->b2d = tmp.b2d;
        last->b2e = tmp.b2e;
        last->b2f = tmp.b2f;
        last->w30 = tmp.w30;
        last->w34 = tmp.w34;
        last->w38 = tmp.w38;
        last->w3c = tmp.w3c;
        last->w40 = tmp.w40;
        ++first;
    }
}
