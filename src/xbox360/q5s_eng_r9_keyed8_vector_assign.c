/* Q5S eng r9: vector<8-byte {u32, u16, u8, u8}> copy assignment (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngKeyed8 { unsigned int a; unsigned short b; unsigned char c, d; } Q5sEngKeyed8;
typedef struct Q5sEngKeyed8Vector { Q5sEngKeyed8 *first; Q5sEngKeyed8 *last; Q5sEngKeyed8 *end; } Q5sEngKeyed8Vector;
Q5sEngKeyed8 *ts4_if_call_seq_u32_lbl_88D45B38_88263C38(void *alloc, unsigned int n);
void ts4_destroy_owned_object(void *p);

static __inline Q5sEngKeyed8 *q5s_keyed8_ucopy(const Q5sEngKeyed8 *first, const Q5sEngKeyed8 *last, Q5sEngKeyed8 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngKeyed8 *q5s_keyed8_copy(const Q5sEngKeyed8 *first, const Q5sEngKeyed8 *last, Q5sEngKeyed8 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        dest->a = first->a;
        dest->b = first->b;
        dest->c = first->c;
        dest->d = first->d;
        ++first; ++dest;
    }
    return dest;
}
static __inline unsigned int q5s_keyed8_size(const Q5sEngKeyed8Vector *v) { return v->last - v->first; }
static __inline Q5sEngKeyed8 *q5s_keyed8_allocate_and_copy(Q5sEngKeyed8Vector *v, unsigned int n, const Q5sEngKeyed8 *first, const Q5sEngKeyed8 *last)
{
    Q5sEngKeyed8 *r = n ? ts4_if_call_seq_u32_lbl_88D45B38_88263C38(&v->end, n) : 0;
    const Q5sEngKeyed8 *it = first;
    for (; it != last; ++it) {
        Q5sEngKeyed8 *cur = (Q5sEngKeyed8 *)((char *)it + ((char *)r - (char *)first));
        if (cur) *cur = *it;
    }
    return r;
}

/* 0x881A7E30: STLport vector::operator=: construction copies the item as two words, assignment is member-wise; reallocates through the direct allocator 0x88263C38 when x is larger than the capacity; returns self. */
Q5sEngKeyed8Vector *ts4_vector_keyed8_assign_881A7E30(Q5sEngKeyed8Vector *v, const Q5sEngKeyed8Vector *x)
{
    if (x != v) {
        unsigned int xlen = q5s_keyed8_size(x);
        if (xlen > (unsigned int)(v->end - v->first)) {
            Q5sEngKeyed8 *tmp = q5s_keyed8_allocate_and_copy(v, xlen, x->first, x->last);
            ts4_destroy_owned_object(v->first);
            v->first = tmp;
            v->end = tmp + xlen;
        } else if (q5s_keyed8_size(v) >= xlen) {
            q5s_keyed8_copy(x->first, x->last, v->first);
        } else {
            q5s_keyed8_copy(x->first, x->first + q5s_keyed8_size(v), v->first);
            q5s_keyed8_ucopy(x->first + q5s_keyed8_size(v), x->last, v->last);
        }
        v->last = v->first + xlen;
    }
    return v;
}
