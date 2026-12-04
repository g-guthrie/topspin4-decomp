/*
 * Q5S ctrl: stick sample on the controller wheel (Swing_DLL.xex), LTCG route, /Oc.
 *
 * 0x8867CFF0: out = {heading of dir (atan2(z, x)), length of dir}; picks the wheel row pair for it
 *             (ts4_ctrl_wheel_pick_88670370) and clamps the length to the blended last threshold of the
 *             two rows.
 */
#include "vx1_vector.h"
#include "include/ts4/containers.h"

typedef struct Q5sWheelStick { char _pad00[0x48]; Ts4RelArray rows; } Q5sWheelStick;
typedef struct Q5sWheelStickOwner { char _pad00[8]; Q5sWheelStick *wheel; } Q5sWheelStickOwner;
typedef struct Q5sWheelStickPick { unsigned lo; unsigned hi; unsigned row; unsigned next; float frac; float t; } Q5sWheelStickPick;

extern const float g_ts4_event_value;
void ts4_ctrl_wheel_pick_88670370(Q5sWheelStickOwner *self, const float *in, Q5sWheelStickPick *out);
double fn_88564BF8(double y, double x);

#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif

static const float q5s_wheel_stick_zero = 0.0f;

typedef union Q5sWheelStickVec { __vector4 v; float f[4]; } Q5sWheelStickVec;

static __inline float q5s_wheel_stick_len3(__vector4 v)
{
    __vector4 half = __vcfsx(__vspltisw(1), 1);
    __vector4 zero = __vspltisw(0);
    __vector4 len_sq = __vmsum3fp(v, v);
    __vector4 r = __vrsqrtefp(len_sq);
    __vector4 is_zero = __vcmpeqfp(len_sq, zero);
    __vector4 step = __vnmsubfp(__vmulfp(len_sq, half), __vmulfp(r, r), half);
    Q5sWheelStickVec o;
    r = __vmaddfp(r, step, r);
    o.v = __vsel(__vmulfp(len_sq, r), len_sq, is_zero);
    return o.f[0];
}

static __inline Ts4RelArray *q5s_wheel_stick_row(Ts4RelArray *r, unsigned i)
{
    return (Ts4RelArray *)((char *)r + (r->offset + i * sizeof(Ts4RelArray12)));
}

static __inline float q5s_wheel_stick_at(Ts4RelArray *r, unsigned i)
{
    return *(float *)((char *)r + (i * 4 + r->offset));
}

/* 0x8867CFF0 */
void ts4_ctrl_wheel_stick_sample_8867CFF0(Q5sWheelStickOwner *self, float *out, __vector4 dir)
{
    int op1_pad0 = 0, op1_pad1 = 0, op1_pad2 = 0; /* operand-order pads: fix add r8,r9,r8 order */
    Q5sWheelStick *w = self->wheel;
    float zero;
    Q5sWheelStickPick pick;
    Ts4RelArray *a, *b;
    float len, va, v;
    unsigned n;
    len = q5s_wheel_stick_len3(dir);
    out[0] = (float)fn_88564BF8(dir.v[2], dir.v[0]);
    out[1] = len;
    pick.lo = 0;
    pick.hi = 0;
    pick.row = 0;
    pick.next = 0;
    zero = q5s_wheel_stick_zero;
    pick.frac = zero;
    pick.t = zero;
    ts4_ctrl_wheel_pick_88670370(self, out, &pick);
    a = q5s_wheel_stick_row(&w->rows, pick.row);
    b = q5s_wheel_stick_row(&w->rows, pick.next);
    n = a->count;
    va = q5s_wheel_stick_at(a, n - 1);
    v = va + (q5s_wheel_stick_at(b, n - 1) - va) * pick.frac;
    out[1] = __fself(len - v - q5s_wheel_stick_zero, v, len);
    (void)op1_pad0; (void)op1_pad1; (void)op1_pad2;
}
