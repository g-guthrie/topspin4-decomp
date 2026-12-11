/* Swing_DLL.xex 0x88279090: std::vector<16-byte four-float item>::_M_fill_insert (STLport shape) on the align-16
 * allocator: insert n copies of *x before pos, in place when capacity allows, else through the reallocating
 * insert 0x88279550 (q5f1g_eng_fvec4_realloc_insert.c). Route: LTCG, /Oc.
 * Codegen notes: the item is align(16) (assignment = two ld/std), its copy constructor takes the four components
 * by value. The uninitialized fill starts from self->last, not from the saved old_finish: with old_finish the
 * fill cursor is biased to &dest->z (9 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1J_ALIGN16 __declspec(align(16))
#else
#define Q5F1J_ALIGN16
#endif
typedef Q5F1J_ALIGN16 struct Q5f1jFVec4 { float x, y, z, w; } Q5f1jFVec4;
typedef struct Q5f1jFVec4Vector { Q5f1jFVec4 *first; Q5f1jFVec4 *last; Q5f1jFVec4 *end; } Q5f1jFVec4Vector;
extern void ts4_fvec4_vector_realloc_insert_88279550(Q5f1jFVec4Vector *v, Q5f1jFVec4 *where, const Q5f1jFVec4 *val, u32 n);

static __forceinline void q5f1jv_set(Q5f1jFVec4 *d, float x, float y, float z, float w)
{
    d->x = x; d->y = y; d->z = z; d->w = w;
}
static __forceinline void q5f1jv_construct(Q5f1jFVec4 *d, const Q5f1jFVec4 *s)
{
    q5f1jv_set(d, s->x, s->y, s->z, s->w);
}
static __forceinline Q5f1jFVec4 *q5f1jv_ucopy(Q5f1jFVec4 *first, Q5f1jFVec4 *last, Q5f1jFVec4 *dest)
{
    Q5f1jFVec4 *cur = dest;
    for (; first != last; ++cur, ++first)
        if (cur) q5f1jv_construct(cur, first);
    return cur;
}
static __forceinline void q5f1jv_ufill_n(Q5f1jFVec4 *dest, u32 n, const Q5f1jFVec4 *val)
{
    for (; n; --n, ++dest)
        if (dest) q5f1jv_construct(dest, val);
}
static __forceinline void q5f1jv_copy_backward(Q5f1jFVec4 *first, Q5f1jFVec4 *last, Q5f1jFVec4 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
}
static __forceinline void q5f1jv_fill(Q5f1jFVec4 *first, Q5f1jFVec4 *last, const Q5f1jFVec4 *val)
{
    for (; first != last; ++first) *first = *val;
}
void ts4_fvec4_vector_fill_insert_88279090(Q5f1jFVec4Vector *self, Q5f1jFVec4 *pos, u32 n, const Q5f1jFVec4 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1jFVec4 x_copy;
            const u32 elems_after = self->last - pos;
            Q5f1jFVec4 *old_finish = self->last;
            q5f1jv_construct(&x_copy, x);
            if (elems_after > n) {
                q5f1jv_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1jv_copy_backward(pos, old_finish - n, old_finish);
                q5f1jv_fill(pos, pos + n, &x_copy);
            } else {
                q5f1jv_ufill_n(self->last, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1jv_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1jv_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_fvec4_vector_realloc_insert_88279550(self, pos, x, n);
        }
    }
}
