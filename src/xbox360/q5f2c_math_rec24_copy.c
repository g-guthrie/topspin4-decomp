/* Swing_DLL.xex 0x8816AE68: std::copy (STLport random-access __copy, counted loop) over 0x24-byte records of
 * four words and five floats, assigned member-wise; returns the end of the destination. cl unrolls it by 4. */
typedef unsigned int u32;
typedef struct Q5f2cRec24 { u32 a, b, c, d; float e, f, g, h, i; } Q5f2cRec24;
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void q5f2c_rec24_assign(Q5f2cRec24 *d, const Q5f2cRec24 *s)
{
    d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d;
    d->e = s->e; d->f = s->f; d->g = s->g; d->h = s->h; d->i = s->i;
}
Q5f2cRec24 *ts4_rec24_copy_8816AE68(Q5f2cRec24 *first, Q5f2cRec24 *last, Q5f2cRec24 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        q5f2c_rec24_assign(result, first);
        ++first;
        ++result;
    }
    return result;
}
