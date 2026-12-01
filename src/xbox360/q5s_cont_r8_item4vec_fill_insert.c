/* std::vector<4-byte item>::_M_fill_insert (non-trivial copy path with placement-null checks) (cont, r8). */
typedef unsigned int u32;
typedef struct ContItem4 { int w[1]; } ContItem4;
typedef struct ContVec4 { ContItem4 *begin; ContItem4 *end; ContItem4 *cap; } ContVec4;
extern void ts4_vector_realloc_insert_88188BA0(ContVec4 *v, ContItem4 *where, const ContItem4 *val, unsigned n);

static __inline ContItem4 *ucopy(ContItem4 *first, ContItem4 *last, ContItem4 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline ContItem4 *copy_backward(ContItem4 *first, ContItem4 *last, ContItem4 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
static __inline void fill(ContItem4 *first, ContItem4 *last, ContItem4 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline ContItem4 *ufill_n(ContItem4 *dest, u32 n, ContItem4 x)
{
    for (; n > 0; --n, ++dest)
        if (dest) *dest = x;
    return dest;
}

/* 0x881889E0 */
void ts4_item4vec_fill_insert_881889E0(ContVec4 *self, ContItem4 *pos, u32 n, const ContItem4 *x)
{
    if (n != 0) {
        if ((u32)(self->cap - self->end) >= n) {
            ContItem4 x_copy = *x;
            const u32 elems_after = self->end - pos;
            ContItem4 *old_finish = self->end;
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
            ts4_vector_realloc_insert_88188BA0(self, pos, x, n);
        }
    }
}
