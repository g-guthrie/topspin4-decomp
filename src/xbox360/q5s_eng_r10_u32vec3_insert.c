/* eng r10: 0x881B4BB8 STLport vector<vector<vector<u32>>>::_M_fill_insert (12-byte non-trivial
   items; element copy constructor fn_881B6E00, element operator= ts4_vec12_assign_881B7FB0, element
   destructor = destroy range ts4_loop_call_seq_u32_off0_881B68A8 + free). */
#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
typedef unsigned int u32;
typedef struct Q5sEngV3Inner { u32 *first; u32 *last; u32 *end; } Q5sEngV3Inner;
typedef struct Q5sEngV3Item { Q5sEngV3Inner *first; Q5sEngV3Inner *last; Q5sEngV3Inner *end; } Q5sEngV3Item;
typedef struct Q5sEngV3Vector { Q5sEngV3Item *first; Q5sEngV3Item *last; Q5sEngV3Item *end; } Q5sEngV3Vector;
extern Q5sEngV3Item *fn_881B6E00(Q5sEngV3Item *t, const Q5sEngV3Item *src);
extern Q5sEngV3Item *ts4_vec12_assign_881B7FB0(Q5sEngV3Item *v, const Q5sEngV3Item *x);
extern void ts4_vector_realloc_insert_881B6C80(Q5sEngV3Vector *v, Q5sEngV3Item *where, const Q5sEngV3Item *val, u32 n);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_loop_call_seq_u32_off0_881B68A8(Q5sEngV3Inner *first, Q5sEngV3Inner *last);

static __inline void q5s_eng_v3_ucopy(Q5sEngV3Item *first, Q5sEngV3Item *last, Q5sEngV3Item *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) fn_881B6E00(dest, first);
}
static __inline void q5s_eng_v3_copy_backward(Q5sEngV3Item *first, Q5sEngV3Item *last, Q5sEngV3Item *result)
{
    int n;
    for (n = (int)(last - first); n > 0; --n) {
        --last; --result;
        ts4_vec12_assign_881B7FB0(result, last);
    }
}
static __inline void q5s_eng_v3_fill(Q5sEngV3Item *first, Q5sEngV3Item *last, const Q5sEngV3Item *x)
{
    for (; first != last; ++first)
        ts4_vec12_assign_881B7FB0(first, x);
}
static __inline void q5s_eng_v3_ufill_n(Q5sEngV3Item *dest, u32 n, const Q5sEngV3Item *x)
{
    for (; n != 0; --n, ++dest)
        if (dest) fn_881B6E00(dest, x);
}

void ts4_vector_u32vecvec_insert_n_881B4BB8(Q5sEngV3Vector *self, Q5sEngV3Item *pos, u32 n, const Q5sEngV3Item *x)
{
    if (n != 0) {
        if ((u32)(self->end - self->last) >= n) {
            Q5sEngV3Item x_copy;
            Q5sEngV3Item *old_finish;
            u32 elems_after;
            fn_881B6E00(&x_copy, x);
            old_finish = self->last;
            elems_after = (u32)(old_finish - pos);
            if (elems_after > n) {
                q5s_eng_v3_ucopy(self->last - n, self->last, self->last);
                self->last += n;
                q5s_eng_v3_copy_backward(pos, old_finish - n, old_finish);
                q5s_eng_v3_fill(pos, pos + n, &x_copy);
            } else {
                q5s_eng_v3_ufill_n(old_finish, n - elems_after, &x_copy);
                self->last += n - elems_after;
                q5s_eng_v3_ucopy(pos, old_finish, self->last);
                self->last += elems_after;
                q5s_eng_v3_fill(pos, old_finish, &x_copy);
            }
            {
                /* read through a volatile-qualified pointer: the load defines the saved copy (lwz r31; mr r3,r31) */
                Q5sEngV3Inner *volatile *pf = &x_copy.first;
                Q5sEngV3Inner *first = *pf;
                ts4_loop_call_seq_u32_off0_881B68A8(first, x_copy.last);
                if (first) ts4_destroy_owned_object(first);
            }
        } else {
            ts4_vector_realloc_insert_881B6C80(self, pos, x, n);
        }
    }
}
