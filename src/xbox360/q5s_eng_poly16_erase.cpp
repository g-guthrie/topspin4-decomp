/*
 * q5s_eng_poly16_erase: vector<E>::erase(dst, src) for a 16-byte polymorphic element
 * (vptr, an 8-byte value member {a, b}, a byte flag). The tail [src, last) is copied down with the
 * implicit copy assignment (vptr untouched), the leftover [new_last, last) is destroyed by
 * 0x88266680 (virtual-dtor loop), then last = new_last; returns dst.
 *
 * Codegen note: the 8-byte pair has to be a member struct. With a/b as direct members (or through a base
 * class) the copy loop is 24 instructions off; with the member struct its inline operator= keeps its own
 * `this` induction variable (stwu r8,0x10(r9) for a/b) while the byte goes through dst-src indexing (stbx).
 * MATCH (LTCG route, context fk2_001.c + pool primer).
 */
struct Ts4Poly16Pair {
    unsigned int a;                              /* +0x04 in the element */
    unsigned int b;                              /* +0x08 */
};
struct Ts4Poly16 {
    virtual ~Ts4Poly16();
    Ts4Poly16Pair pair;                          /* +0x04 */
    unsigned char flag;                          /* +0x0C */
};
struct Ts4Poly16Vec {
    Ts4Poly16 *first;
    Ts4Poly16 *last;
};

extern "C" void ts4_loop_get_u32_off0_88266680(Ts4Poly16 *first, Ts4Poly16 *last);

static inline Ts4Poly16 *poly16_copy(const Ts4Poly16 *first, const Ts4Poly16 *last, Ts4Poly16 *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first)
        *dest = *first;
    return dest;
}

extern "C" Ts4Poly16 *ts4_poly16_vec_erase_88263300(Ts4Poly16Vec *v, Ts4Poly16 *dst, Ts4Poly16 *src)
{
    Ts4Poly16 *d = poly16_copy(src, v->last, dst);
    ts4_loop_get_u32_off0_88266680(d, v->last);
    v->last = d;
    return dst;
}
