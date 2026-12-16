typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1gRec134 { unsigned char w[0x134]; } Q5f1gRec134;
typedef struct Q5f1gRec134Vec { Q5f1gRec134 *first; Q5f1gRec134 *last; Q5f1gRec134 *end; } Q5f1gRec134Vec;
extern void ts4_vector_realloc_insert_88211AD0(Q5f1gRec134Vec *v, Q5f1gRec134 *where, const Q5f1gRec134 *val, u32 n);

static __forceinline Q5f1gRec134 *q5f1g38_ucopy(Q5f1gRec134 *first, Q5f1gRec134 *last, Q5f1gRec134 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __forceinline void q5f1g38_ufill_n(Q5f1gRec134 *dest, u32 n, const Q5f1gRec134 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1g38_copy_backward(Q5f1gRec134 *first, Q5f1gRec134 *last, Q5f1gRec134 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1g38_fill(Q5f1gRec134 *first, Q5f1gRec134 *last, const Q5f1gRec134 *val)
{
    for (; first != last; ++first) *first = *val;
}
void fn_88211820(Q5f1gRec134Vec *self, Q5f1gRec134 *pos, u32 n, const Q5f1gRec134 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1gRec134 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1gRec134 *old_finish = self->last;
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
            ts4_vector_realloc_insert_88211AD0(self, pos, x, n);
        }
    }
}
