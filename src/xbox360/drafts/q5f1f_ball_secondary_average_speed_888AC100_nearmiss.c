/* nearmiss: ~8 real off (76 by position; no perm run); blockers, with the filler context described in
 * q5f1f_ball_secondary_initial_speed_888AC2B8_nearmiss.c (khalf at kz+0x4D0):
 *  1. target takes sqrt of the DOUBLE 0.0 of the big pool (`lfd f0,0x58(pool); fsqrts`); with a named float zero
 *     in the file every zero, also `__fsqrts(0.0)`, becomes `lfs kz`. The metric ("AverageSpeed") is a constant 0.
 *  2. target base is the 0.5f symbol (`lfs f0,-0x4d0(r10)` zero, `lfs f10,0(r10)` half); ours is the zero (+0x4d0).
 *  3. `lwz tpl` / `addi r5` order before the node call, and the fmadds source `w * (tb - ta) + ta` + `fmr f0,f3` copy.
 * Sisters 0x888AC4A0 (bounce speed metric 0x888AAA70) and 0x888ABF10 (apex) share blocker of 0x888AC2B8. */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
extern double __fsqrts(double);
#pragma intrinsic(__fsqrts)
#else
static double __fsqrts(double x) { return x; }
#endif
static const float kz = 0.0f;
static const float khalf = 0.5f;
static __inline float sel_max(float a, float b) { return (a - b >= kz) ? a : b; }
static __inline float sel_min(float a, float b) { return (a - b >= kz) ? b : a; }
extern float g_ts4_script_constants[];
struct Ts4BallNode;
float ts4_ball_node_eval_888AB6C8(struct Ts4BallNode *node, const Ts4Vec4 *p0, const Ts4Vec4 *p1);
static __inline float ts4_ball_metric_none(const Ts4Ball *b) { (void)b; return 0.0f; }

typedef struct Ts4BallSolve {
    float tau; unsigned char raised; char pad05[3]; float tau_raised; float pad0c; float metric_kmh;
    float tau_min; unsigned char has_min; unsigned char net_unreachable;
} Ts4BallSolve;

void ts4_ball_secondary_average_speed_888AC100(Ts4Ball *b, const Ts4BallSolve *o)
{
    float ta, tmin, m0, m1, g, d, target, lo, hi, mid, w, r, acc, dt;
    int i, n;
    unsigned char ok;
    if (!o->has_min) { b->tau = 1.0f; return; }
    if (o->net_unreachable) { b->tau = o->tau_raised; return; }
    ta = o->raised ? o->tau_raised : o->tau;
    tmin = o->tau_min;
    b->tau = ta;
    m0 = ts4_ball_metric_none(b);
    b->tau = tmin;
    m1 = ts4_ball_metric_none(b);
    g = ts4_ball_node_eval_888AB6C8((struct Ts4BallNode *)((char *)b->tpl + 0xC), &b->P0, &b->P1);
    d = (float)__fsqrts(m0 * 12.960000038146973f) - g;
    target = d * d * 0.07716049253940582f;
    ok = !(m1 > target);
    if (ok) {
        lo = ta; hi = tmin;
        for (i = 0; i < 20; i++) {
            mid = (hi + lo) * khalf;
            b->tau = mid;
            if (!(target > ts4_ball_metric_none(b))) lo = mid; else hi = mid;
        }
        tmin = (hi + lo) * khalf;
    }
    w = sel_min(sel_max(1.0f - ((float *)b)[3], 0.0f), 1.0f);
    b->tau = w * (tmin - ta) + ta;
    dt = 0.01666666753590107f;
    n = 0; acc = kz;
    for (r = b->tau; r >= dt; r -= dt) { n++; acc += dt; }
    b->tau = acc;
    b->bounce_tick = n;
}
