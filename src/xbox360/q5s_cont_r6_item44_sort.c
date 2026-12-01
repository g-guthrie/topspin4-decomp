/* Sorting helpers for 0x44-byte items ordered by descending key (+0x20): Dinkumware-style
 * _Unguarded_insert / _Insertion_sort / _Push_heap / _Adjust_heap instantiated on a plain struct.
 * Items are passed by value. Moves inside loops use the inlined memberwise assignment (word, byte
 * and word groups); single moves outside loops call the out-of-line assignment 0x88185EB8.
 * (The matching _Pop_heap 0x88186D48 is in drafts/q5s_cont_88186d48_nearmiss.c.) */
#ifdef _MSC_VER
#define TS4_FORCEINLINE static __forceinline
#else
#define TS4_FORCEINLINE static inline
#endif

typedef struct Ts4SortItem44 {
    unsigned int w[8];
    int key;            /* +0x20 */
    unsigned int w24, w28;
    unsigned char b[4]; /* +0x2C */
    unsigned int v[5];  /* +0x30 */
} Ts4SortItem44;

/* Out-of-line memberwise assignment (*d = *s). */
void ts4_get_u32_off0_88185EB8(Ts4SortItem44 *d, const Ts4SortItem44 *s);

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

TS4_FORCEINLINE Ts4SortItem44 *item44_copy_backward(Ts4SortItem44 *first, Ts4SortItem44 *last, Ts4SortItem44 *dest)
{
    int n;
    for (n = (int)(last - first); 0 < n; --n)
        item44_assign(--dest, --last);
    return dest;
}

/* 0x88186DE0: shift larger-ordered predecessors up until val fits (caller guarantees a sentinel). */
void ts4_item44_unguarded_insert_88186DE0(Ts4SortItem44 *last, Ts4SortItem44 val)
{
    Ts4SortItem44 *next = last - 1;
    while (val.key > next->key) {
        item44_assign(last, next);
        last = next;
        --next;
    }
    ts4_get_u32_off0_88185EB8(last, &val);
}

/* 0x88186348: insertion sort of [first, last). */
void ts4_item44_insertion_sort_88186348(Ts4SortItem44 *first, Ts4SortItem44 *last)
{
    Ts4SortItem44 *next;
    if (first == last)
        return;
    for (next = first + 1; next != last; ++next) {
        Ts4SortItem44 val = *next;
        if (val.key > first->key) {
            item44_copy_backward(first, next, next + 1);
            ts4_get_u32_off0_88185EB8(first, &val);
        } else {
            ts4_item44_unguarded_insert_88186DE0(next, val);
        }
    }
}

/* 0x88187508: sift val up from hole towards top. "hole > top" (not "top < hole") gives the cmpw order. */
void ts4_item44_push_heap_88187508(Ts4SortItem44 *first, int hole, int top, Ts4SortItem44 val)
{
    int idx;
    for (idx = (hole - 1) / 2; hole > top && first[idx].key > val.key; idx = (hole - 1) / 2) {
        item44_assign(&first[hole], &first[idx]);
        hole = idx;
    }
    ts4_get_u32_off0_88185EB8(&first[hole], &val);
}

/* Empty ordering functor (passed by value as one byte). */
typedef struct Ts4Item44Less { char unused; } Ts4Item44Less;

/* 0x88187378: move the hole down to a leaf, then push val back up. The bottom-child case must index
 * through idx (== bottom), not bottom, or bottom stays live in a saved register. */
void ts4_item44_adjust_heap_88187378(Ts4SortItem44 *first, int hole, int bottom, Ts4SortItem44 val, Ts4Item44Less pred)
{
    int top = hole;
    int idx = 2 * hole + 2;
    (void)pred;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (first[idx].key > first[idx - 1].key)
            --idx;
        item44_assign(&first[hole], &first[idx]);
        hole = idx;
    }
    if (idx == bottom) {
        ts4_get_u32_off0_88185EB8(&first[hole], &first[idx - 1]);
        hole = idx - 1;
    }
    ts4_item44_push_heap_88187508(first, hole, top, val);
}
