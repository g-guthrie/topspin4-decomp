/* q5f1n_math: 0x88271970. Backward element-wise copy of a range of 0x68-byte records (copy_backward body);
 * returns the start of the written range. Field meaning not established.
 * Codegen notes (plain /Oc): the counted loop `n = last - first; n > 0` is unrolled by four; the record's tail from
 * +0x0C is a nested struct with a forced-inline operator=, which is what biases the induction pointers by +0x14
 * (nested start + 8). A flat record uses r4/r5 unbiased; nesting from +0x04/+0x10/+0x14 gives +0x0C/+0x18/+0x1C. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1N_R68_INLINE __forceinline
#else
#define Q5F1N_R68_INLINE inline
#endif
struct Q5f1nR68B {
    float f0c;
    float f10;
    float f14;
    u32 w18;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 b1f;
    u32 w20;
    u32 w24;
    u32 w28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    float f64;
    Q5F1N_R68_INLINE Q5f1nR68B &operator=(const Q5f1nR68B &o)
    {
        f0c = o.f0c;
        f10 = o.f10;
        f14 = o.f14;
        w18 = o.w18;
        b1c = o.b1c;
        b1d = o.b1d;
        b1e = o.b1e;
        b1f = o.b1f;
        w20 = o.w20;
        w24 = o.w24;
        w28 = o.w28;
        f2c = o.f2c;
        f30 = o.f30;
        f34 = o.f34;
        f38 = o.f38;
        f3c = o.f3c;
        f40 = o.f40;
        f44 = o.f44;
        f48 = o.f48;
        f4c = o.f4c;
        f50 = o.f50;
        f54 = o.f54;
        f58 = o.f58;
        f5c = o.f5c;
        f60 = o.f60;
        f64 = o.f64;
        return *this;
    }
};
struct Q5f1nRec68 {
    float f00;
    float f04;
    float f08;
    Q5f1nR68B body;
    Q5f1nRec68 &operator=(const Q5f1nRec68 &o)
    {
        f00 = o.f00;
        f04 = o.f04;
        f08 = o.f08;
        body = o.body;
        return *this;
    }
};

extern "C" Q5f1nRec68 *ts4_rec68_copy_backward_88271970(const Q5f1nRec68 *first, const Q5f1nRec68 *last, Q5f1nRec68 *dst)
{
    int n;
    for (n = (int)(last - first); n > 0; --n)
        *--dst = *--last;
    return dst;
}
