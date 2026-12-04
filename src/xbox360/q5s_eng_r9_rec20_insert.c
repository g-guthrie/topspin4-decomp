/* Q5S eng r9: vector<32-byte record of 7 words + 2 bytes> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngRec20 { unsigned int w[7]; unsigned char b0, b1; unsigned char pad[2]; } Q5sEngRec20;
typedef struct Q5sEngRec20Vector { Q5sEngRec20 *first; Q5sEngRec20 *last; Q5sEngRec20 *end; } Q5sEngRec20Vector;
void ts4_vector_realloc_insert_882670D0(Q5sEngRec20Vector *v, Q5sEngRec20 *where, const Q5sEngRec20 *val, unsigned int n);
void ts4_fill_e20_88267688(Q5sEngRec20 *first, Q5sEngRec20 *last, const Q5sEngRec20 *src);

static __inline Q5sEngRec20 *q5s_rec20_ucopy(Q5sEngRec20 *first, Q5sEngRec20 *last, Q5sEngRec20 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngRec20 *q5s_rec20_ufill(Q5sEngRec20 *dest, unsigned int n, const Q5sEngRec20 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_rec20_assign(Q5sEngRec20 *d, const Q5sEngRec20 *s)
{
    d->w[0] = s->w[0];
    d->w[1] = s->w[1];
    d->w[2] = s->w[2];
    d->w[3] = s->w[3];
    d->w[4] = s->w[4];
    d->w[5] = s->w[5];
    d->w[6] = s->w[6];
    d->b0 = s->b0;
    d->b1 = s->b1;
}
static __inline void q5s_rec20_copy_backward(Q5sEngRec20 *first, Q5sEngRec20 *last, Q5sEngRec20 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        q5s_rec20_assign(dest, last);
    }
}
/* 0x88265678: STLport vector::_M_fill_insert(where, n, val): construction copies the whole 32 bytes, assignment is member-wise (7 words, 2 bytes), the fill is the out-of-line 0x88267688; the reallocating path is 0x882670D0. */
void ts4_vector_rec20_insert_n_88265678(Q5sEngRec20Vector *v, Q5sEngRec20 *where, unsigned int n, const Q5sEngRec20 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngRec20 *old_last;
            Q5sEngRec20 copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_rec20_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_rec20_copy_backward(where, old_last - n, old_last);
                ts4_fill_e20_88267688(where, where + n, &copy);
            } else {
                q5s_rec20_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_rec20_ucopy(where, old_last, v->last);
                v->last += after;
                ts4_fill_e20_88267688(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_882670D0(v, where, val, n);
        }
    }
}
