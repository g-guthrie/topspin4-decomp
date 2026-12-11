/*
 * Q5S math r7: clip a polyline of points (vec4, sorted along y) to the band [lo.y, hi.y].
 */
#include "w6a_types.h"

typedef struct Q5sVecList { __vector4 *begin; __vector4 *end; } Q5sVecList;

/* prev + (c - prev) * saturate((target - prev).y / (c - prev).y), all lanes from the y lane. */
static __inline __vector4 q5s_cross(__vector4 prev, __vector4 c, __vector4 target, __vector4 zero)
{
    __vector4 d = __vsubfp(c, prev);
    __vector4 t = __vspltw(__vmulfp(__vrefp(d), __vsubfp(target, prev)), 1);
    t = __vmaxfp(zero, __vminfp(t, __vupkd3d(zero, 0)));
    return __vmaddfp(d, t, prev);
}

static __inline unsigned char q5s_all_ge(__vector4 a, __vector4 b)
{
    unsigned int cr;
    __vcmpgefpR(a, b, &cr);
    return (cr & 0x80) == 0x80;
}

static __inline unsigned char q5s_all_zero(__vector4 a, __vector4 zero)
{
    unsigned int cr;
    __vcmpeqfpR(a, zero, &cr);
    return (cr & 0x80) == 0x80;
}

/* Swing_DLL.xex 0x88179B48: points ascending in y. Returns 0 when the band misses the polyline; else
 * out[0] = point where y first reaches lo, out[1] = point where y first reaches hi (or the last point). */
int ts4_polyline_clip_y_ascending_88179B48(const Q5sVecList *l, __vector4 *out, __vector4 lo, __vector4 hi)
{
    __vector4 *p = l->begin;
    __vector4 *e = l->end;
    __vector4 zero = __vspltisw(0);
    int result = 0;
    __vector4 prev = *p;
    __vector4 c;
    __vector4 a;
    if (q5s_all_zero(__vor(__vcmpgefp(__vspltw(prev, 1), hi), __vcmpgefp(lo, __vspltw(e[-1], 1))), zero) != 0) {
        for (p++; p != e; p++) {
            c = *p;
            if (q5s_all_ge(__vspltw(c, 1), lo) != 0) {
                result = 1;
                a = q5s_cross(prev, c, lo, zero);
                for (; p != e; p++) {
                    c = *p;
                    if (q5s_all_ge(__vspltw(c, 1), hi) != 0) {
                        prev = q5s_cross(prev, c, hi, zero);
                        break;
                    }
                    prev = c;
                }
                out[0] = a;
                out[1] = prev;
                break;
            }
            prev = c;
        }
    }
    return result;
}

/* Swing_DLL.xex 0x88179C68: points descending in y (mirror of 0x88179B48). Returns 0 when the band misses the polyline; else
 * out[0] = point where y first reaches lo (from above), out[1] = point where y first reaches hi (or the last point). */
int ts4_polyline_clip_y_descending_88179C68(const Q5sVecList *l, __vector4 *out, __vector4 lo, __vector4 hi)
{
    __vector4 *p = l->begin;
    __vector4 *e = l->end;
    __vector4 zero = __vspltisw(0);
    int result = 0;
    __vector4 prev = *p;
    __vector4 c;
    __vector4 a;
    if (q5s_all_zero(__vor(__vcmpgefp(__vspltw(e[-1], 1), lo), __vcmpgefp(hi, __vspltw(prev, 1))), zero) != 0) {
        for (p++; p != e; p++) {
            c = *p;
            if (q5s_all_ge(lo, __vspltw(c, 1)) != 0) {
                result = 1;
                a = q5s_cross(prev, c, lo, zero);
                for (; p != e; p++) {
                    c = *p;
                    if (q5s_all_ge(hi, __vspltw(c, 1)) != 0) {
                        prev = q5s_cross(prev, c, hi, zero);
                        break;
                    }
                    prev = c;
                }
                out[0] = a;
                out[1] = prev;
                break;
            }
            prev = c;
        }
    }
    return result;
}
