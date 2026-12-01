/* Q5S eng r9: STLport vector<12-byte {u32 x3}>::operator= (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngWord3 { unsigned int a, b, c; } Q5sEngWord3;
typedef struct Q5sEngWord3Vector { Q5sEngWord3 *first; Q5sEngWord3 *last; Q5sEngWord3 *end; } Q5sEngWord3Vector;
Q5sEngWord3 *ts4_if_call_seq_u32_lbl_88D45B38_88263C98(void *alloc, unsigned int n);
void ts4_destroy_owned_object(void *p);

static __inline Q5sEngWord3 *q5s_word3_ucopy(const Q5sEngWord3 *first, const Q5sEngWord3 *last, Q5sEngWord3 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngWord3 *q5s_word3_copy(const Q5sEngWord3 *first, const Q5sEngWord3 *last, Q5sEngWord3 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first; ++dest;
    }
    return dest;
}
static __inline unsigned int q5s_word3_size(const Q5sEngWord3Vector *v) { return v->last - v->first; }
static __inline Q5sEngWord3 *q5s_word3_allocate_and_copy(Q5sEngWord3Vector *v, unsigned int n, const Q5sEngWord3 *first, const Q5sEngWord3 *last)
{
    Q5sEngWord3 *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_88263C98(&v->end, n) : 0;
    const Q5sEngWord3 *it = first;
    for (; it != last; ++it) {
        Q5sEngWord3 *cur = (Q5sEngWord3 *)((char *)it + ((char *)r - (char *)first));
        if (cur) *cur = *it;
    }
    return r;
}

/* 0x88218FE0: vector::operator=: reallocate+copy when larger than capacity, else assign live part and construct the rest; returns self */
Q5sEngWord3Vector *ts4_vector_word3_assign_88218FE0(Q5sEngWord3Vector *v, const Q5sEngWord3Vector *x)
{
    if (x != v) {
        unsigned int xlen = q5s_word3_size(x);
        if (xlen > (unsigned int)(v->end - v->first)) {
            Q5sEngWord3 *tmp = q5s_word3_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5s_word3_size(v) >= xlen) {
            q5s_word3_copy(x->first, x->last, v->first);
        } else {
            q5s_word3_copy(x->first, x->first + q5s_word3_size(v), v->first);
            q5s_word3_ucopy(x->first + q5s_word3_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
