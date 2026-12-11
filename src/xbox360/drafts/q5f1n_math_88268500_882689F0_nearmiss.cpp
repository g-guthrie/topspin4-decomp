/* NEAR MISS 0x88268500 (6 words off) and 0x882689F0 (3 words off), plain /Oc (LTCG gives the same).
 * Range copy / backward copy of 0x84-byte records (counted `n = last - first; n > 0` loops, unrolled by four).
 * Only difference: `mtctr r7` (count of the NEXT block copy) against the lfs/stfs pair beside it, in the third
 * unrolled copy (+0x2c4, both functions) and in the remainder loop head of 0x88268500 (+0x3fc). Everything else,
 * including the +0x10 biased induction pointers, is identical.
 * What gives this shape: the two five-word members are struct-typed (block copy loops lwzu/stwu; `u32 a[5]` with
 * for loops is unrolled and the outer loop then is not), and part of the record is a nested struct with a
 * __forceinline operator= (without nesting the pointers are r3/r5 unbiased; nesting from +0x04 or +0x08 to the end
 * or to +0x30/+0x44/+0x58 gives the +0x10 bias; from +0x0C: +0x14, from +0x10: +0x18).
 * No change: loop spellings (for/while, increment order), void operator=, pointer assign(), outer operator=
 * forced inline, member types (int/float arrays, named words), no /Oc. Breaks the unroll: `0 < n`, do-while,
 * `first != last` loops, compiler-generated operator= (not inlined when nested; unbiased when flat). */
typedef unsigned char u8;
typedef unsigned int u32;

#ifdef _MSC_VER
#define Q5F1N_R84_INLINE __forceinline
#else
#define Q5F1N_R84_INLINE inline
#endif

struct Q5f1nRec84Five { u32 v[5]; };

struct Q5f1nRec84Body {
    u32 w08;                 /* +0x08, not assigned */
    float f0c;               /* +0x0C */
    float f10, f14, f18, f1c, f20, f24, f28, f2c; /* +0x10 */
    u32 w30, w34, w38, w3c, w40; /* +0x30 */
    Q5f1nRec84Five a44;      /* +0x44 */
    Q5f1nRec84Five a58;      /* +0x58 */
    u32 w6c;                 /* +0x6C */
    float f70;               /* +0x70 */
    u32 w74, w78, w7c;       /* +0x74 */
    u8 b80;                  /* +0x80 */

    Q5F1N_R84_INLINE Q5f1nRec84Body &operator=(const Q5f1nRec84Body &o)
    {
        f0c = o.f0c;
        f10 = o.f10; f14 = o.f14; f18 = o.f18; f1c = o.f1c;
        f20 = o.f20; f24 = o.f24; f28 = o.f28; f2c = o.f2c;
        w30 = o.w30; w34 = o.w34; w38 = o.w38; w3c = o.w3c; w40 = o.w40;
        a44 = o.a44;
        a58 = o.a58;
        w6c = o.w6c;
        f70 = o.f70;
        w74 = o.w74; w78 = o.w78; w7c = o.w7c;
        b80 = o.b80;
        return *this;
    }
};

struct Q5f1nRec84 {
    u32 w00;                 /* +0x00, not assigned */
    u32 w04;                 /* +0x04 */
    Q5f1nRec84Body body;     /* +0x08 */

    Q5f1nRec84 &operator=(const Q5f1nRec84 &o)
    {
        w04 = o.w04;
        body = o.body;
        return *this;
    }
};

extern "C" Q5f1nRec84 *fn_88268500(const Q5f1nRec84 *first, const Q5f1nRec84 *last, Q5f1nRec84 *dst)
{
    int n;
    for (n = (int)(last - first); n > 0; --n, ++first, ++dst)
        *dst = *first;
    return dst;
}

extern "C" Q5f1nRec84 *fn_882689F0(const Q5f1nRec84 *first, const Q5f1nRec84 *last, Q5f1nRec84 *dst)
{
    int n;
    for (n = (int)(last - first); n > 0; --n)
        *--dst = *--last;
    return dst;
}
