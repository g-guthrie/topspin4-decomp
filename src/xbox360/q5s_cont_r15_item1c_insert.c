/* Q5S cont r15: vector<28-byte item of seven words> fill insert (Swing_DLL.xex), plain route, /Oc (divw without trap); reallocating path is ts4_span28_grow_and_append (0x88170408). */
typedef struct Q5sContItem1C { int w[7]; } Q5sContItem1C;
typedef struct Q5sContItem1CVector { Q5sContItem1C *first; Q5sContItem1C *last; Q5sContItem1C *end; } Q5sContItem1CVector;
void ts4_span28_grow_and_append(Q5sContItem1CVector *v, Q5sContItem1C *where, const Q5sContItem1C *val, unsigned int n, unsigned char at_end);

static __inline Q5sContItem1C *q5s_cont_item1c_ucopy(Q5sContItem1C *first, Q5sContItem1C *last, Q5sContItem1C *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline Q5sContItem1C *q5s_cont_item1c_ufill(Q5sContItem1C *dest, unsigned int n, const Q5sContItem1C *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}
static __inline void q5s_cont_item1c_copy_backward(Q5sContItem1C *first, Q5sContItem1C *last, Q5sContItem1C *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        --dest; --last;
        *dest = *last;
    }
}
static __inline void q5s_cont_item1c_fill(Q5sContItem1C *first, Q5sContItem1C *last, const Q5sContItem1C *val)
{
    for (; first != last; ++first) *first = *val;
}

/* 0x88170B80: STLport vector::_M_fill_insert(where, n, val) for 28-byte items copied as a seven-word loop. */
void ts4_vector_item1c_insert_n_88170B80(Q5sContItem1CVector *v, Q5sContItem1C *where, unsigned int n, const Q5sContItem1C *val)
{
    if (n != 0) {
        if ((unsigned int)(v->end - v->last) >= n) {
            unsigned int after;
            Q5sContItem1C *old_last;
            Q5sContItem1C copy = *val;
            old_last = v->last;
            after = old_last - where;
            if (after > n) {
                q5s_cont_item1c_ucopy(v->last - n, v->last, v->last);
                v->last += n;
                q5s_cont_item1c_copy_backward(where, old_last - n, old_last);
                q5s_cont_item1c_fill(where, where + n, &copy);
            } else {
                q5s_cont_item1c_ufill(old_last, n - after, &copy);
                v->last += n - after;
                q5s_cont_item1c_ucopy(where, old_last, v->last);
                v->last += after;
                q5s_cont_item1c_fill(where, old_last, &copy);
            }
        } else {
            ts4_span28_grow_and_append(v, where, val, n, 0);
        }
    }
}
