/* nearmiss: 54 off per perm_auto (131 candidates, best = this structure); blocker: the target keeps the vector
 * coefficient loads (lbl_880D1A70/80/90) late and needs no r31 spill (frame 0x10; ours std r31, frame 0x20), and
 * adds (d2 + d1) + d0. The body is the SDK vector-math scalar-sine inline (range reduce with mfcr/lfsx sign table,
 * then vmsum4fp over 1,r,r^2,r^3 and higher powers); its exact source form lives in the proprietary SDK header we
 * cannot use, which is the missing piece. Sisters with the same blocker: 0x8817B500 (cos: 1AA0/1AB0/1AC0,
 * splat lane 2), 0x88187FA8 and 0x881BD4B8 (sincos(float *s, float *c, float a)). The r/-r sign select itself
 * already matches: __fself(y - kZero, r, -r) with a file-static kZero. */
/* 0x8817B3F8: scalar sin(x) via range reduction to [-pi, pi] and a vector polynomial. */
#include "vx1_vector.h"
extern double fabs(double);
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif

extern const float g_ts4_script_constants[];
static const float kZero = 0.0f;
extern const float lbl_880C88DC; /* pi */
extern const float lbl_880C8F18; /* 2 pi */
extern const __vector4 lbl_880D1A70;
extern const __vector4 lbl_880D1A80;
extern const __vector4 lbl_880D1A90;

typedef union SinVec { __vector4 v; float f[4]; } SinVec;

float __fself(float, float, float);
#ifdef _MSC_VER
#pragma intrinsic(__fself)
#endif


float ts4_scalar_sin_8817B3F8(float x)
{
    SinVec t;
    float y, a, q, r, r2;
    __vector4 v, v2, s, p, pw, hi, hi2;
    float d0, d1, d2;

    y = lbl_880C88DC + x;
    a = y; a = (float)fabs(a);
    q = (float)(long long)(a * 0.15915494f);
    r = a - q * lbl_880C8F18;
    r = r - lbl_880C88DC;
    r = __fself(y - kZero, r, -r);
    t.f[0] = 1.0f;
    t.f[1] = r;
    r2 = r * r;
    t.f[2] = r2;
    t.f[3] = r2 * r;
    v = t.v;
    v2 = __vmulfp(v, v);
    s = __vspltw(v, 1);
    p = __vmulfp(v2, s);
    pw = __vspltw(p, 3);
    t.v = __vmsum4fp(p, lbl_880D1A70);
    d0 = t.f[0];
    pw = __vmulfp(pw, s);
    hi = __vmulfp(p, pw);
    hi2 = __vmulfp(hi, pw);
    t.v = __vmsum4fp(hi, lbl_880D1A80);
    d1 = t.f[0];
    t.v = __vmsum4fp(hi2, lbl_880D1A90);
    d2 = t.f[0];
    return d0 + (d1 + d2);
}
