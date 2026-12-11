/* Q5S eng r9: vector<32-byte item of four doublewords> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngS64Quad { long long w[4]; } Q5sEngS64Quad;
typedef struct Q5sEngS64QuadVector { Q5sEngS64Quad *first; Q5sEngS64Quad *last; Q5sEngS64Quad *end; } Q5sEngS64QuadVector;
void ts4_vector_realloc_insert_8826E190(Q5sEngS64QuadVector *v, Q5sEngS64Quad *where, const Q5sEngS64Quad *val, unsigned int n);

static __inline Q5sEngS64Quad *q5s_s64quad_ucopy(Q5sEngS64Quad *first, Q5sEngS64Quad *last, Q5sEngS64Quad *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngS64Quad *q5s_s64quad_ufill(Q5sEngS64Quad *dest, unsigned int n, const Q5sEngS64Quad *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_s64quad_copy_backward(Q5sEngS64Quad *first, Q5sEngS64Quad *last, Q5sEngS64Quad *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_s64quad_fill(Q5sEngS64Quad *first, Q5sEngS64Quad *last, const Q5sEngS64Quad *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x8826BC38: STLport vector::_M_fill_insert(where, n, val) for 32-byte items copied as four ld/std; the reallocating path is 0x8826E190. */
void ts4_vector_s64quad_insert_n_8826BC38(Q5sEngS64QuadVector *v, Q5sEngS64Quad *where, unsigned int n, const Q5sEngS64Quad *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngS64Quad *old_last;
            Q5sEngS64Quad copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_s64quad_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_s64quad_copy_backward(where, old_last - n, old_last);
                q5s_s64quad_fill(where, where + n, &copy);
            } else {
                q5s_s64quad_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_s64quad_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_s64quad_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_8826E190(v, where, val, n);
        }
    }
}
