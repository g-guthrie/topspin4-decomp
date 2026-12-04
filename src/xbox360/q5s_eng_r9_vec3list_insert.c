/* Q5S eng r9: STLport vector<{float x,y,z; vector<40-byte> list}>::_M_fill_insert (Swing_DLL.xex), plain route, /Oc. Element copy ctor fn_881A8D88, inner vector operator= fn_881AA1A8. The plain fill keeps the three floats of the local copy in f29-f31 (written as a manual hoist, loads z,y,x). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5sEngRec40Vec { void *first; void *last; void *end; } Q5sEngRec40Vec;
typedef struct Q5sEngVec3List { float x, y, z; Q5sEngRec40Vec list; } Q5sEngVec3List;
typedef struct Q5sEngVec3ListVector { Q5sEngVec3List *first; Q5sEngVec3List *last; Q5sEngVec3List *end; } Q5sEngVec3ListVector;
extern Q5sEngVec3List *fn_881A8D88(Q5sEngVec3List *t, const Q5sEngVec3List *src);
extern Q5sEngRec40Vec *fn_881AA1A8(Q5sEngRec40Vec *v, const Q5sEngRec40Vec *x);
extern void ts4_vector_realloc_insert_881A9540(Q5sEngVec3ListVector *v, Q5sEngVec3List *where, const Q5sEngVec3List *val, u32 n);
extern void ts4_destroy_owned_object(void *p);

static __inline void q5s_vec3list_assign(Q5sEngVec3List *d, const Q5sEngVec3List *s)
{
    d->x = s->x; d->y = s->y; d->z = s->z;
    fn_881AA1A8(&d->list, &s->list);
}
static __inline void q5s_vec3list_ucopy(Q5sEngVec3List *first, Q5sEngVec3List *last, Q5sEngVec3List *dest)
{
    for (; first != last; ++first, ++dest)
        if (dest) fn_881A8D88(dest, first);
}
static __inline void q5s_vec3list_copy_backward(Q5sEngVec3List *first, Q5sEngVec3List *last, Q5sEngVec3List *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --last; --result;
        q5s_vec3list_assign(result, last);
    }
}
static __forceinline void q5s_vec3list_fill(Q5sEngVec3List *first, Q5sEngVec3List *last, const Q5sEngVec3List *x)
{
    if (first != last) {
        float z = x->z, y = x->y, fx = x->x;
        do {
            first->x = fx; first->y = y; first->z = z;
            fn_881AA1A8(&first->list, &x->list);
            ++first;
        } while (first != last);
    }
}
static __inline void q5s_vec3list_ufill_n(Q5sEngVec3List *dest, u32 n, const Q5sEngVec3List *x)
{
    for (; n != 0; --n, ++dest)
        if (dest) fn_881A8D88(dest, x);
}

/* 0x881A8668: vector::insert(pos, n, x) for 24-byte non-trivial items */
void ts4_vector_vec3list_insert_n_881A8668(Q5sEngVec3ListVector *self, Q5sEngVec3List *pos, u32 n, const Q5sEngVec3List *x)
{ Q5sEngVec3ListVector *v = self; /* alias of self: fixes one add operand order */
    if (n != 0) {
        if ((u32)(v->end - v->last) >= n) {
            Q5sEngVec3List x_copy;
            Q5sEngVec3List *old_finish;
            u32 elems_after;
            fn_881A8D88(&x_copy, x);
            old_finish = v->last;
            elems_after = old_finish - pos;
            if (elems_after > n) {
                q5s_vec3list_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_vec3list_copy_backward(pos, old_finish - n, old_finish);
                q5s_vec3list_fill(pos, pos + n, &x_copy);
            } else {
                q5s_vec3list_ufill_n(old_finish, n - elems_after, &x_copy);
                v->last += n - elems_after;
                q5s_vec3list_ucopy(pos, old_finish, v->last);
                v->last += elems_after;
                q5s_vec3list_fill(pos, old_finish, &x_copy);
            }
            if (x_copy.list.first) ts4_destroy_owned_object(x_copy.list.first);
        } else {
            ts4_vector_realloc_insert_881A9540(v, pos, x, n);
        }
    }
}
