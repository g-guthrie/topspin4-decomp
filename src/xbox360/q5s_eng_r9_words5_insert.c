/* Q5S eng r9: vector<20-byte item of five words> fill insert, direct allocator (Swing_DLL.xex), plain route, /Oc (divw without trap). */
typedef struct Q5sEngWords5 { int w[5]; } Q5sEngWords5;
typedef struct Q5sEngWords5Vector { Q5sEngWords5 *first; Q5sEngWords5 *last; Q5sEngWords5 *end; } Q5sEngWords5Vector;
void ts4_vector_realloc_insert_882792B0(Q5sEngWords5Vector *v, Q5sEngWords5 *where, const Q5sEngWords5 *val, unsigned int n);

static __inline Q5sEngWords5 *q5s_words5_ucopy(Q5sEngWords5 *first, Q5sEngWords5 *last, Q5sEngWords5 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngWords5 *q5s_words5_ufill(Q5sEngWords5 *dest, unsigned int n, const Q5sEngWords5 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_words5_copy_backward(Q5sEngWords5 *first, Q5sEngWords5 *last, Q5sEngWords5 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_words5_fill(Q5sEngWords5 *first, Q5sEngWords5 *last, const Q5sEngWords5 *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x88278CC8: STLport vector::_M_fill_insert(where, n, val) for 20-byte items copied as a five-word loop; the reallocating path is 0x882792B0. */
void ts4_vector_words5_insert_n_88278CC8(Q5sEngWords5Vector *v, Q5sEngWords5 *where, unsigned int n, const Q5sEngWords5 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngWords5 *old_last;
            Q5sEngWords5 copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_words5_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_words5_copy_backward(where, old_last - n, old_last);
                q5s_words5_fill(where, where + n, &copy);
            } else {
                q5s_words5_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_words5_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_words5_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_882792B0(v, where, val, n);
        }
    }
}
