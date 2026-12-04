/* 0x881A9BE8 (LTCG /Oc): copy(first, last, dest) for a 0x30-byte record (six words, three floats,
 * four bytes, a word, a float), assigned member by member; returns the end of dest.
 * The compiler unrolls the count loop by 4. An implicit (block) struct copy does not match. */
typedef unsigned int u32; typedef unsigned char u8;
struct Ts4Rec30 {
    u32 w0, w1, w2, w3, w4, w5;
    float f0, f1, f2;
    u8 b0, b1, b2, b3;
    u32 w6;
    float f3;
    Ts4Rec30 &operator=(const Ts4Rec30 &o) {
        w0 = o.w0; w1 = o.w1; w2 = o.w2; w3 = o.w3; w4 = o.w4; w5 = o.w5;
        f0 = o.f0; f1 = o.f1; f2 = o.f2;
        b0 = o.b0; b1 = o.b1; b2 = o.b2; b3 = o.b3;
        w6 = o.w6; f3 = o.f3;
        return *this;
    }
};
extern "C" Ts4Rec30 *ts4_rec30_copy_881A9BE8(const Ts4Rec30 *first, const Ts4Rec30 *last, Ts4Rec30 *dest) {
    for (int n = last - first; n > 0; --n) { *dest = *first; ++dest; ++first; }
    return dest;
}
