/* Top Spin 4 (Xbox 360): STLport vector<{u16,u16,u16}>::_M_fill_insert; range copies are memmove (fn_88562DC0), uninitialized fill becomes first-item store + _blkmov. Plain route. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Q5sEngU16Triple { u16 a, b, c; } Q5sEngU16Triple;
typedef struct Q5sEngU16TripleVec { Q5sEngU16Triple *first; Q5sEngU16Triple *last; Q5sEngU16Triple *end; } Q5sEngU16TripleVec;
extern void ts4_vector_realloc_insert_881A9298(Q5sEngU16TripleVec *v, Q5sEngU16Triple *where, const Q5sEngU16Triple *val, unsigned n);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);

static __inline void q5s_u16triple_ucopy(Q5sEngU16Triple *first, Q5sEngU16Triple *last, Q5sEngU16Triple *dest)
{
    if (last != first)
        fn_88562DC0(dest, first, (u32)((char *)last - (char *)first));
}
static __inline void q5s_u16triple_copy_backward(Q5sEngU16Triple *first, Q5sEngU16Triple *last, Q5sEngU16Triple *result)
{
    int n = (int)((char *)last - (char *)first);
    if (n > 0)
        fn_88562DC0((char *)result - n, first, (u32)n);
}
static __inline void q5s_u16triple_fill(Q5sEngU16Triple *first, Q5sEngU16Triple *last, Q5sEngU16Triple x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline void q5s_u16triple_ufill_n(Q5sEngU16Triple *dest, u32 n, const Q5sEngU16Triple *x)
{
    for (; n > 0; --n, ++dest)
        *dest = *x;
}

/* 0x881A8148: vector<u16 triple>::insert(pos, n, x) */
void ts4_vector_u16triple_insert_n_881A8148(Q5sEngU16TripleVec *self, Q5sEngU16Triple *pos, u32 n, const Q5sEngU16Triple *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5sEngU16Triple x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5sEngU16Triple *old_finish = self->last;
            if (elems_after > n) {
                q5s_u16triple_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5s_u16triple_copy_backward(pos, old_finish - n, old_finish);
                q5s_u16triple_fill(pos, pos + n, x_copy);
            } else {
                q5s_u16triple_ufill_n(self->last, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5s_u16triple_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5s_u16triple_fill(pos, old_finish, x_copy);
            }
        } else {
            ts4_vector_realloc_insert_881A9298(self, pos, x, n);
        }
    }
}
