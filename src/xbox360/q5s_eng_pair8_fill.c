/* std::vector<8-byte item>::_M_fill_insert (non-trivial copy path with placement-null checks), realloc 0x8827A3C8 takes a trailing skip_tail flag (0 here). Eng, Q5S round 3 (solver eng8). */
typedef unsigned int u32;
typedef struct EngPair8 { int w[2]; } EngPair8;
typedef struct EngPair8Vec { EngPair8 *begin; EngPair8 *end; EngPair8 *cap; } EngPair8Vec;
extern void ts4_vector_realloc_insert_8827A3C8(EngPair8Vec *v, EngPair8 *where, const EngPair8 *val, unsigned n, unsigned char skip_tail);

static __inline EngPair8 *ucopy(EngPair8 *first, EngPair8 *last, EngPair8 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline EngPair8 *copy_backward(EngPair8 *first, EngPair8 *last, EngPair8 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
static __inline void fill(EngPair8 *first, EngPair8 *last, EngPair8 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline EngPair8 *ufill_n(EngPair8 *dest, u32 n, EngPair8 x)
{
    for (; n > 0; --n, ++dest)
        if (dest) *dest = x;
    return dest;
}

/* 0x8827A980 */
void ts4_pair8vec_fill_insert_8827A980(EngPair8Vec *self, EngPair8 *pos, u32 n, const EngPair8 *x)
{
    if (n != 0) {
        if ((u32)(self->cap - self->end) >= n) {
            EngPair8 x_copy = *x;
            const u32 elems_after = self->end - pos;
            EngPair8 *old_finish = self->end;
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
            ts4_vector_realloc_insert_8827A3C8(self, pos, x, n, 0);
        }
    }
}
