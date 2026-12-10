/* Swing_DLL.xex 0x88180730: std::vector<0x38-byte record>::_M_fill_insert (STLport shape): insert n copies of *x
 * before pos, in place when capacity allows (every element copy is a whole-record memcpy; the placement
 * copies are guarded by the null test), else through the reallocating insert 0x881826B0.
 * Same shape as q5f2c_cont_item16vec_fill_insert.c (the first uninitialized copy reads self->last again). */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1gRec38 { unsigned char w[0x38]; } Q5f1gRec38;
typedef struct Q5f1gRec38Vec { Q5f1gRec38 *first; Q5f1gRec38 *last; Q5f1gRec38 *end; } Q5f1gRec38Vec;
extern void ts4_vector_realloc_insert_881826B0(Q5f1gRec38Vec *v, Q5f1gRec38 *where, const Q5f1gRec38 *val, u32 n);

static __forceinline Q5f1gRec38 *q5f1g38_ucopy(Q5f1gRec38 *first, Q5f1gRec38 *last, Q5f1gRec38 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline void q5f1g38_ufill_n(Q5f1gRec38 *dest, u32 n, const Q5f1gRec38 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1g38_copy_backward(Q5f1gRec38 *first, Q5f1gRec38 *last, Q5f1gRec38 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1g38_fill(Q5f1gRec38 *first, Q5f1gRec38 *last, const Q5f1gRec38 *val)
{
    for (; first != last; ++first) *first = *val;
}
void ts4_rec38vec_fill_insert_88180730(Q5f1gRec38Vec *self, Q5f1gRec38 *pos, u32 n, const Q5f1gRec38 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1gRec38 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1gRec38 *old_finish = self->last;
            if (elems_after > n) {
                q5f1g38_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1g38_copy_backward(pos, old_finish - n, old_finish);
                q5f1g38_fill(pos, pos + n, &x_copy);
            } else {
                q5f1g38_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1g38_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1g38_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_881826B0(self, pos, x, n);
        }
    }
}
