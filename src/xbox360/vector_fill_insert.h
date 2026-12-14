#ifndef TS4_VECTOR_FILL_INSERT_H
#define TS4_VECTOR_FILL_INSERT_H

#ifndef _MSC_VER
#define __forceinline inline
#define __inline inline
#endif
typedef unsigned int u32;
typedef struct Q5sEngVvItem { ELEMENT *first; ELEMENT *last; ELEMENT *end; } Q5sEngVvItem;
typedef struct Q5sEngVvVector { Q5sEngVvItem *first; Q5sEngVvItem *last; Q5sEngVvItem *end; } Q5sEngVvVector;
extern Q5sEngVvItem *ITEM_COPY(Q5sEngVvItem *t, const Q5sEngVvItem *src);
extern Q5sEngVvItem *ITEM_ASSIGN(Q5sEngVvItem *v, const Q5sEngVvItem *x);
extern void REALLOC_INSERT(Q5sEngVvVector *v, Q5sEngVvItem *where, const Q5sEngVvItem *val, u32 n);
extern void ts4_destroy_owned_object(void *p);

static __inline void q5s_eng_vv_ucopy(Q5sEngVvItem *first, Q5sEngVvItem *last, Q5sEngVvItem *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) ITEM_COPY(dest, first);
}
static __inline void q5s_eng_vv_copy_backward(Q5sEngVvItem *first, Q5sEngVvItem *last, Q5sEngVvItem *result)
{
    int n;
    for (n = (int)(last - first); n > 0; --n) {
        --last; --result;
        ITEM_ASSIGN(result, last);
    }
}
static __inline void q5s_eng_vv_fill(Q5sEngVvItem *first, Q5sEngVvItem *last, const Q5sEngVvItem *x)
{
    for (; first != last; ++first)
        ITEM_ASSIGN(first, x);
}
static __inline void q5s_eng_vv_ufill_n(Q5sEngVvItem *dest, u32 n, const Q5sEngVvItem *x)
{
    for (; n != 0; --n, ++dest)
        if (dest) ITEM_COPY(dest, x);
}

void VECTOR_FILL_INSERT(Q5sEngVvVector *self, Q5sEngVvItem *pos, u32 n, const Q5sEngVvItem *x)
{ Q5sEngVvVector *v = self;
    if (n != 0) {
        if ((u32)(v->end - v->last) >= n) {
            Q5sEngVvItem x_copy;
            Q5sEngVvItem *old_finish;
            u32 elems_after;
            ITEM_COPY(&x_copy, x);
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
            REALLOC_INSERT(v, pos, x, n);
        }
    }
}

#endif
