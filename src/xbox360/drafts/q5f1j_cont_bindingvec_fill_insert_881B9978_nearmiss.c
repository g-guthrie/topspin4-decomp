/* nearmiss: 1 off (perm not run: helper-level issue); blocker: +0x8c target `add r8,r10,r26` (reloaded self->last first, then the n*20 temp) vs ours `add r8,r26,r10` for `self->last += n` after the out-of-line uninitialized copy. Insensitive to: `last + n`, `n + last`, &last[n], integer/char* forms, (int)n, helper wrappers, self->last vs old_finish in the copy call. Plain route, /Oc: python3 tools/fn_check.py <this> ts4_bindingvec_fill_insert_881B9978=0x881B9978 --flags /Oc */
/* Swing_DLL.xex 0x881B9978: std::vector<20-byte binding>::_M_fill_insert (STLport shape); construct zeroes word 1 first
 * (dead store kept only through a separate pointer `h`), assignment is member-wise; uninitialized copy is the
 * out-of-line 0x881BA4D8, the grow path 0x881BA060. Solved parts: the fill_n must start from self->last (not
 * old_finish) or its cursor is biased to &dest->b. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1jBinding { u32 a, b, c, d, e; } Q5f1jBinding;
typedef struct Q5f1jBindingVec { Q5f1jBinding *first; Q5f1jBinding *last; Q5f1jBinding *end; } Q5f1jBindingVec;
extern void ts4_vector_realloc_insert_881BA060(Q5f1jBindingVec *v, Q5f1jBinding *where, const Q5f1jBinding *val, u32 n);
extern Q5f1jBinding *ts4_copy_range_e14_881BA4D8(Q5f1jBinding *first, Q5f1jBinding *last, Q5f1jBinding *dest);

static __forceinline void q5f1jb_assign(Q5f1jBinding *d, const Q5f1jBinding *s)
{
    d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e;
}
static __forceinline void q5f1jb_ufill_n(Q5f1jBinding *dest, u32 n, const Q5f1jBinding *val)
{
    for (; n; --n, ++dest)
        if (dest) { u32 *h = &dest->b; *h = 0; q5f1jb_assign(dest, val); }
}
static __forceinline void q5f1jb_copy_backward(Q5f1jBinding *first, Q5f1jBinding *last, Q5f1jBinding *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --result; --last;
        q5f1jb_assign(result, last);
    }
}
static __forceinline void q5f1jb_fill(Q5f1jBinding *first, Q5f1jBinding *last, const Q5f1jBinding *val)
{
    for (; first != last; ++first) q5f1jb_assign(first, val);
}
void ts4_bindingvec_fill_insert_881B9978(Q5f1jBindingVec *self, Q5f1jBinding *pos, u32 n, const Q5f1jBinding *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5f1jBinding *old_finish = self->last;
            const u32 elems_after = old_finish - pos;
            Q5f1jBinding x_copy;
            q5f1jb_assign(&x_copy, x);
            if (elems_after > n) {
                ts4_copy_range_e14_881BA4D8(old_finish - n, old_finish, old_finish);
                self->last = self->last + n;
                q5f1jb_copy_backward(pos, old_finish - n, old_finish);
                q5f1jb_fill(pos, pos + n, &x_copy);
            } else {
                q5f1jb_ufill_n(self->last, n - elems_after, &x_copy);
                self->last += n - elems_after;
                ts4_copy_range_e14_881BA4D8(pos, old_finish, self->last);
                self->last += elems_after;
                q5f1jb_fill(pos, old_finish, &x_copy);
            }
        } else {
            ts4_vector_realloc_insert_881BA060(self, pos, x, n);
        }
    }
}
