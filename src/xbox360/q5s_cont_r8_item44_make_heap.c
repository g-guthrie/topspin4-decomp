/* std::make_heap for 0x44-byte items ordered by descending key (+0x20): STLport form with the
 * adjust-heap hole descent inlined and the final sift-up through ts4_item44_push_heap_88187508 (cont, r8). */
typedef struct Ts4SortItem44 {
    unsigned int w[8];
    int key;            /* +0x20 */
    unsigned int w24, w28;
    unsigned char b[4]; /* +0x2C */
    unsigned int v[5];  /* +0x30 */
} Ts4SortItem44;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, unsigned int n);
#else
#include <string.h>
#define __forceinline inline
#endif
void ts4_item44_push_heap_88187508(Ts4SortItem44 *first, int hole, int top, Ts4SortItem44 val);

static __inline void item44_assign(Ts4SortItem44 *d, const Ts4SortItem44 *s)
{
    int i;
    for (i = 0; i < 8; ++i) d->w[i] = s->w[i];
    d->key = s->key;
    d->w24 = s->w24;
    d->w28 = s->w28;
    for (i = 0; i < 4; ++i) d->b[i] = s->b[i];
    for (i = 0; i < 5; ++i) d->v[i] = s->v[i];
}

static __forceinline void item44_adjust_heap(Ts4SortItem44 *first, int hole, int bottom, Ts4SortItem44 val)
{
    int top = hole;
    int idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (first[idx].key > first[idx - 1].key)
            --idx;
        item44_assign(&first[hole], &first[idx]);
        hole = idx;
    }
    if (idx == bottom) {
        item44_assign(&first[hole], &first[idx - 1]);
        hole = idx - 1;
    }
    ts4_item44_push_heap_88187508(first, hole, top, val);
}

/* 0x88187130 */
void ts4_item44_make_heap_88187130(Ts4SortItem44 *first, Ts4SortItem44 *last)
{
    int len = (int)(last - first);
    int parent = (len - 2) / 2;
    for (;;) {
        Ts4SortItem44 val;
        memcpy(&val, first + parent, sizeof val);
        item44_adjust_heap(first, parent, len, val);
        if (parent == 0)
            return;
        parent--;
    }
}
