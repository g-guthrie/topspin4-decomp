/* Q5S eng r9: vector<pair of __vector4> fill insert (Swing_DLL.xex), plain route, /Oc.
 * The 32-byte element is copied member-wise (two lvx128/stvx128). */
#include "ts4_vector.h"
typedef struct Q5sEngVec4Pair { __vector4 a, b; } Q5sEngVec4Pair;
typedef struct Q5sEngVec4PairVector { Q5sEngVec4Pair *first; Q5sEngVec4Pair *last; Q5sEngVec4Pair *end; } Q5sEngVec4PairVector;
void ts4_vector_realloc_insert_88266B10(Q5sEngVec4PairVector *v, Q5sEngVec4Pair *where, const Q5sEngVec4Pair *val, unsigned int n);

static __inline void q5s_pair_copy(Q5sEngVec4Pair *d, const Q5sEngVec4Pair *s) { d->a = s->a; d->b = s->b; }
static __inline Q5sEngVec4Pair *q5s_pair_ucopy(Q5sEngVec4Pair *first, Q5sEngVec4Pair *last, Q5sEngVec4Pair *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) q5s_pair_copy(dest, first);
    return dest;
}
static __inline Q5sEngVec4Pair *q5s_pair_ufill(Q5sEngVec4Pair *dest, unsigned int n, const Q5sEngVec4Pair *val)
{
    for (; n; --n, ++dest)
        if (dest) q5s_pair_copy(dest, val);
    return dest;
}
static __inline void q5s_pair_copy_backward(Q5sEngVec4Pair *first, Q5sEngVec4Pair *last, Q5sEngVec4Pair *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        q5s_pair_copy(dest, last);
    }
}
static __inline void q5s_pair_fill(Q5sEngVec4Pair *first, Q5sEngVec4Pair *last, const Q5sEngVec4Pair *val)
{
    for (; first != last; ++first) q5s_pair_copy(first, val);
}

/* 0x88264068: STLport vector::_M_fill_insert(where, n, val): shift the tail and fill in place when capacity allows, else
 * the reallocating insert 0x88266B10. The first uninitialized_copy reads v->last again (iterator copy before the test). */
void ts4_vector_vec4pair_insert_n_88264068(Q5sEngVec4PairVector *v, Q5sEngVec4Pair *where, unsigned int n, const Q5sEngVec4Pair *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            Q5sEngVec4Pair copy;
            unsigned int after;
            Q5sEngVec4Pair *old_last;
            q5s_pair_copy(&copy, val);
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_pair_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_pair_copy_backward(where, old_last - n, old_last);
                q5s_pair_fill(where, where + n, &copy);
            } else {
                q5s_pair_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_pair_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_pair_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_88266B10(v, where, val, n);
        }
    }
}
