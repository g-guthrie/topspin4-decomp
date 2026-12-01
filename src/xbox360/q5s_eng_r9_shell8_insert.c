/* Q5S eng r9: vector<8-byte {Ts4TrackerShell vtable, value}> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngShell8 { const void *vtbl; unsigned int v; } Q5sEngShell8;
extern char ts4_vtbl_Ts4TrackerShell880D6B70;
typedef struct Q5sEngShell8Vector { Q5sEngShell8 *first; Q5sEngShell8 *last; Q5sEngShell8 *end; } Q5sEngShell8Vector;
void ts4_vector_realloc_insert_8826E018(Q5sEngShell8Vector *v, Q5sEngShell8 *where, const Q5sEngShell8 *val, unsigned int n);

static __inline Q5sEngShell8 *q5s_shell8_ucopy(Q5sEngShell8 *first, Q5sEngShell8 *last, Q5sEngShell8 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) { dest->vtbl = &ts4_vtbl_Ts4TrackerShell880D6B70; dest->v = first->v; }
    return dest;
}
static __inline Q5sEngShell8 *q5s_shell8_ufill(Q5sEngShell8 *dest, unsigned int n, const Q5sEngShell8 *val)
{
    for (; n; --n, ++dest)
        if (dest) { dest->vtbl = &ts4_vtbl_Ts4TrackerShell880D6B70; dest->v = val->v; }
    return dest;
}
static __inline void q5s_shell8_copy_backward(Q5sEngShell8 *first, Q5sEngShell8 *last, Q5sEngShell8 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        dest->v = last->v;
    }
}
static __inline void q5s_shell8_fill(Q5sEngShell8 *first, Q5sEngShell8 *last, const Q5sEngShell8 *val)
{
    for (; first != last; ++first) first->v = val->v;
}

/* 0x8826BA70: STLport vector::_M_fill_insert(where, n, val): construction stores the Ts4TrackerShell vtable (C alias of ??_7Ts4TrackerShell@@6B@) and copies the value, assignment copies the value only; the reallocating path is 0x8826E018. */
void ts4_vector_shell8_insert_n_8826BA70(Q5sEngShell8Vector *v, Q5sEngShell8 *where, unsigned int n, const Q5sEngShell8 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngShell8 *old_last;
            Q5sEngShell8 copy;
            copy.vtbl = &ts4_vtbl_Ts4TrackerShell880D6B70;
            copy.v = val->v;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_shell8_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_shell8_copy_backward(where, old_last - n, old_last);
                q5s_shell8_fill(where, where + n, &copy);
            } else {
                q5s_shell8_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_shell8_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_shell8_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_8826E018(v, where, val, n);
        }
    }
}
