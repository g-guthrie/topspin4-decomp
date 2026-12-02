/* Q5S eng r13: vector<0x204-byte record {char text[0x200]; int x}> fill insert (Swing_DLL.xex), plain route, /Oc.
 * The element assignment copies the text with a byte loop (kept as a loop in copy_backward, turned into _blkmov where
 * the source is the local copy); construction is a whole-struct memcpy. */
typedef struct Q5sEngText200 { char b[0x200]; } Q5sEngText200;
typedef struct Q5sEngRec204 { Q5sEngText200 s; int x; } Q5sEngRec204;
typedef struct Q5sEngRec204Vector { Q5sEngRec204 *first; Q5sEngRec204 *last; Q5sEngRec204 *end; } Q5sEngRec204Vector;
void ts4_vector_realloc_insert_881B9D40(Q5sEngRec204Vector *v, Q5sEngRec204 *where, const Q5sEngRec204 *val, unsigned int n);

static __inline void asg(Q5sEngRec204 *d, const Q5sEngRec204 *s)
{
    int i;
    for (i = 0; i < 0x200; i++) d->s.b[i] = s->s.b[i];
    d->x = s->x;
}
static __inline Q5sEngRec204 *ucopy(Q5sEngRec204 *first, Q5sEngRec204 *last, Q5sEngRec204 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngRec204 *ufill(Q5sEngRec204 *dest, unsigned int n, const Q5sEngRec204 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void copy_backward(Q5sEngRec204 *first, Q5sEngRec204 *last, Q5sEngRec204 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        asg(dest, last);
    }
}
static __inline void fill(Q5sEngRec204 *first, Q5sEngRec204 *last, const Q5sEngRec204 *val)
{
    for (; first != last; ++first) asg(first, val);
}

/* 0x881B9438: STLport vector::_M_fill_insert(where, n, val); the reallocating path is 0x881B9D40. */
void ts4_vector_rec204_insert_n_881B9438(Q5sEngRec204Vector *v, Q5sEngRec204 *where, unsigned int n, const Q5sEngRec204 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngRec204 *old_last;
            Q5sEngRec204 copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                ucopy(v->last - n, v->last, v->last);
                v->last += n;
                copy_backward(where, old_last - n, old_last);
                fill(where, where + n, &copy);
            } else {
                ufill(old_last, n - after, &copy);
                v->last += n - after;
                ucopy(where, old_last, v->last);
                v->last += after;
                fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_881B9D40(v, where, val, n);
        }
    }
}
