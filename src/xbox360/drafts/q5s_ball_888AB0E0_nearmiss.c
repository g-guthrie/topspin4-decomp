/* nearmiss: 53 off (plain /Oc, same size 0x140 and frame 0xc0 as the target); concrete blocker: float register assignment and scheduling in a 40-op straight-line float body. The target keeps inv_T in nonvolatile f28 and reuses f30 for E*inv_a4; tools/perm_auto.py --targeted -j 1 (475 candidates) only got from 55 to 53. Semantics are confirmed by the target listing: E = exp(-(inv_a4*T)*tau); r = K0/(E-K0); x,z = ((P0*T + A*tau) - P1*T)*(E*inv_a4)*r + A*inv_T; y = (A.y*inv_T - (g_a4*tau - (P0.y*T + A.y*tau))*(E*inv_a4)*r) - g_a4*inv_T; w = g_ts4_event_value. Replaces the 76-off draft in drafts/bm_ball_nearmiss.c. Check: python3 tools/fn_check.py <this> ts4_bm_ball_bounce_velocity_888AB0E0=0x888AB0E0 */
#include "bm_ball.h"

double fn_88565118(double x);
extern float g_ts4_event_value;
extern float g_ts4_script_constants[];

void ts4_bm_ball_bounce_velocity_888AB0E0(const ts4_bm_ball *b, __vector4 *out)
{ const ts4_bm_ball* b_70; 
    float T, ia, tau, E, it, ga, ea, r, k;
    __vector4 p0, p1, a; b_70 = b;
    tau = b->tau; T = b->T; ia = b->inv_a4;
    p0 = b_70->P0;
    p1 = b->P1;
    a = b->A;
    it = b->inv_T;
    {  { float t239 = (float)fn_88565118(-((ia * T) * tau)); E = (t239); } }
    ga = b->g_a4;
    k = g_ts4_script_constants[0];
    ea = E * ia;
    r = k / (E - k);
    a.v[3] = g_ts4_event_value;
    a.v[0] = ((p0.v[0] * T + a.v[0] * tau) - p1.v[0] * T) * ea * r + a.v[0] * it;
    a.v[2] = ((p0.v[2] * T + a.v[2] * tau) - p1.v[2] * T) * ea * r + a.v[2] * it;
    a.v[1] = (a.v[1] * it - (ga * tau - (p0.v[1] * T + a.v[1] * tau)) * ea * r) - ga * it;
    *out = a;
}
