/* Swing_DLL.xex 0x8890D868 (input): clip every polyline of a strip set (lists first..last, 8 bytes each) to the
 * band between a.y and b.y, appending the point pairs to out; lists alternate direction by their index from
 * the array base (+0x10): even index ascending, odd descending with the bounds swapped. Returns the pair count.
 * Plain route, /Oc. Codegen note: the parity test is a byte (`(unsigned char)(~idx & 1)` gives
 * srawi; nor; clrlwi; cmplwi), a plain `!(idx & 1)` folds into rlwinm; cmpwi. */
#include "w6a_types.h"
typedef struct Q5f2kVecList { __vector4 *begin; __vector4 *end; } Q5f2kVecList;
typedef struct Q5f2kStrips { char p0[0x10]; Q5f2kVecList *base; char p14[4]; Q5f2kVecList *first; Q5f2kVecList *last; } Q5f2kStrips;
int ts4_polyline_clip_y_ascending_88179B48(const Q5f2kVecList *l, __vector4 *out, __vector4 lo, __vector4 hi);
int ts4_polyline_clip_y_descending_88179C68(const Q5f2kVecList *l, __vector4 *out, __vector4 lo, __vector4 hi);
int ts4_input_strips_clip_y_8890D868(Q5f2kStrips *self, __vector4 *out, __vector4 a, __vector4 b);
int ts4_input_strips_clip_y_8890D868(Q5f2kStrips *self, __vector4 *out, __vector4 a, __vector4 b)
{
    Q5f2kVecList *end = self->last;
    Q5f2kVecList *p = self->first;
    int n = 0;
    Q5f2kVecList *base = self->base;
    __vector4 ya = __vspltw(a, 1);
    __vector4 yb = __vspltw(b, 1);
    for (; p != end; ++p) {
        if ((unsigned char)(~(p - base) & 1))
            n += ts4_polyline_clip_y_ascending_88179B48(p, out + n * 2, ya, yb);
        else
            n += ts4_polyline_clip_y_descending_88179C68(p, out + n * 2, yb, ya);
    }
    return n;
}
