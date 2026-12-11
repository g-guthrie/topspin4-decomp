/* Swing_DLL.xex 0x881A8318: std::vector<0x28-byte ten-float frame>::_M_fill_insert (STLport shape): insert n
 * copies of *x before pos, in place when capacity allows, else through the reallocating insert 0x881A93A8.
 * Sister of q5f1j_eng_rec12vec_fill_insert.c; here copy_backward (0x881A9E98) and std::fill (0x881A98F0) are both
 * out of line and construction is a whole-struct assignment (ten-word lwzu/stwu loop). Plain route, /Oc. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1jF10 { float v[10]; } Q5f1jF10;
typedef struct Q5f1jF10Vec { Q5f1jF10 *first; Q5f1jF10 *last; Q5f1jF10 *end; } Q5f1jF10Vec;
extern void ts4_vector_realloc_insert_881A93A8(Q5f1jF10Vec *v, Q5f1jF10 *where, const Q5f1jF10 *val, u32 n);
extern Q5f1jF10 *ts4_f10_copy_backward_881A9E98(Q5f1jF10 *first, Q5f1jF10 *last, Q5f1jF10 *result);
extern void fn_881A98F0(Q5f1jF10 *first, Q5f1jF10 *last, const Q5f1jF10 *val);

static __forceinline Q5f1jF10 *q5f1jf_ucopy(Q5f1jF10 *first, Q5f1jF10 *last, Q5f1jF10 *dest)
{
    Q5f1jF10 *cur = dest;
    for (; first != last; ++cur, ++first)
        if (cur) *cur = *first;
    return cur;
}
static __forceinline void q5f1jf_ufill_n(Q5f1jF10 *dest, u32 n, const Q5f1jF10 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
void ts4_f10vec_fill_insert_881A8318(Q5f1jF10Vec *self, Q5f1jF10 *pos, u32 n, const Q5f1jF10 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1jF10 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1jF10 *old_finish = self->last;
            if (elems_after > n) {
                q5f1jf_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                ts4_f10_copy_backward_881A9E98(pos, old_finish - n, old_finish);
                fn_881A98F0(pos, pos + n, &x_copy);
            } else {
                q5f1jf_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1jf_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                fn_881A98F0(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_881A93A8(self, pos, x, n);
        }
    }
}
