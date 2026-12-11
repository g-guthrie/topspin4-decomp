/* Swing_DLL.xex 0x8817ADC8: STLport vector<0x60-byte record>::operator= (cont). The record is 8-byte aligned
 * and declared 16-byte aligned (that makes each copy an inline twelve-doubleword ldu/stdu loop, not memcpy). Reallocate+copy when the source is larger than the capacity, else assign
 * the live part and construct the rest; returns self.
 * Sister: q5s_eng_r9_word3_vector_assign.c (12-byte elements). */
#ifndef _MSC_VER
#define __forceinline inline
#define Q5F1G_ALIGN16 __attribute__((aligned(16)))
#else
#define Q5F1G_ALIGN16 __declspec(align(16))
#endif
typedef Q5F1G_ALIGN16 struct Q5f1gRec60 { unsigned long long q[12]; } Q5f1gRec60;
typedef struct Q5f1gRec60Vector { Q5f1gRec60 *first; Q5f1gRec60 *last; Q5f1gRec60 *end; } Q5f1gRec60Vector;
Q5f1gRec60 *ts4_if_call_seq_u32_lbl_88D45B38_88178B78(void *alloc, unsigned int n);
void ts4_destroy_owned_object(void *p);

static __forceinline Q5f1gRec60 *q5f1g_rec60_ucopy(const Q5f1gRec60 *first, const Q5f1gRec60 *last, Q5f1gRec60 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline Q5f1gRec60 *q5f1g_rec60_copy(const Q5f1gRec60 *first, const Q5f1gRec60 *last, Q5f1gRec60 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first; ++dest;
    }
    return dest;
}
static __forceinline unsigned int q5f1g_rec60_size(const Q5f1gRec60Vector *v) { return v->last - v->first; }
static __forceinline Q5f1gRec60 *q5f1g_rec60_allocate_and_copy(Q5f1gRec60Vector *v, unsigned int n, const Q5f1gRec60 *first, const Q5f1gRec60 *last)
{
    Q5f1gRec60 *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_88178B78(&v->end, n) : 0;
    const Q5f1gRec60 *it = first;
    for (; it != last; ++it) {
        Q5f1gRec60 *cur = (Q5f1gRec60 *)((char *)it + ((char *)r - (char *)first));
        if (cur) *cur = *it;
    }
    return r;
}

Q5f1gRec60Vector *ts4_vector_rec60_assign_8817ADC8(Q5f1gRec60Vector *v, const Q5f1gRec60Vector *x)
{
    if (x != v) {
        unsigned int xlen = q5f1g_rec60_size(x);
        if (xlen > (unsigned int)(v->end - v->first)) {
            Q5f1gRec60 *tmp = q5f1g_rec60_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5f1g_rec60_size(v) >= xlen) {
            q5f1g_rec60_copy(x->first, x->last, v->first);
        } else {
            q5f1g_rec60_copy(x->first, x->first + q5f1g_rec60_size(v), v->first);
            q5f1g_rec60_ucopy(x->first + q5f1g_rec60_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
