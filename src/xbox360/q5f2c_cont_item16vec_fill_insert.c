/* Swing_DLL.xex 0x8817FBB8: std::vector<16-byte item>::_M_fill_insert (STLport shape): insert n copies of *x
 * before pos, in place when capacity allows (placement copies guarded by the null test, copy_backward and
 * fill as four-word assignments), else through the reallocating insert 0x882709C8.
 * Codegen note: the first uninitialized copy reads self->last again (with the cached old_finish the source
 * copy lands after the compare, 3 off); same shape as q5s_eng_rec34_fill_insert.c. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2cItem16 { u32 a, b, c, d; } Q5f2cItem16;
typedef struct Q5f2cItem16Vec { Q5f2cItem16 *first; Q5f2cItem16 *last; Q5f2cItem16 *end; } Q5f2cItem16Vec;
extern void ts4_vector_realloc_insert_882709C8(Q5f2cItem16Vec *v, Q5f2cItem16 *where, const Q5f2cItem16 *val, u32 n);

static __forceinline Q5f2cItem16 *q5f2c_ucopy(Q5f2cItem16 *first, Q5f2cItem16 *last, Q5f2cItem16 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline void q5f2c_ufill_n(Q5f2cItem16 *dest, u32 n, const Q5f2cItem16 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f2c_copy_backward(Q5f2cItem16 *first, Q5f2cItem16 *last, Q5f2cItem16 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f2c_fill(Q5f2cItem16 *first, Q5f2cItem16 *last, const Q5f2cItem16 *val)
{
    for (; first != last; ++first) *first = *val;
}
void ts4_item16vec_fill_insert_8817FBB8(Q5f2cItem16Vec *self, Q5f2cItem16 *pos, u32 n, const Q5f2cItem16 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f2cItem16 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f2cItem16 *old_finish = self->last;
            if (elems_after > n) {
                q5f2c_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f2c_copy_backward(pos, old_finish - n, old_finish);
                q5f2c_fill(pos, pos + n, &x_copy);
            } else {
                q5f2c_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f2c_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f2c_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_882709C8(self, pos, x, n);
        }
    }
}
