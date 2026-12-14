/* Move the heap root to dest and restore the remaining [first, last)
 * range using the replacement item passed by value. */
typedef struct Ts4SortItem44 {
    unsigned int w[8];
    int key;            /* +0x20 */
    unsigned int w24, w28;
    unsigned char b[4]; /* +0x2C */
    unsigned int v[5];  /* +0x30 */
} Ts4SortItem44;

void ts4_get_u32_off0_88185EB8(Ts4SortItem44 *d, const Ts4SortItem44 *s);

/* Empty ordering functor (passed by value as one byte): a orders before b when a.key > b.key. */
typedef struct Ts4Item44Less { char unused; } Ts4Item44Less;

void ts4_item44_adjust_heap_88187378(Ts4SortItem44 *first, int hole, int bottom, Ts4SortItem44 val, Ts4Item44Less pred);

void ts4_item44_pop_heap_88186D48(Ts4SortItem44 *first, Ts4SortItem44 *last, Ts4SortItem44 *dest, Ts4SortItem44 val, Ts4Item44Less pred)
{
    ts4_get_u32_off0_88185EB8(dest, first);
    ts4_item44_adjust_heap_88187378(first, 0, (int)(last - first), val, pred);
}
