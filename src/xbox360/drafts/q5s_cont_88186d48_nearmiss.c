/* nearmiss: 5 off (prologue scheduling only: target does `mr r25,r4` before the first `std r6` home store and
 * `mr r26,r3` after it; we emit them after). Concrete blocker: the parameter-homing order follows the
 * original declaration, which is not yet known (tried: precomputed count, aliased first, an extra
 * Dinkumware `_Diff *` tag param, perm_auto 120 candidates). Odds improve when another _Pop_heap
 * instance in the binary is matched.
 * 0x88186D48: _Pop_heap for Ts4SortItem44 (see q5s_cont_r6_item44_sort.c). The one-byte predicate
 * after val is required (target copies it with lbz/stb 0x13f -> 0x7f).
 * check: python3 tools/fn_check_ltcg.py <this> ts4_item44_pop_heap_88186D48=0x88186D48 --flags /Oc
 *   --include ts4_get_u32_off0_88185EB8 --include ts4_item44_adjust_heap_88187378
 *   --context 'flags(/Ob1):src/xbox360/fk_001.c' --context src/xbox360/pp1_pool_primer.c
 * (--include of adjust_heap keeps LTCG from dropping its constant hole argument.) */
typedef struct Ts4SortItem44 {
    unsigned int w[8];
    int key;            /* +0x20 */
    unsigned int w24, w28;
    unsigned char b[4]; /* +0x2C */
    unsigned int v[5];  /* +0x30 */
} Ts4SortItem44;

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


/* Empty ordering functor (passed by value as one byte): a orders before b when a.key > b.key. */
typedef struct Ts4Item44Less { char unused; } Ts4Item44Less;

void ts4_item44_push_heap_88187508(Ts4SortItem44 *first, int hole, int top, Ts4SortItem44 val)
{
    int idx;
    for (idx = (hole - 1) / 2; hole > top && first[idx].key > val.key; idx = (hole - 1) / 2) {
        item44_assign(&first[hole], &first[idx]);
        hole = idx;
    }
    ts4_get_u32_off0_88185EB8(&first[hole], &val);
}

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

void ts4_item44_pop_heap_88186D48(Ts4SortItem44 *first, Ts4SortItem44 *last, Ts4SortItem44 *dest, Ts4SortItem44 val, Ts4Item44Less pred)
{
    ts4_get_u32_off0_88185EB8(dest, first);
    ts4_item44_adjust_heap_88187378(first, 0, (int)(last - first), val, pred);
}
