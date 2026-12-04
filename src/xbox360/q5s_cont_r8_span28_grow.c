/* std::vector<0x1C-byte item>::_M_insert_overflow (n copies of *val at where, at_end flag) (cont, r8). */
typedef struct ContItem1C { int w[7]; } ContItem1C;
typedef struct ContVec1C { ContItem1C *begin; ContItem1C *end; ContItem1C *cap; } ContVec1C;
ContItem1C *ts4_if_call_seq_u32_lbl_88D45B38_88278A68(void *alloc, unsigned n);
void ts4_destroy_owned_object(void *p);
static __inline ContItem1C *ucopy(ContItem1C *first, ContItem1C *last, ContItem1C *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}
static __inline ContItem1C *ufill(ContItem1C *dest, unsigned n, const ContItem1C *val)
{
    for (; n; --n, ++dest)
        if (dest) *dest = *val;
    return dest;
}

/* 0x88170408 */
void ts4_span28_grow_and_append(ContVec1C *v, ContItem1C *where, const ContItem1C *val, unsigned n, unsigned char at_end)
{
    unsigned size = v->end - v->begin;
    unsigned newcap = size + *(size < n ? &n : &size);
    ContItem1C *nb = newcap ? ts4_if_call_seq_u32_lbl_88D45B38_88278A68(&v->cap, newcap) : 0;
    ContItem1C *d = ucopy(v->begin, where, nb);
    if (n == 1) {
        if (d) *d = *val;
        d++;
    } else {
        d = ufill(d, n, val);
    }
    if (!at_end)
        d = ucopy(where, v->end, d);
    ts4_destroy_owned_object(v->begin);
    v->begin = nb;
    v->end = d;
    v->cap = nb + newcap;
}
