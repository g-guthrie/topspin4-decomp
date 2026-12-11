/* Swing_DLL.xex 0x88180550: std::vector<16-byte {id, 12-byte sub-vector} item>::_M_fill_insert (STLport shape):
 * insert n copies of *x before pos, in place when capacity allows, else through the reallocating insert. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1lSub12 { u32 w[3]; } Q5f1lSub12;
typedef struct Q5f1lItem16 { u32 id; Q5f1lSub12 s; } Q5f1lItem16;
typedef struct Q5f1lItem16Vec { Q5f1lItem16 *first; Q5f1lItem16 *last; Q5f1lItem16 *end; } Q5f1lItem16Vec;
extern Q5f1lItem16 *fn_88181878(Q5f1lItem16 *dst, const Q5f1lItem16 *src);
extern Q5f1lSub12 *ts4_vector_tagtext_assign_881864B8(Q5f1lSub12 *dst, const Q5f1lSub12 *src);
extern void ts4_if_call_seq_u32_off0_888F0738(Q5f1lItem16 *p);
extern void ts4_vector_realloc_insert_88182540(Q5f1lItem16Vec *v, Q5f1lItem16 *where, const Q5f1lItem16 *val, u32 n);

static __forceinline void q5f1li_assign(Q5f1lItem16 *d, const Q5f1lItem16 *s)
{
    d->id = s->id;
    ts4_vector_tagtext_assign_881864B8(&d->s, &s->s);
}
static __forceinline Q5f1lItem16 *q5f1li_ucopy(Q5f1lItem16 *first, Q5f1lItem16 *last, Q5f1lItem16 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) fn_88181878(dest, first);
    return dest;
}
static __forceinline void q5f1li_ufill_n(Q5f1lItem16 *dest, u32 n, const Q5f1lItem16 *val)
{
    for (; n; --n, ++dest)
        if (dest) fn_88181878(dest, val);
}
static __forceinline void q5f1li_copy_backward(Q5f1lItem16 *first, Q5f1lItem16 *last, Q5f1lItem16 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --result; --last;
        q5f1li_assign(result, last);
    }
}
static __forceinline void q5f1li_fill(Q5f1lItem16 *first, Q5f1lItem16 *last, const Q5f1lItem16 *val)
{
    if (first != last) {
        u32 id = val->id;
        do {
            first->id = id;
            ts4_vector_tagtext_assign_881864B8(&first->s, &val->s);
            ++first;
        } while (first != last);
    }
}
void ts4_item16vec_fill_insert_88180550(Q5f1lItem16Vec *self, Q5f1lItem16 *pos, u32 n, const Q5f1lItem16 *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1lItem16 x_copy;
            u32 elems_after;
            Q5f1lItem16 *old_finish;
            fn_88181878(&x_copy, x);
            elems_after = self->last - pos;
            old_finish = self->last;
            if (elems_after > n) {
                q5f1li_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5f1li_copy_backward(pos, old_finish - n, old_finish);
                q5f1li_fill(pos, pos + n, &x_copy);
            } else {
                q5f1li_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5f1li_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1li_fill(pos, old_finish, &x_copy);
            }
            ts4_if_call_seq_u32_off0_888F0738(&x_copy);
        } else {
            ts4_vector_realloc_insert_88182540(self, pos, x, n);
        }
    }
}
