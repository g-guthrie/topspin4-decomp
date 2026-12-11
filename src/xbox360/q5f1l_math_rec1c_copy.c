/* Q5 F1l: Swing_DLL.xex 0x88185878 (math): std::copy (STLport random-access counted loop) over 0x1C-byte records
 * {8 one-byte members, 5 floats}, assigned member by member; returns the end of the destination. cl unrolls it by 4.
 * Sisters: q5f1g_math_rec30_copy.c, q5f2c_math_rec24_copy.c. */
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f1lBytes7 { u8 b1, b2, b3, b4, b5, b6, b7; } Q5f1lBytes7;
typedef struct Q5f1lFloats5 { float f0, f1, f2, f3, f4; } Q5f1lFloats5;
typedef struct Q5f1lRec1c {
    u8 b0;                                       /* +0x00 */
    Q5f1lBytes7 b;                               /* +0x01 */
    Q5f1lFloats5 f;                              /* +0x08 */
} Q5f1lRec1c;
static __forceinline void q5f1l_bytes7_assign(Q5f1lBytes7 *d, const Q5f1lBytes7 *s)
{
    d->b1 = s->b1; d->b2 = s->b2; d->b3 = s->b3; d->b4 = s->b4; d->b5 = s->b5; d->b6 = s->b6; d->b7 = s->b7;
}
static __forceinline void q5f1l_floats5_assign(Q5f1lFloats5 *d, const Q5f1lFloats5 *s)
{
    d->f0 = s->f0; d->f1 = s->f1; d->f2 = s->f2; d->f3 = s->f3; d->f4 = s->f4;
}
Q5f1lRec1c *ts4_rec1c_copy_88185878(Q5f1lRec1c *first, Q5f1lRec1c *last, Q5f1lRec1c *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        result->b0 = first->b0;
        q5f1l_bytes7_assign(&result->b, &first->b);
        q5f1l_floats5_assign(&result->f, &first->f);
        ++first;
        ++result;
    }
    return result;
}
