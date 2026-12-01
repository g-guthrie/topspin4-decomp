/* Q5S eng r9: vector<{u16, u16}> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngU16Pair { unsigned short x, y; } Q5sEngU16Pair;
typedef struct Q5sEngU16PairVector { Q5sEngU16Pair *first; Q5sEngU16Pair *last; Q5sEngU16Pair *end; } Q5sEngU16PairVector;
void ts4_vector_realloc_insert_88266EF8(Q5sEngU16PairVector *v, Q5sEngU16Pair *where, const Q5sEngU16Pair *val, unsigned int n);

static __inline Q5sEngU16Pair *q5s_u16pair_ucopy(Q5sEngU16Pair *first, Q5sEngU16Pair *last, Q5sEngU16Pair *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngU16Pair *q5s_u16pair_ufill(Q5sEngU16Pair *dest, unsigned int n, const Q5sEngU16Pair *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_u16pair_copy_backward(Q5sEngU16Pair *first, Q5sEngU16Pair *last, Q5sEngU16Pair *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_u16pair_fill(Q5sEngU16Pair *first, Q5sEngU16Pair *last, const Q5sEngU16Pair *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x88264C80: STLport vector::_M_fill_insert(where, n, val) for 4-byte {u16, u16} items; val is read through at every
 * store (no local copy), the reallocating path is 0x88266EF8. */
void ts4_vector_u16pair_insert_n_88264C80(Q5sEngU16PairVector *v, Q5sEngU16Pair *where, unsigned int n, const Q5sEngU16Pair *__restrict val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngU16Pair *old_last;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_u16pair_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_u16pair_copy_backward(where, old_last - n, old_last);
                q5s_u16pair_fill(where, where + n, val);
            } else {
                q5s_u16pair_ufill(old_last, n - after, val);
                v->last += n - after;
                q5s_u16pair_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_u16pair_fill(where, old_last, val);
            }
        } else {
            ts4_vector_realloc_insert_88266EF8(v, where, val, n);
        }
    }
}
