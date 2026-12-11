/* nearmiss: 48 off (no perm run); blocker: the 0.5f of the bisection is not hoisted out of the loop.
 * Target keeps 0.0f and 0.5f in BINKCONS (0x8814B440 and 0x8814B910, 0x4D0 apart), reaches both through ONE base
 * (`subi r28,r11,lbl_8814B440; lfs f27,0x4d0(r28)` in the loop preheader, `lfs f0,0(r28)` after the loop) and keeps
 * 0.5f in f27 across the metric calls.
 * What works (LTCG, /Oc, contexts bm_ball_model.c q5s_ball_node.c pp1_pool_primer.c):
 *  - two file-static named consts kz/khalf share one base (`lfs 0x8(r29)`); a /GL context that uses a
 *    0x4C8-byte static const float array puts khalf at kz+0x4D0 (the LTCG "named const" block is laid out
 *    module-wide, offsets known to the code generator);
 *  - everything outside the loop then matches (flag `li 1/ble/li 0/clrlwi`, selects, quantise loop).
 * What fails: a named const (scalar, array element, struct member, C or C++, const_seg or not) is reloaded
 * inside the loop and after it instead of being hoisted. A pool literal 0.5f or an unknown extern const IS hoisted,
 * but neither shares a base with kz; an extern zero makes the selects branches.
 * Also tried: cross-TU const array/scalars (zero becomes an anonymous copy, no shared base), nogl object with
 * __real@ COMDATs (literal still pooled), /2.0f, inline helpers, local copies. */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
extern float __fsqrts(float);
#pragma intrinsic(__fsqrts)
#else
static float __fsqrts(float x) { return x; }
#endif
static const float kz = 0.0f;
static const float khalf = 0.5f;
static __inline float sel_max(float a, float b) { return (a - b >= kz) ? a : b; }
static __inline float sel_min(float a, float b) { return (a - b >= kz) ? b : a; }
extern float g_ts4_script_constants[];
struct Ts4BallNode;
float ts4_ball_node_eval_888AB6C8(struct Ts4BallNode *node, const Ts4Vec4 *p0, const Ts4Vec4 *p1);
float ts4_bm_ball_launch_speed_sq_888AAB98(const Ts4Ball *b);

typedef struct Ts4BallSolve {
    float tau; unsigned char raised; char pad05[3]; float tau_raised; float pad0c; float metric_kmh;
    float tau_min; unsigned char has_min; unsigned char net_unreachable;
} Ts4BallSolve;

void ts4_ball_secondary_initial_speed_888AC2B8(Ts4Ball *b, const Ts4BallSolve *o)
{
    float ta, tmin, m0, m1, g, d, target, lo, hi, mid, w, r, acc, dt;
    int i, n;
    unsigned char ok;
    if (!o->has_min) { b->tau = 1.0f; return; }
    if (o->net_unreachable) { b->tau = o->tau_raised; return; }
    ta = o->raised ? o->tau_raised : o->tau;
    tmin = o->tau_min;
    b->tau = ta;
    m0 = ts4_bm_ball_launch_speed_sq_888AAB98(b);
    b->tau = tmin;
    m1 = ts4_bm_ball_launch_speed_sq_888AAB98(b);
    g = ts4_ball_node_eval_888AB6C8((struct Ts4BallNode *)((char *)b->tpl + 0xC), &b->P0, &b->P1);
    d = __fsqrts(m0 * 12.960000038146973f) - g;
    target = d * d * 0.07716049253940582f;
    ok = !(m1 > target);
    if (ok) {
        lo = ta; hi = tmin;
        for (i = 0; i < 20; i++) {
            mid = (hi + lo) * khalf;
            b->tau = mid;
            if (!(target > ts4_bm_ball_launch_speed_sq_888AAB98(b))) lo = mid; else hi = mid;
        }
        tmin = (hi + lo) * khalf;
    }
    w = sel_min(sel_max(1.0f - ((float *)b)[3], 0.0f), 1.0f);
    b->tau = (tmin - ta) * w + ta;
    dt = 0.01666666753590107f;
    n = 0; acc = kz;
    for (r = b->tau; r >= dt; r -= dt) { n++; acc += dt; }
    b->tau = acc;
    b->bounce_tick = n;
}
