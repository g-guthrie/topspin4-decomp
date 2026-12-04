/* Q5S eng r9: vector<8-byte {u16 x4}> copy assignment (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngU16Quad { unsigned short a, b, c, d; } Q5sEngU16Quad;
typedef struct Q5sEngU16QuadVector { Q5sEngU16Quad *first; Q5sEngU16Quad *last; Q5sEngU16Quad *end; } Q5sEngU16QuadVector;
Q5sEngU16Quad *ts4_if_call_seq_u32_lbl_88D45B38_881A9890(void *alloc, unsigned int n);
void ts4_destroy_owned_object(void *p);

static __inline Q5sEngU16Quad *q5s_u16quad_ucopy(const Q5sEngU16Quad *first, const Q5sEngU16Quad *last, Q5sEngU16Quad *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngU16Quad *q5s_u16quad_copy(const Q5sEngU16Quad *first, const Q5sEngU16Quad *last, Q5sEngU16Quad *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first; ++dest;
    }
    return dest;
}
static __inline unsigned int q5s_u16quad_size(const Q5sEngU16QuadVector *v) { return v->last - v->first; }
static __inline Q5sEngU16Quad *q5s_u16quad_allocate_and_copy(Q5sEngU16QuadVector *v, unsigned int n, const Q5sEngU16Quad *first, const Q5sEngU16Quad *last)
{
    Q5sEngU16Quad *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_881A9890(&v->end, n) : 0;
    const Q5sEngU16Quad *it = first;
    for (; it != last; ++it) {
        Q5sEngU16Quad *cur = (Q5sEngU16Quad *)((char *)it + ((char *)r - (char *)first));
        if (cur) *cur = *it;
    }
    return r;
}

/* 0x881A7C88: STLport vector::operator=: reallocate and copy when x is larger than the capacity (dest addressed as source + byte delta), else assign over the live part and construct the rest; returns self. */
Q5sEngU16QuadVector *ts4_vector_u16quad_assign_881A7C88(Q5sEngU16QuadVector *v, const Q5sEngU16QuadVector *x)
{
    if (x != v) {
        unsigned int xlen = q5s_u16quad_size(x);
        if (xlen > (unsigned int)(v->end - v->first)) {
            Q5sEngU16Quad *tmp = q5s_u16quad_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5s_u16quad_size(v) >= xlen) {
            q5s_u16quad_copy(x->first, x->last, v->first);
        } else {
            q5s_u16quad_copy(x->first, x->first + q5s_u16quad_size(v), v->first);
            q5s_u16quad_ucopy(x->first + q5s_u16quad_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
