/* nearmiss: ~25 off (no perm run); blocker: the shared 0.0f (0x8814B440, BINKCONS).
 * Target loads it once into f31, keeps it across the node-eval call, uses it as the compare operand of BOTH
 * mfcr/lfsx/fsel table selects and as the `acc = 0` init (fmr f12,f31). Same blocker as the sibling drafts
 * q5f1f_ball_secondary_*_888AC100/888AC2B8.
 * Tried (LTCG /Oc, contexts q5s_ball_node.c + callees + pp1_pool_primer.c, with and without fp_contract(off)):
 *  - this file (named static kz): first select is the table form, but kz is reloaded after the call from a
 *    saved GPR base instead of living in f31, and the select after the call becomes a branch;
 *  - nested min(max()) before or after the call, or 1-f0C before and both selects after: same;
 *  - `extern const float g_ts4_event_value` in the helpers, as a direct `c >= zero` compare, or copied to a
 *    local z: frame, saved FPRs (f28-f31) and the fmr init then match the target, but both selects are branches.
 * The lerp needs #pragma fp_contract(off) (target has fmuls + fadds, not fmadds). */
#ifdef _MSC_VER
#pragma fp_contract(off)
#endif
/* q5f1r_ball: 0x888AB7B0. Secondary stage "DropTime" of the ball flight-time solve (docs/gameplay/ball-physics.md):
 * tauB = tauA + curve, tau = tauA + clamp01(1 - f0C) * (tauB - tauA), then quantised to whole 1/60 s ticks. */
#include "../include/ts4/ts4.h"
static const float kz = 0.0f;
static __inline float sel_max(float a, float b) { return (a - b >= kz) ? a : b; }
static __inline float sel_min(float a, float b) { return (a - b >= kz) ? b : a; }
struct Ts4BallNode;
float ts4_ball_node_eval_888AB6C8(struct Ts4BallNode *node, const Ts4Vec4 *p0, const Ts4Vec4 *p1);

typedef struct Ts4BallSolve {
    float tau; unsigned char raised; char pad05[3]; float tau_raised; float pad0c; float metric_kmh;
    float tau_min; unsigned char has_min; unsigned char net_unreachable;
} Ts4BallSolve;

void ts4_ball_secondary_drop_time_888AB7B0(Ts4Ball *b, const Ts4BallSolve *o)
{
    float ta, w, tb, r, acc, dt;
    int n;
    ta = o->raised ? o->tau_raised : o->tau;
    w = sel_max(1.0f - ((float *)b)[3], 0.0f);
    tb = ts4_ball_node_eval_888AB6C8((struct Ts4BallNode *)((char *)b->tpl + 0xC), &b->P0, &b->P1) + ta;
    w = sel_min(w, 1.0f);
    b->tau = (tb - ta) * w + ta;
    dt = 0.01666666753590107f;
    n = 0; acc = kz;
    for (r = b->tau; r >= dt; r -= dt) { n++; acc += dt; }
    b->bounce_tick = n;
    b->tau = acc;
}
