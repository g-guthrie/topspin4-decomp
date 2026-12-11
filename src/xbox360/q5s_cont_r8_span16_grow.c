/* std::vector<16-byte item>::_M_insert_overflow for push_back (n == 1, at_end flag) (cont, r8). */
typedef struct ContItem16 { int w[4]; } ContItem16;
typedef struct ContVec16 { ContItem16 *begin; ContItem16 *end; ContItem16 *cap; } ContVec16;
ContItem16 *ts4_if_call_seq_u32_lbl_88D45B38_8827A758(void *alloc, unsigned n);
void ts4_destroy_owned_object(void *p);
static __inline ContItem16 *ucopy(ContItem16 *first, ContItem16 *last, ContItem16 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) *dest = *first;
    return dest;
}

/* 0x8816FEE0 */
void ts4_span16_grow_and_append(ContVec16 *v, ContItem16 *where, const ContItem16 *val, unsigned char at_end)
{
    unsigned n = 1;
    unsigned size = v->end - v->begin;
    unsigned newcap = size + *(size < n ? &n : &size);
    ContItem16 *nb = newcap ? ts4_if_call_seq_u32_lbl_88D45B38_8827A758(&v->cap, newcap) : 0;
    ContItem16 *d = ucopy(v->begin, where, nb);
    if (d) *d = *val;
    d++;
    if (!at_end)
        d = ucopy(where, v->end, d);
    ts4_destroy_owned_object(v->begin);
    v->begin = nb;
    v->end = d;
    v->cap = nb + newcap;
}
