/* Q5S eng r9: vector<8-byte {int, int}> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngIntPair { int x, y; } Q5sEngIntPair;
typedef struct Q5sEngIntPairVector { Q5sEngIntPair *first; Q5sEngIntPair *last; Q5sEngIntPair *end; } Q5sEngIntPairVector;
void ts4_vector_realloc_insert_881B6B28(Q5sEngIntPairVector *v, Q5sEngIntPair *where, const Q5sEngIntPair *val, unsigned int n);

static __inline void q5s_intpair_construct(Q5sEngIntPair *d, const Q5sEngIntPair *s) { d->x = s->x; d->y = s->y; }
static __inline Q5sEngIntPair *q5s_intpair_ucopy(Q5sEngIntPair *first, Q5sEngIntPair *last, Q5sEngIntPair *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) q5s_intpair_construct(dest, first);
    return dest;
}
static __inline Q5sEngIntPair *q5s_intpair_ufill(Q5sEngIntPair *dest, unsigned int n, const Q5sEngIntPair *val)
{
    for (; n; --n, ++dest)
        if (dest) q5s_intpair_construct(dest, val);
    return dest;
}
static __inline void q5s_intpair_copy_backward(Q5sEngIntPair *first, Q5sEngIntPair *last, Q5sEngIntPair *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_intpair_fill(Q5sEngIntPair *first, Q5sEngIntPair *last, const Q5sEngIntPair *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x881B4A00: STLport vector::_M_fill_insert(where, n, val): construction copies the two fields, assignment copies the item as one doubleword; the reallocating path is 0x881B6B28. */
void ts4_vector_intpair_insert_n_881B4A00(Q5sEngIntPairVector *v, Q5sEngIntPair *where, unsigned int n, const Q5sEngIntPair *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngIntPair *old_last;
            Q5sEngIntPair copy;
            q5s_intpair_construct(&copy, val);
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_intpair_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_intpair_copy_backward(where, old_last - n, old_last);
                q5s_intpair_fill(where, where + n, &copy);
            } else {
                q5s_intpair_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_intpair_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_intpair_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_881B6B28(v, where, val, n);
        }
    }
}
