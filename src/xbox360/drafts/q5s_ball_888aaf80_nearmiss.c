/* nearmiss: 32 off; post-call float schedule: the target loads the x chain (P0.x, P1.x, A.x) first and the y
 * chain (g_a4, A.y) second; this source schedules y first. Structure, fma fusion and stores already agree.
 * Tried: temp order, inline expressions, store order of w, k local (fixes the exp argument order), /Oc and
 * plain, perm_auto 330 s (345 candidates, no gain). Plain route; types from bm_ball.h. */
/* ball 0x888AAF80 */
#include "bm_ball.h"

double fn_88565118(double x);
extern float g_ts4_script_constants[];
extern float g_ts4_event_value;

typedef struct Q5sBallVelClock { unsigned char pad[4]; float dt; } Q5sBallVelClock;

void ts4_bm_ball_velocity_at_tick_888AAF80(const Q5sBallVelClock *clock, const ts4_bm_ball *b, __vector4 *out)
{
    float k, tau, T, t, e, inv, sx, sy, sz;
    __vector4 a, p0, p1;
    k = b->k;
    tau = b->tau;
    T = b->T;
    p0 = b->P0;
    p1 = b->P1;
    a = b->A;
    t = (float)b->tick * clock->dt;
    e = (float)fn_88565118((double)-(t * k));
    sx = (p0.v[0] - p1.v[0]) * T + a.v[0] * tau;
    sy = p0.v[1] * T + (a.v[1] - b->g_a4) * tau;
    sz = (p0.v[2] - p1.v[2]) * T + a.v[2] * tau;
    inv = e / (b->E - g_ts4_script_constants[0]);
    a.v[3] = g_ts4_event_value;
    a.v[0] = (sx * b->inv_a4) * inv + b->inv_T * a.v[0];
    a.v[1] = (sy * b->inv_a4) * inv + (a.v[1] - b->g_a4) * b->inv_T;
    a.v[2] = (sz * b->inv_a4) * inv + b->inv_T * a.v[2];
    *out = a;
}
