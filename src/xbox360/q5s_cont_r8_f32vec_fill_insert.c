/* std::vector<float>::_M_fill_insert (STLport): insert n copies of *x before pos (cont, r8). */
typedef unsigned int u32;
typedef struct ContF32 { float v; } ContF32;
typedef struct ContF32Vec { ContF32 *first; ContF32 *last; ContF32 *end; } ContF32Vec;

extern void ts4_vector_realloc_insert_8815BE58(ContF32Vec *v, ContF32 *where, const ContF32 *val, unsigned n, unsigned char at_end);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

static __inline void f32_ucopy(ContF32 *first, ContF32 *last, ContF32 *dest)
{
    if (last != first)
        fn_88562DC0(dest, first, (u32)((char *)last - (char *)first));
}
static __inline void f32_copy_backward(ContF32 *first, ContF32 *last, ContF32 *result)
{
    int n = (int)((char *)last - (char *)first);
    if (n > 0)
        fn_88562DC0((char *)result - n, first, (u32)n);
}
static __inline void f32_fill(ContF32 *first, ContF32 *last, float x)
{
    for (; first != last; ++first)
        first->v = x;
}
static __inline void f32_ufill_n(ContF32 *dest, u32 n, float x)
{
    for (; n > 0; --n, ++dest)
        dest->v = x;
}

/* 0x88159D08 */
void ts4_f32vec_fill_insert_88159D08(ContF32Vec *self, ContF32 *pos, u32 n, const ContF32 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            float x_copy = x->v;
            const u32 elems_after = self->last - pos;
            ContF32 *old_finish = self->last;
            if (elems_after > n) {
                f32_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                f32_copy_backward(pos, old_finish - n, old_finish);
                f32_fill(pos, pos + n, x_copy);
            } else {
                f32_ufill_n(self->last, n - elems_after, x_copy);
                self->last += n - elems_after;
                f32_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                f32_fill(pos, old_finish, x_copy);
            }
        } else {
            ts4_vector_realloc_insert_8815BE58(self, pos, x, n, 0);
        }
    }
}
