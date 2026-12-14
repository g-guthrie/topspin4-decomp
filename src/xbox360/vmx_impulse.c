/* The XYZ lanes of slot 12 weight angular changes. W weights the
 * linear impulse. Slot 6 is the reference point for the lever arm.
 * The point variants re-read the input after writing slot 13. */
#include "vx1_vector.h"
typedef __vector4 V;
extern const V lbl_8803E660;
#ifdef _MSC_VER
#define INL static __forceinline
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#else
#define INL static inline
#define _ReadWriteBarrier() ((void)0)
#endif

INL V cross(V a, V b)
{
    V t = __vmulfp(__vpermwi(a, 135), __vpermwi(b, 99));
    V u = __vmulfp(__vpermwi(a, 99), __vpermwi(b, 135));
    return __vsubfp(u, t);
}

INL void point_impulse(V *p, const V *impulse, const V *point)
{
    V torque;
    p[13] = __vmaddfp(*impulse, __vspltw(p[12], 3), p[13]);
    _ReadWriteBarrier();
    torque = cross(__vsubfp(*point, p[6]), *impulse);
    p[14] = __vmaddfp(p[12], torque, p[14]);
}

void ts4_point_impulse_8847ABE0(V *p, const V *impulse, const V *point)
{
    point_impulse(p, impulse, point);
}

void ts4_point_impulse_88485BD8(V *p, const V *impulse, const V *point)
{
    point_impulse(p, impulse, point);
}

void ts4_angular_impulse_884794E0(V *p, const V *impulse)
{
    const V *m = p + 1;
    V a = __vmsum3fp(m[0], *impulse);
    V b = __vmsum3fp(m[1], *impulse);
    V c = __vmsum3fp(m[2], *impulse);
    V local = __vmrghw(__vmrghw(a, c), __vmrghw(b, lbl_8803E660));
    V change = __vmulfp(p[12], local);
    V x = __vmulfp(m[0], __vspltw(change, 0));
    V xy = __vmaddfp(m[1], __vspltw(change, 1), x);
    V xyz = __vmaddfp(m[2], __vspltw(change, 2), xy);
    p[14] = __vaddfp(p[14], xyz);
}
