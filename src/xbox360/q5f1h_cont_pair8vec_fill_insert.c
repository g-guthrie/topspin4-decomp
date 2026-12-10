/* Swing_DLL.xex 0x88180B38: std::vector<8-byte two-word item>::_M_fill_insert (STLport shape): insert n copies
 * of *x before pos, in place when capacity allows, else through the reallocating insert 0x88283980.
 * Clone of q5f2c_cont_item16vec_fill_insert.c. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1hPair8 { u32 a, b; } Q5f1hPair8;
typedef struct Q5f1hPair8Vec { Q5f1hPair8 *first; Q5f1hPair8 *last; Q5f1hPair8 *end; } Q5f1hPair8Vec;
extern void ts4_vector_realloc_insert_88283980(Q5f1hPair8Vec *v, Q5f1hPair8 *where, const Q5f1hPair8 *val, u32 n);

static __forceinline Q5f1hPair8 *q5f1hp8_ucopy(Q5f1hPair8 *first, Q5f1hPair8 *last, Q5f1hPair8 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) { dest->a = first->a; dest->b = first->b; }
    return dest;
}
static __forceinline void q5f1hp8_ufill_n(Q5f1hPair8 *dest, u32 n, const Q5f1hPair8 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1hp8_copy_backward(Q5f1hPair8 *first, Q5f1hPair8 *last, Q5f1hPair8 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --result; --last;
        result->a = last->a; result->b = last->b;
    }
}
static __forceinline void q5f1hp8_fill(Q5f1hPair8 *first, Q5f1hPair8 *last, const Q5f1hPair8 *val)
{
    for (; first != last; ++first) { first->a = val->a; first->b = val->b; }
}
void ts4_pair8vec_fill_insert_88180B38(Q5f1hPair8Vec *self, Q5f1hPair8 *pos, u32 n, const Q5f1hPair8 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1hPair8 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1hPair8 *old_finish = self->last;
            if (elems_after > n) {
                q5f1hp8_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1hp8_copy_backward(pos, old_finish - n, old_finish);
                q5f1hp8_fill(pos, pos + n, &x_copy);
            } else {
                q5f1hp8_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1hp8_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1hp8_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88283980(self, pos, x, n);
        }
    }
}
