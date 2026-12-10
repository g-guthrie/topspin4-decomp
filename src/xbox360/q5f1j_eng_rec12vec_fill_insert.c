/* Swing_DLL.xex 0x88265158: std::vector<12-byte {id, float value, 4 bytes} record>::_M_fill_insert (STLport
 * shape): insert n copies of *x before pos, in place when capacity allows, else through the reallocating insert
 * 0x88182180. Sister of q5f1h_cont_triplevec_fill_insert.c (0x8817F9C8); copy_backward is the out-of-line
 * 0x88268EE0 here. Plain route, /Oc.
 * Codegen notes: construction (uninitialized copy / fill_n) is a whole-struct assignment (three word moves, and the
 * fill_n loop counts with subic./bne); assignment in std::fill is member-wise (word, float, four bytes), which
 * keeps value and b of the by-value copy on the stack (lfs/lbz) and id in a register. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1jRec12 { u32 id; float value; u8 b[4]; } Q5f1jRec12;
typedef struct Q5f1jRec12Vec { Q5f1jRec12 *first; Q5f1jRec12 *last; Q5f1jRec12 *end; } Q5f1jRec12Vec;
extern void ts4_vector_realloc_insert_88182180(Q5f1jRec12Vec *v, Q5f1jRec12 *where, const Q5f1jRec12 *val, u32 n);
extern Q5f1jRec12 *ts4_rec12_copy_backward_88268EE0(const Q5f1jRec12 *first, const Q5f1jRec12 *last, Q5f1jRec12 *result);

static __forceinline Q5f1jRec12 *q5f1jr_ucopy(Q5f1jRec12 *first, Q5f1jRec12 *last, Q5f1jRec12 *dest)
{
    Q5f1jRec12 *cur = dest;
    for (; first != last; ++cur, ++first)
        if (cur) *cur = *first;
    return cur;
}
static __forceinline void q5f1jr_ufill_n(Q5f1jRec12 *dest, u32 n, const Q5f1jRec12 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
}
static __forceinline void q5f1jr_fill(Q5f1jRec12 *first, Q5f1jRec12 *last, const Q5f1jRec12 *val)
{
    for (; first != last; ++first) {
        first->id = val->id;
        first->value = val->value;
        first->b[0] = val->b[0];
        first->b[1] = val->b[1];
        first->b[2] = val->b[2];
        first->b[3] = val->b[3];
    }
}
void ts4_rec12vec_fill_insert_88265158(Q5f1jRec12Vec *self, Q5f1jRec12 *pos, u32 n, const Q5f1jRec12 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1jRec12 x_copy = *x;
            const u32 elems_after = self->last - pos;
            Q5f1jRec12 *old_finish = self->last;
            if (elems_after > n) {
                q5f1jr_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                ts4_rec12_copy_backward_88268EE0(pos, old_finish - n, old_finish);
                q5f1jr_fill(pos, pos + n, &x_copy);
            } else {
                q5f1jr_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1jr_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1jr_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_88182180(self, pos, x, n);
        }
    }
}
