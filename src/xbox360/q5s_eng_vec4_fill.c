/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): std::vector<__vector4>::_M_fill_insert (STLport, non-trivial copy path:
 * placement-null checks in the uninitialized copy/fill, lvx128/stvx128 element copies), reallocating insert
 * 0x88262090 / 0x88266C70 as a tail call. Eng subsystem, Q5S round 3 (solver eng8). Same shape as q5s_cont_r8_item8vec_fill_insert.c.
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_vec4_fill.json.
 */
#include "ts4_vector.h"
typedef unsigned int u32;
typedef struct EngVec4Vec { __vector4 *first; __vector4 *last; __vector4 *end; } EngVec4Vec;
extern void ts4_vector_realloc_insert_88262090(EngVec4Vec *v, __vector4 *where, const __vector4 *val, unsigned n);
extern void ts4_vector_realloc_insert_88266C70(EngVec4Vec *v, __vector4 *where, const __vector4 *val, unsigned n);

static __inline __vector4 *ucopy(__vector4 *first, __vector4 *last, __vector4 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline __vector4 *copy_backward(__vector4 *first, __vector4 *last, __vector4 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
static __inline void fill(__vector4 *first, __vector4 *last, __vector4 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline __vector4 *ufill_n(__vector4 *dest, u32 n, __vector4 x)
{
    for (; n > 0; --n, ++dest)
        if (dest) *dest = x;
    return dest;
}

#define ENG_VEC4_FILL_INSERT(NAME, REALLOC) \
void NAME(EngVec4Vec *self, __vector4 *pos, u32 n, const __vector4 *x)                              \
{                                                                                                   \
    if (n != 0) {                                                                                   \
        if ((u32)(self->end - self->last) >= n) {                                                   \
            __vector4 x_copy = *x;                                                                  \
            const u32 elems_after = self->last - pos;                                               \
            __vector4 *old_finish = self->last;                                                     \
            if (elems_after > n) {                                                                  \
                ucopy(self->last - n, self->last, self->last);                                      \
                self->last += n;                                                                    \
                copy_backward(pos, old_finish - n, old_finish);                                     \
                fill(pos, pos + n, x_copy);                                                         \
            } else {                                                                                \
                ufill_n(self->last, n - elems_after, x_copy);                                       \
                self->last += n - elems_after;                                                      \
                ucopy(pos, old_finish, self->last);                                                 \
                self->last += elems_after;                                                          \
                fill(pos, old_finish, x_copy);                                                      \
            }                                                                                       \
        } else {                                                                                    \
            REALLOC(self, pos, x, n);                                                               \
        }                                                                                           \
    }                                                                                               \
}

/* 0x88261F30 (called by the resize 0x88261EA8, which names it ts4_vec4vec_fill_insert_88261F30) */
ENG_VEC4_FILL_INSERT(ts4_vec4vec_fill_insert_88261F30, ts4_vector_realloc_insert_88262090)
/* 0x882643C8 (called by the resize 0x88262E40) */
ENG_VEC4_FILL_INSERT(ts4_vec4vec_fill_insert_882643C8, ts4_vector_realloc_insert_88266C70)
