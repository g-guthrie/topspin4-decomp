/* Swing_DLL.xex 0x88171A38: STLport vector<16-byte four-word item>::operator= (cont). Reallocate+copy when the
 * source is larger than the capacity, else assign the live part and construct the rest; returns self.
 * Clone of q5f1g_cont_rec60_vector_assign.c. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5f1hWord4 { u32 a, b, c, d; } Q5f1hWord4;
typedef struct Q5f1hWord4Vector { Q5f1hWord4 *first; Q5f1hWord4 *last; Q5f1hWord4 *end; } Q5f1hWord4Vector;
Q5f1hWord4 *ts4_if_call_seq_u32_lbl_88D45B38_8827A758(Q5f1hWord4 **alloc, u32 n);
void ts4_destroy_owned_object(void *p);

static __forceinline Q5f1hWord4 *q5f1h_word4_ucopy(const Q5f1hWord4 *first, const Q5f1hWord4 *last, Q5f1hWord4 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline Q5f1hWord4 *q5f1h_word4_copy(const Q5f1hWord4 *first, const Q5f1hWord4 *last, Q5f1hWord4 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first; ++dest;
    }
    return dest;
}
static __forceinline u32 q5f1h_word4_size(const Q5f1hWord4Vector *v) { return v->last - v->first; }
static __forceinline Q5f1hWord4 *q5f1h_word4_allocate_and_copy(Q5f1hWord4Vector *v, u32 n, const Q5f1hWord4 *first, const Q5f1hWord4 *last)
{
    Q5f1hWord4 *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_8827A758(&v->end, n) : 0;
    const Q5f1hWord4 *it = first;
    for (; it != last; ++it) {
        Q5f1hWord4 *cur = (Q5f1hWord4 *)((char *)it + ((char *)r - (char *)first));
        if (cur) *cur = *it;
    }
    return r;
}

Q5f1hWord4Vector *ts4_vector_word4_assign_88171A38(Q5f1hWord4Vector *v, const Q5f1hWord4Vector *x)
{
    if (x != v) {
        u32 xlen = q5f1h_word4_size(x);
        if (xlen > (u32)(v->end - v->first)) {
            Q5f1hWord4 *tmp = q5f1h_word4_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5f1h_word4_size(v) >= xlen) {
            q5f1h_word4_copy(x->first, x->last, v->first);
        } else {
            q5f1h_word4_copy(x->first, x->first + q5f1h_word4_size(v), v->first);
            q5f1h_word4_ucopy(x->first + q5f1h_word4_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
