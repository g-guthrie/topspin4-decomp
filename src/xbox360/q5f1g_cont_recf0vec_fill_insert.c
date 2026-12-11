/* Swing_DLL.xex 0x881812F8: std::vector<0xF0-byte record>::_M_fill_insert (STLport shape): insert n copies of *x
 * before pos, in place when capacity allows (every element copy is a whole-record memcpy; the placement
 * copies are guarded by the null test), else through the reallocating insert 0x88182918.
 * Same shape as q5f2c_cont_item16vec_fill_insert.c (the first uninitialized copy reads self->last again). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1gRecF0 { unsigned char w[0xF0]; } Q5f1gRecF0;
typedef struct Q5f1gRecF0Vec { Q5f1gRecF0 *first; Q5f1gRecF0 *last; Q5f1gRecF0 *end; } Q5f1gRecF0Vec;
extern void ts4_vector_realloc_insert_88182918(Q5f1gRecF0Vec *v, Q5f1gRecF0 *where, const Q5f1gRecF0 *val, u32 n);

static __forceinline Q5f1gRecF0 *q5f1gf0_ucopy(Q5f1gRecF0 *first, Q5f1gRecF0 *last, Q5f1gRecF0 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline void q5f1gf0_ufill_n(Q5f1gRecF0 *dest, u32 n, const Q5f1gRecF0 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1gf0_copy_backward(Q5f1gRecF0 *first, Q5f1gRecF0 *last, Q5f1gRecF0 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1gf0_fill(Q5f1gRecF0 *first, Q5f1gRecF0 *last, const Q5f1gRecF0 *val)
{
    for (; first != last; ++first) *first = *val;
}
void ts4_recf0vec_fill_insert_881812F8(Q5f1gRecF0Vec *self, Q5f1gRecF0 *pos, u32 n, const Q5f1gRecF0 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1gRecF0 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1gRecF0 *old_finish = self->last;
            if (elems_after > n) {
                q5f1gf0_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1gf0_copy_backward(pos, old_finish - n, old_finish);
                q5f1gf0_fill(pos, pos + n, &x_copy);
            } else {
                q5f1gf0_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1gf0_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1gf0_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88182918(self, pos, x, n);
        }
    }
}
