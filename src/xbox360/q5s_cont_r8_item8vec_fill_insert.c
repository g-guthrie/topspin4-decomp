/* std::vector<8-byte item>::_M_fill_insert (non-trivial copy path with placement-null checks) (cont, r8). */
typedef unsigned int u32;
typedef struct ContItem8 { int w[2]; } ContItem8;
typedef struct ContVec8 { ContItem8 *begin; ContItem8 *end; ContItem8 *cap; } ContVec8;
extern void ts4_vector_realloc_insert_8817B198(ContVec8 *v, ContItem8 *where, const ContItem8 *val, unsigned n);

static __inline ContItem8 *ucopy(ContItem8 *first, ContItem8 *last, ContItem8 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline ContItem8 *copy_backward(ContItem8 *first, ContItem8 *last, ContItem8 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
static __inline void fill(ContItem8 *first, ContItem8 *last, ContItem8 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline ContItem8 *ufill_n(ContItem8 *dest, u32 n, ContItem8 x)
{
    for (; n > 0; --n, ++dest)
        if (dest) *dest = x;
    return dest;
}

/* 0x8817A760 */
void ts4_item8vec_fill_insert_8817A760(ContVec8 *self, ContItem8 *pos, u32 n, const ContItem8 *x)
{
    if (n != 0) {
        if ((u32)(self->cap - self->end) >= n) {
            ContItem8 x_copy = *x;
            const u32 elems_after = self->end - pos;
            ContItem8 *old_finish = self->end;
            if (elems_after > n) {
                ucopy(self->end - n, self->end, self->end);
                self->end += n;
                copy_backward(pos, old_finish - n, old_finish);
                fill(pos, pos + n, x_copy);
            } else {
                ufill_n(self->end, n - elems_after, x_copy);
                self->end += n - elems_after;
                ucopy(pos, old_finish, self->end);
                self->end += elems_after;
                fill(pos, old_finish, x_copy);
            }
        } else {
            ts4_vector_realloc_insert_8817B198(self, pos, x, n);
        }
    }
}
