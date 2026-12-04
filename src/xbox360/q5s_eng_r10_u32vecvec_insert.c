/* eng r10: 0x881B4810 STLport vector<vector<u32>>::_M_fill_insert (12-byte non-trivial items;
   element copy constructor fn_88166BC0, element operator= ts4_u32vec_assign_881BD170). */
#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
typedef unsigned int u32;
typedef struct Q5sEngVvItem { u32 *first; u32 *last; u32 *end; } Q5sEngVvItem;
typedef struct Q5sEngVvVector { Q5sEngVvItem *first; Q5sEngVvItem *last; Q5sEngVvItem *end; } Q5sEngVvVector;
extern Q5sEngVvItem *fn_88166BC0(Q5sEngVvItem *t, const Q5sEngVvItem *src);
extern Q5sEngVvItem *ts4_u32vec_assign_881BD170(Q5sEngVvItem *v, const Q5sEngVvItem *x);
extern void ts4_vector_realloc_insert_881B6900(Q5sEngVvVector *v, Q5sEngVvItem *where, const Q5sEngVvItem *val, u32 n);
extern void ts4_destroy_owned_object(void *p);

static __inline void q5s_eng_vv_ucopy(Q5sEngVvItem *first, Q5sEngVvItem *last, Q5sEngVvItem *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) fn_88166BC0(dest, first);
}
static __inline void q5s_eng_vv_copy_backward(Q5sEngVvItem *first, Q5sEngVvItem *last, Q5sEngVvItem *result)
{
    int n;
    for (n = (int)(last - first); n > 0; --n) {
        --last; --result;
        ts4_u32vec_assign_881BD170(result, last);
    }
}
static __inline void q5s_eng_vv_fill(Q5sEngVvItem *first, Q5sEngVvItem *last, const Q5sEngVvItem *x)
{
    for (; first != last; ++first)
        ts4_u32vec_assign_881BD170(first, x);
}
static __inline void q5s_eng_vv_ufill_n(Q5sEngVvItem *dest, u32 n, const Q5sEngVvItem *x)
{
    for (; n != 0; --n, ++dest)
        if (dest) fn_88166BC0(dest, x);
}

void ts4_vector_u32vec_insert_n_881B4810(Q5sEngVvVector *self, Q5sEngVvItem *pos, u32 n, const Q5sEngVvItem *x)
{ Q5sEngVvVector *v = self;
    if (n != 0) {
        if ((u32)(v->end - v->last) >= n) {
            Q5sEngVvItem x_copy;
            Q5sEngVvItem *old_finish;
            u32 elems_after;
            fn_88166BC0(&x_copy, x);
            old_finish = v->last;
            elems_after = (u32)(old_finish - pos);
            if (elems_after > n) {
                q5s_eng_vv_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_eng_vv_copy_backward(pos, old_finish - n, old_finish);
                q5s_eng_vv_fill(pos, pos + n, &x_copy);
            } else {
                q5s_eng_vv_ufill_n(old_finish, n - elems_after, &x_copy);
                v->last += n - elems_after;
                q5s_eng_vv_ucopy(pos, old_finish, v->last);
                v->last += elems_after;
                q5s_eng_vv_fill(pos, old_finish, &x_copy);
            }
            if (x_copy.first) ts4_destroy_owned_object(x_copy.first);
        } else {
            ts4_vector_realloc_insert_881B6900(v, pos, x, n);
        }
    }
}
