/*
 * q5s_eng_poly20_erase: vector<E>::erase(dst, src) for a 20-byte polymorphic element (vptr + four words).
 * Tail [src, last) is copied down with the implicit copy assignment (vptr untouched), the leftover
 * [new_last, last) is destroyed by 0x8826DFB8 (virtual-dtor loop), last = new_last; returns dst.
 * Same shape as q5s_eng_poly16_erase.cpp; here plain word members match (the divw count and ctr loop
 * come from the 20-byte stride). MATCH (LTCG, context fk2_002.c + pool primer).
 */
struct Ts4Poly20 {
    virtual ~Ts4Poly20();
    unsigned int a;                              /* +0x04 */
    unsigned int b;                              /* +0x08 */
    unsigned int c;                              /* +0x0C */
    unsigned int d;                              /* +0x10 */
};
struct Ts4Poly20Vec {
    Ts4Poly20 *first;
    Ts4Poly20 *last;
};

extern "C" void ts4_loop_get_u32_off0_8826DFB8(Ts4Poly20 *first, Ts4Poly20 *last);

static inline Ts4Poly20 *poly20_copy(const Ts4Poly20 *first, const Ts4Poly20 *last, Ts4Poly20 *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first)
        *dest = *first;
    return dest;
}

extern "C" Ts4Poly20 *ts4_poly20_vec_erase_8826B898(Ts4Poly20Vec *v, Ts4Poly20 *dst, Ts4Poly20 *src)
{
    Ts4Poly20 *d = poly20_copy(src, v->last, dst);
    ts4_loop_get_u32_off0_8826DFB8(d, v->last);
    v->last = d;
    return dst;
}
