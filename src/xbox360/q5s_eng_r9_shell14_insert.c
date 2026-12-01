/* Q5S eng r9: vector<20-byte {Ts4TrackerShell vtable, four words}> fill insert (Swing_DLL.xex), plain route, /Oc (divw without trap). */
typedef struct Q5sEngShell14 { const void *vtbl; unsigned int a, b, c, d; } Q5sEngShell14;
typedef struct Q5sEngShell14Vector { Q5sEngShell14 *first; Q5sEngShell14 *last; Q5sEngShell14 *end; } Q5sEngShell14Vector;
void ts4_vector_realloc_insert_8826E5B8(Q5sEngShell14Vector *v, Q5sEngShell14 *where, const Q5sEngShell14 *val, unsigned int n);

extern char ts4_vtbl_Ts4TrackerShell880D6B70;
Q5sEngShell14 *ts4_uninit_copy_e14_88270720(Q5sEngShell14 *first, Q5sEngShell14 *last, Q5sEngShell14 *dst);
static __inline void q5s_shell14_assign(Q5sEngShell14 *d, const Q5sEngShell14 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
}
static __inline void q5s_shell14_construct(Q5sEngShell14 *d, const Q5sEngShell14 *s)
{
    d->vtbl = &ts4_vtbl_Ts4TrackerShell880D6B70;
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
}
static __inline Q5sEngShell14 *q5s_shell14_ufill(Q5sEngShell14 *dest, unsigned int n, const Q5sEngShell14 *val)
{
    for (; n > 0; --n, ++dest)
        if (dest) q5s_shell14_construct(dest, val);
    return dest;
}
static __inline void q5s_shell14_copy_backward(Q5sEngShell14 *first, Q5sEngShell14 *last, Q5sEngShell14 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        q5s_shell14_assign(dest, last);
    }
}
static __inline void q5s_shell14_fill(Q5sEngShell14 *first, Q5sEngShell14 *last, const Q5sEngShell14 *val)
{
    for (; first != last; ++first) q5s_shell14_assign(first, val);
}

/* 0x8826C870: STLport vector::_M_fill_insert(where, n, val): the uninitialized copy is the out-of-line 0x88270720, the fill-construct loop is inline (count tested n > 0, dest read from v->last); the reallocating path is 0x8826E5B8. */
void ts4_vector_shell14_insert_n_8826C870(Q5sEngShell14Vector *v, Q5sEngShell14 *where, unsigned int n, const Q5sEngShell14 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngShell14 *old_last;
            Q5sEngShell14 copy;
            q5s_shell14_construct(&copy, val);
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                ts4_uninit_copy_e14_88270720(v->last - n, v->last, v->last);
                v->last += n;
                q5s_shell14_copy_backward(where, old_last - n, old_last);
                q5s_shell14_fill(where, where + n, &copy);
            } else {
                q5s_shell14_ufill(v->last, n - after, &copy);
                v->last += n - after;
                ts4_uninit_copy_e14_88270720(where, old_last, v->last);
                v->last += after;
                q5s_shell14_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_8826E5B8(v, where, val, n);
        }
    }
}
