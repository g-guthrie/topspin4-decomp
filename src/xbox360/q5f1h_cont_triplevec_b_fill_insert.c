/* Swing_DLL.xex 0x88163390: std::vector<12-byte three-word item>::_M_fill_insert (STLport shape): insert n copies
 * of *x before pos, in place when capacity allows, else through the reallocating insert 0x88280708 (skip_tail 0).
 * Clone of q5f2c_cont_item16vec_fill_insert.c. Codegen note: the uninitialized copy walks a named cursor copy of
 * dest (with dest itself the n*12 temp lands one instruction late, 3 off). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1hTripleB { u32 a, b, c; } Q5f1hTripleB;
typedef struct Q5f1hTripleBVec { Q5f1hTripleB *first; Q5f1hTripleB *last; Q5f1hTripleB *end; } Q5f1hTripleBVec;
extern void ts4_vector_realloc_insert_88280708(Q5f1hTripleBVec *v, Q5f1hTripleB *where, const Q5f1hTripleB *val, u32 n, unsigned char skip_tail);

static __forceinline Q5f1hTripleB *q5f1htb_ucopy(Q5f1hTripleB *first, Q5f1hTripleB *last, Q5f1hTripleB *dest)
{
    Q5f1hTripleB *cur = dest;
    for (; first != last; ++cur, ++first)
        if (cur) { cur->a = first->a; cur->b = first->b; cur->c = first->c; }
    return cur;
}
static __forceinline void q5f1htb_ufill_n(Q5f1hTripleB *dest, u32 n, const Q5f1hTripleB *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1htb_copy_backward(Q5f1hTripleB *first, Q5f1hTripleB *last, Q5f1hTripleB *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1htb_fill(Q5f1hTripleB *first, Q5f1hTripleB *last, const Q5f1hTripleB *val)
{
    for (; first != last; ++first) { first->a = val->a; first->b = val->b; first->c = val->c; }
}
void ts4_triplevec_b_fill_insert_88163390(Q5f1hTripleBVec *self, Q5f1hTripleB *pos, u32 n, const Q5f1hTripleB *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1hTripleB x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1hTripleB *old_finish = self->last;
            if (elems_after > n) {
                q5f1htb_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1htb_copy_backward(pos, old_finish - n, old_finish);
                q5f1htb_fill(pos, pos + n, &x_copy);
            } else {
                q5f1htb_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1htb_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1htb_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88280708(self, pos, x, n, 0);
        }
    }
}
