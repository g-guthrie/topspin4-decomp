/* Q5S eng r9: vector<16-byte item of four words> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngU32Quad { unsigned int a, b, c, d; } Q5sEngU32Quad;
typedef struct Q5sEngU32QuadVector { Q5sEngU32Quad *first; Q5sEngU32Quad *last; Q5sEngU32Quad *end; } Q5sEngU32QuadVector;
void fn_8817A2A0(Q5sEngU32QuadVector *v, Q5sEngU32Quad *where, const Q5sEngU32Quad *val, unsigned int n);

static __inline Q5sEngU32Quad *q5s_u32quad_ucopy(Q5sEngU32Quad *first, Q5sEngU32Quad *last, Q5sEngU32Quad *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngU32Quad *q5s_u32quad_ufill(Q5sEngU32Quad *dest, unsigned int n, const Q5sEngU32Quad *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_u32quad_copy_backward(Q5sEngU32Quad *first, Q5sEngU32Quad *last, Q5sEngU32Quad *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_u32quad_fill(Q5sEngU32Quad *first, Q5sEngU32Quad *last, const Q5sEngU32Quad *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x882645F8: STLport vector::_M_fill_insert(where, n, val) for 16-byte items; the local copy of val lives on the stack and is re-read per store; the reallocating path is 0x8817A2A0. */
void ts4_vector_u32quad_insert_n_882645F8(Q5sEngU32QuadVector *v, Q5sEngU32Quad *where, unsigned int n, const Q5sEngU32Quad *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngU32Quad *old_last;
            Q5sEngU32Quad copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_u32quad_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_u32quad_copy_backward(where, old_last - n, old_last);
                q5s_u32quad_fill(where, where + n, &copy);
            } else {
                q5s_u32quad_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_u32quad_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_u32quad_fill(where, old_last, &copy);
            }
        } else {
            fn_8817A2A0(v, where, val, n);
        }
    }
}
