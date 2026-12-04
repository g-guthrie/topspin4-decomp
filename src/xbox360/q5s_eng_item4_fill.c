/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): std::vector<{int}>::_M_fill_insert (STLport, non-trivial copy path with
 * placement-null checks), reallocating insert 0x88266DC0 as a tail call. Eng subsystem, Q5S round 3 (solver eng8).
 * Same template as q5s_cont_r8_item4vec_fill_insert.c. Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_item4_fill.json.
 */
typedef unsigned int u32;
typedef struct EngItem4 { int w[1]; } EngItem4;
typedef struct EngItem4Vec { EngItem4 *begin; EngItem4 *end; EngItem4 *cap; } EngItem4Vec;
extern void ts4_vector_realloc_insert_88266DC0(EngItem4Vec *v, EngItem4 *where, const EngItem4 *val, unsigned n);

static __inline EngItem4 *ucopy(EngItem4 *first, EngItem4 *last, EngItem4 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline EngItem4 *copy_backward(EngItem4 *first, EngItem4 *last, EngItem4 *result)
{
    int n;
    for (n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
static __inline void fill(EngItem4 *first, EngItem4 *last, EngItem4 x)
{
    for (; first != last; ++first)
        *first = x;
}
static __inline EngItem4 *ufill_n(EngItem4 *dest, u32 n, EngItem4 x)
{
    for (; n > 0; --n, ++dest)
        if (dest) *dest = x;
    return dest;
}

/* 0x88264B18 */
void ts4_item4vec_fill_insert_88264B18(EngItem4Vec *self, EngItem4 *pos, u32 n, const EngItem4 *x)
{
    if (n != 0) {
        if ((u32)(self->cap - self->end) >= n) {
            EngItem4 x_copy = *x;
            const u32 elems_after = self->end - pos;
            EngItem4 *old_finish = self->end;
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
            ts4_vector_realloc_insert_88266DC0(self, pos, x, n);
        }
    }
}
