/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): std::vector<{int,int}>::_M_fill_insert (STLport, trivially copyable
 * 8-byte item) with reallocating insert 0x8826E438. Eng subsystem, Q5S round 3 (solver eng8).
 * The uninitialized fill reads through a const pointer to x_copy: MSVC turns that loop into one word-pair store
 * plus the overlapping forward copy _blkmov; the plain fill keeps x_copy in a doubleword register.
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_item8_fill.json.
 */
typedef unsigned int u32;
typedef struct EngItem8 { int a, b; } EngItem8;
typedef struct EngItem8Vec { EngItem8 *begin; EngItem8 *end; EngItem8 *cap; } EngItem8Vec;
extern void ts4_vector_realloc_insert_8826E438(EngItem8Vec *v, EngItem8 *where, const EngItem8 *val, unsigned n);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

static __inline void ucopy(EngItem8 *first, EngItem8 *last, EngItem8 *dest)
{
    if (last != first)
        fn_88562DC0(dest, first, (u32)((char *)last - (char *)first));
}
static __inline void copy_backward(EngItem8 *first, EngItem8 *last, EngItem8 *result)
{
    int n = (int)((char *)last - (char *)first);
    if (n > 0)
        fn_88562DC0((char *)result - n, first, (u32)n);
}
static __inline void fill(EngItem8 *first, EngItem8 *last, EngItem8 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline void ufill_n(EngItem8 *dest, u32 n, const EngItem8 *x)
{
    for (; n > 0; --n, ++dest)
        *dest = *x;
}

/* 0x8826BFE0 */
void ts4_item8vec_fill_insert_8826BFE0(EngItem8Vec *self, EngItem8 *pos, u32 n, const EngItem8 *x)
{
    if (n != 0) {
        if ((u32)(self->cap - self->end) >= n) {
            EngItem8 x_copy = *x;
            const u32 elems_after = self->end - pos;
            EngItem8 *old_finish = self->end;
            if (elems_after > n) {
                ucopy(self->end - n, self->end, self->end);
                self->end += n;
                copy_backward(pos, old_finish - n, old_finish);
                fill(pos, pos + n, x_copy);
            } else {
                ufill_n(self->end, n - elems_after, &x_copy);
                self->end += n - elems_after;
                ucopy(pos, old_finish, self->end);
                self->end += elems_after;
                fill(pos, old_finish, x_copy);
            }
        } else {
            ts4_vector_realloc_insert_8826E438(self, pos, x, n);
        }
    }
}
