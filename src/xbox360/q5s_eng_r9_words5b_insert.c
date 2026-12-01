/* Q5S eng r9: vector<20-byte item of five words> fill insert, lbl_88D45B38 allocator (Swing_DLL.xex), plain route, /Oc (divw without trap). */
typedef struct Q5sEngWords5B { int w[5]; } Q5sEngWords5B;
typedef struct Q5sEngWords5BVector { Q5sEngWords5B *first; Q5sEngWords5B *last; Q5sEngWords5B *end; } Q5sEngWords5BVector;
void ts4_vector_realloc_insert_882832D0(Q5sEngWords5BVector *v, Q5sEngWords5B *where, const Q5sEngWords5B *val, unsigned int n);

static __inline Q5sEngWords5B *q5s_words5b_ucopy(Q5sEngWords5B *first, Q5sEngWords5B *last, Q5sEngWords5B *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngWords5B *q5s_words5b_ufill(Q5sEngWords5B *dest, unsigned int n, const Q5sEngWords5B *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_words5b_copy_backward(Q5sEngWords5B *first, Q5sEngWords5B *last, Q5sEngWords5B *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_words5b_fill(Q5sEngWords5B *first, Q5sEngWords5B *last, const Q5sEngWords5B *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x88281090: STLport vector::_M_fill_insert(where, n, val) for 20-byte items copied as a five-word loop; the reallocating path is 0x882832D0 (sister of 0x88278CC8). */
void ts4_vector_words5_insert_n_88281090(Q5sEngWords5BVector *v, Q5sEngWords5B *where, unsigned int n, const Q5sEngWords5B *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngWords5B *old_last;
            Q5sEngWords5B copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_words5b_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_words5b_copy_backward(where, old_last - n, old_last);
                q5s_words5b_fill(where, where + n, &copy);
            } else {
                q5s_words5b_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_words5b_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_words5b_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_882832D0(v, where, val, n);
        }
    }
}
