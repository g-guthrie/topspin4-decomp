/* nearmiss: 35 off (LTCG /Oc + pp1_pool_primer.c), size 0xc0 vs 0xc4; 0x8876D498 quadratic root pick.
 * Solved parts: two un-CSEd fsqrts need one __fsqrts and one (float)sqrt(); 4.0/0.0/0.5 are
 * memory floats (lbl_880C8F9C, lbl_8814B910[-0x134], lbl_8814B910[0]), eps/-0.5 literals;
 * passing a,b,c through the forceinline gives the f12/f13 order.
 * Blocker: target keeps 0.0 in f11 plus a copy `fmr f1,f11` (result) and loads it before eps;
 * cl coalesces result and zero into f1 here in every form tried (multi-return, single return,
 * x1/x2 pre-initialised), which also flips the block order of the tail. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#ifdef _MSC_VER
extern float __fsqrts(float);
extern double fabs(double);
extern double sqrt(double);
#pragma intrinsic(__fsqrts, fabs, sqrt)
#else
static float __fsqrts(float x) { return x; }
extern double fabs(double);
extern double sqrt(double);
#endif
typedef unsigned int u32;
extern float lbl_880C8F9C;
extern float lbl_8814B910[];
#define lbl_8814B440 lbl_8814B910[-0x134]
#define HALF lbl_8814B910[0]
typedef struct O { char pad[0x30]; double a; double b; double c; } O;
static __forceinline int solve(float a, float b, float c, float *x1, float *x2)
{
    float disc = b * b - lbl_880C8F9C * (c * a);
    if (disc > 2.220446049250313e-16f) {
        *x1 = -b - HALF * (__fsqrts(disc) * a);
        *x2 = -b + HALF * ((float)sqrt(disc) * a);
        return 2;
    }
    if ((float)fabs(disc) < 2.220446049250313e-16f) {
        *x1 = b * a * -0.5f;
        return 1;
    }
    return 0;
}
float g(O *o, u32 n)
{
    float r = lbl_8814B440;
    float x1 = lbl_8814B440;
    float x2 = lbl_8814B440;
    int k = solve((float)o->a, (float)o->b, (float)(o->c - (float)n), &x1, &x2);
    if (k == 2) {
        if (x1 >= lbl_8814B440) return x1;
        if (x2 >= lbl_8814B440) return x2;
    } else if (k == 1) return x1;
    return r;
}
float h(O *o, u32 n)
{
    float r = lbl_8814B440;
    float x1 = r;
    float x2 = r;
    int k = solve((float)o->a, (float)o->b, (float)(o->c - (float)n), &x1, &x2);
    if (k == 2) {
        if (x1 >= lbl_8814B440) return x1;
        if (x2 >= lbl_8814B440) return x2;
    } else if (k == 1) return x1;
    return r;
}
