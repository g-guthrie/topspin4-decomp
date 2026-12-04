/* Q5S eng r9: vector<{u32, u32, u32}> fill insert (Swing_DLL.xex), plain route, /Oc (divw without trap). */
typedef struct Q5sEngU32Triple { unsigned int a, b, c; } Q5sEngU32Triple;
typedef struct Q5sEngU32TripleVector { Q5sEngU32Triple *first; Q5sEngU32Triple *last; Q5sEngU32Triple *end; } Q5sEngU32TripleVector;
void ts4_vector_realloc_insert_881595C0(Q5sEngU32TripleVector *v, Q5sEngU32Triple *where, const Q5sEngU32Triple *val, unsigned int n);

static __inline Q5sEngU32Triple *q5s_u32triple_ucopy(Q5sEngU32Triple *dest, Q5sEngU32Triple *first, Q5sEngU32Triple *last)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngU32Triple *q5s_u32triple_ufill(Q5sEngU32Triple *dest, unsigned int n, const Q5sEngU32Triple *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_u32triple_copy_backward(Q5sEngU32Triple *first, Q5sEngU32Triple *last, Q5sEngU32Triple *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_u32triple_fill(Q5sEngU32Triple *first, Q5sEngU32Triple *last, const Q5sEngU32Triple *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x88264928: STLport vector::_M_fill_insert(where, n, val) for 12-byte items, with a local copy of val; the
 * reallocating path is 0x881595C0. The uninitialized-copy helper binds dest first (n*12 is formed before the dest copy). */
void ts4_vector_u32triple_insert_n_88264928(Q5sEngU32TripleVector *v, Q5sEngU32Triple *where, unsigned int n, const Q5sEngU32Triple *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngU32Triple *old_last;
            Q5sEngU32Triple copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_u32triple_ucopy(v->last, v->last - n, v->last);
                v->last += n;
                q5s_u32triple_copy_backward(where, old_last - n, old_last);
                q5s_u32triple_fill(where, where + n, &copy);
            } else {
                q5s_u32triple_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_u32triple_ucopy(v->last, where, old_last);
                v->last += after;
                q5s_u32triple_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_881595C0(v, where, val, n);
        }
    }
}
