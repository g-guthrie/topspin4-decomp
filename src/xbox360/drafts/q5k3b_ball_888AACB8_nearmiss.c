/* nearmiss: 76 of 82 instructions differ, size 0x140 != 0x148 (perm not run); blocker: register allocation (target tau in f30, one loaded via lis r8 0x880d, extra addi r11,r3,0x150 + lfs), expression tree derived from asm, not yet confirmed. */
/* Ball arc-1 helper (Top Spin 4, Xbox 360), K3 Haiku lane. Sibling of bm_ball_model.c. */
#include "bm_ball.h"

double fn_88565118(double x);
extern float g_ts4_script_constants[];
extern float lbl_8814B45C;

/* Arc-1 scalar built from the cached arc constants and the endpoint terms. Swing_DLL.xex 0x888AACB8 */
float ts4_bm_ball_arc_scalar_888AACB8(const ts4_bm_ball *b)
{
    __vector4 a = b->A;
    float tau = b->tau;
    float one = g_ts4_script_constants[0];
    float e = (float)fn_88565118((double)-(b->k * tau));
    float inv = one / (e - one);
    float q = one / ((e - one) * (e - one));
    float P = b->inv_a4 * b->k * e;
    float SX = a.v[0] * tau + b->p0x_T - b->p1x_T;
    float SYp = b->g_a4 * tau - (a.v[1] * tau + b->p0y_T);
    float SZ = a.v[2] * tau + b->p0z_T - b->p1z_T;
    float U = (a.v[0] * inv) * b->inv_a4 + (P * q) * SX;
    float V = (inv * b->inv_a4) * SX + a.v[0] * b->inv_T;
    float W = -((b->g_a4 - a.v[1]) * inv * b->inv_a4) - (SYp * P) * q;
    float X = (a.v[1] * b->inv_T - SYp * inv * b->inv_a4) - b->g_a4 * b->inv_T;
    float Y = (SZ * P) * q + (a.v[2] * inv) * b->inv_a4;
    float Z = (SZ * inv) * b->inv_a4 + a.v[2] * b->inv_T;
    return (U * V + (W * X + Y * Z)) * lbl_8814B45C;
}
