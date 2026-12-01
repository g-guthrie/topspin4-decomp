/* Q5S eng r9: vector<16-byte {u8 tag, three words}> fill insert (Swing_DLL.xex), plain route, no flags. */
typedef struct Q5sEngTagged16 { unsigned char tag; unsigned int a, b, c; } Q5sEngTagged16;
typedef struct Q5sEngTagged16Vector { Q5sEngTagged16 *first; Q5sEngTagged16 *last; Q5sEngTagged16 *end; } Q5sEngTagged16Vector;
void ts4_vector_realloc_insert_882709C8(Q5sEngTagged16Vector *v, Q5sEngTagged16 *where, const Q5sEngTagged16 *val, unsigned int n);

static __inline Q5sEngTagged16 *q5s_tagged16_ucopy(Q5sEngTagged16 *first, Q5sEngTagged16 *last, Q5sEngTagged16 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sEngTagged16 *q5s_tagged16_ufill(Q5sEngTagged16 *dest, unsigned int n, const Q5sEngTagged16 *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_tagged16_assign(Q5sEngTagged16 *d, const Q5sEngTagged16 *s)
{
    d->tag = s->tag;
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}
static __inline void q5s_tagged16_copy_backward(Q5sEngTagged16 *first, Q5sEngTagged16 *last, Q5sEngTagged16 *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        q5s_tagged16_assign(dest, last);
    }
}
static __inline void q5s_tagged16_fill(Q5sEngTagged16 *first, Q5sEngTagged16 *last, const Q5sEngTagged16 *val)
{
    for (; first != last; ++first) q5s_tagged16_assign(first, val);
}

/* 0x88270208: STLport vector::_M_fill_insert(where, n, val): construction copies the whole 16 bytes, assignment is member-wise (tag byte, three words); the reallocating path is 0x882709C8. */
void ts4_vector_tagged16_insert_n_88270208(Q5sEngTagged16Vector *v, Q5sEngTagged16 *where, unsigned int n, const Q5sEngTagged16 *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sEngTagged16 *old_last;
            Q5sEngTagged16 copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_tagged16_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_tagged16_copy_backward(where, old_last - n, old_last);
                q5s_tagged16_fill(where, where + n, &copy);
            } else {
                q5s_tagged16_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_tagged16_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_tagged16_fill(where, old_last, &copy);
            }
        } else {
            ts4_vector_realloc_insert_882709C8(v, where, val, n);
        }
    }
}
