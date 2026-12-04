/* nearmiss: 96 off (0x1dc vs 0x1d4); blocker: same as 0x8817AC40 - the uninitialized-copy loop walks the source pointer with dest = first + (tmp - x->first) and an add. null test in the target; ours walks dest. A counted-n ucopy was worse.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_rec28_vec_assign_8817AFC0=0x8817AFC0 --flags /Oc --context src/xbox360/fk2_001.c --context 'flags(/Ob1):src/xbox360/cx26_core_b.c' --context src/xbox360/pp1_pool_primer.c --include ts4_if_call_seq_u32_lbl_88D45B38_88278A68 --include ts4_destroy_owned_object */
/* STLport vector<0x1C-byte record>::operator= (cont, r8). */
#ifndef _MSC_VER
#define __declspec(x)
#define __forceinline inline
#endif
typedef struct ContPair8 { int w[7]; } ContPair8;
typedef struct ContPair8Vec { ContPair8 *first; ContPair8 *last; ContPair8 *end; } ContPair8Vec;
ContPair8 *ts4_if_call_seq_u32_lbl_88D45B38_88278A68(ContPair8 **owner, unsigned int n);
void ts4_destroy_owned_object(void *p);

static __inline ContPair8 *pair8_ucopy(const ContPair8 *first, const ContPair8 *last, ContPair8 *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) *dest = *first;
    return dest;
}
static __inline ContPair8 *pair8_copy(const ContPair8 *first, const ContPair8 *last, ContPair8 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}

static __forceinline ContPair8 *pair8_allocate_and_copy(ContPair8Vec *s, unsigned int n, const ContPair8 *first, const ContPair8 *last)
{
    ContPair8 *result = n ? ts4_if_call_seq_u32_lbl_88D45B38_88278A68(&s->end, n) : 0;
    pair8_ucopy(first, last, result);
    return result;
}

/* 0x8817AFC0 */
ContPair8Vec *ts4_rec28_vec_assign_8817AFC0(ContPair8Vec *s, const ContPair8Vec *x)
{
    if (x != s) {
        const unsigned int xlen = x->last - x->first;
        if (xlen > (unsigned int)(s->end - s->first)) {
            ContPair8 *tmp = pair8_allocate_and_copy(s, xlen, x->first, x->last);
            ts4_destroy_owned_object(s->first);
            s->first = tmp;
            s->end = tmp + xlen;
        } else if ((unsigned int)(s->last - s->first) >= xlen) {
            pair8_copy(x->first, x->last, s->first);
        } else {
            pair8_copy(x->first, x->first + (s->last - s->first), s->first);
            pair8_ucopy(x->first + (s->last - s->first), x->last, s->last);
        }
        s->last = s->first + xlen;
    }
    return s;
}
