/* Swing_DLL.xex 0x8817F9C8: std::vector<12-byte three-word item>::_M_fill_insert (STLport shape): insert n copies
 * of *x before pos, in place when capacity allows, else through the reallocating insert 0x88182180.
 * Clone of q5f2c_cont_item16vec_fill_insert.c. Codegen note: the uninitialized copy walks a named cursor copy of
 * dest (with dest itself the n*12 temp lands one instruction late, 3 off). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1hTriple { u32 a, b, c; } Q5f1hTriple;
typedef struct Q5f1hTripleVec { Q5f1hTriple *first; Q5f1hTriple *last; Q5f1hTriple *end; } Q5f1hTripleVec;
extern void ts4_vector_realloc_insert_88182180(Q5f1hTripleVec *v, Q5f1hTriple *where, const Q5f1hTriple *val, u32 n);

static __forceinline Q5f1hTriple *q5f1ht_ucopy(Q5f1hTriple *first, Q5f1hTriple *last, Q5f1hTriple *dest)
{
    Q5f1hTriple *cur = dest;
    for (; first != last; ++cur, ++first)
        if (cur) { cur->a = first->a; cur->b = first->b; cur->c = first->c; }
    return cur;
}
static __forceinline void q5f1ht_ufill_n(Q5f1hTriple *dest, u32 n, const Q5f1hTriple *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1ht_copy_backward(Q5f1hTriple *first, Q5f1hTriple *last, Q5f1hTriple *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1ht_fill(Q5f1hTriple *first, Q5f1hTriple *last, const Q5f1hTriple *val)
{
    for (; first != last; ++first) { first->a = val->a; first->b = val->b; first->c = val->c; }
}
void ts4_triplevec_fill_insert_8817F9C8(Q5f1hTripleVec *self, Q5f1hTriple *pos, u32 n, const Q5f1hTriple *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1hTriple x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1hTriple *old_finish = self->last;
            if (elems_after > n) {
                q5f1ht_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1ht_copy_backward(pos, old_finish - n, old_finish);
                q5f1ht_fill(pos, pos + n, &x_copy);
            } else {
                q5f1ht_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1ht_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1ht_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88182180(self, pos, x, n);
        }
    }
}
