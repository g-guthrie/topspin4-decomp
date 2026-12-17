/* Near miss: 76 differing instructions (0x17c vs 0x180). The compiler
 * retains samples_end across 886600E0, whereas Swing reloads it. The
 * reset now uses the original zero symbol and store order. Register
 * allocation still differs in the VMX length calculation.
 * Check: fn_check_ltcg.py <this> ts4_shot_timing_reset_88661B60=0x88661b60 --flags /Oc --context src/xbox360/fk5_001.c
 *   --context src/xbox360/cl1_clrrwi_reload.c --context src/xbox360/q5_prediction_ticks_until_x.c --context src/xbox360/pp1_pool_primer.c */
/*
 * Shot (q5s shot r7): reset of the player's swing-timing block (state +0xCE0) and its first sample
 * from the ball prediction.
 */
#include "include/ts4/ts4.h"
#ifdef _MSC_VER
extern double fabs(double);
#else
#include <math.h>
#endif

extern const float g_ts4_script_constants[];
extern const float g_ts4_event_value;
extern const __vector4 lbl_880FC650;

/* Player state +0xCE0 .. +0xD10 (swing timing). */
typedef struct Q5sR7Timing {
    Ts4Vec4 basis;               /* +0x00 (state +0xCE0) */
    float frames_left;           /* +0x10 */
    float depth_gap;             /* +0x14 */
    float f_18;                  /* +0x18 */
    float f_1c;                  /* +0x1C */
    float speed;                 /* +0x20 */
    int base_frame;              /* +0x24 */
    float value;                 /* +0x28 */
    float ability;               /* +0x2C */
    unsigned char autoswing_good; /* +0x30 */
} Q5sR7Timing;

typedef struct Q5sR7TimingOwner {
    char pad_00[0xCC];
    Ts4Player *player;           /* +0xCC */
} Q5sR7TimingOwner;

static __inline Q5sR7Timing *q5s_r7_timing(Ts4Player *p)
{
    return (Q5sR7Timing *)((char *)p->state + 0xCE0);
}


static __inline float q5s_r7_len3(const Ts4Vec4 *p, __vector4 *tmp)
{
    __vector4 v = p->v;
    __vector4 half = __vcfsx(__vspltisw(1), 1);
    __vector4 zero = __vspltisw(0);
    __vector4 len_sq = __vmsum3fp(v, v);
    __vector4 r = __vrsqrtefp(len_sq);
    __vector4 is_zero = __vcmpeqfp(len_sq, zero);
    __vector4 step = __vnmsubfp(__vmulfp(len_sq, half), __vmulfp(r, r), half);
    r = __vmaddfp(r, step, r);
    *tmp = __vsel(__vmulfp(len_sq, r), len_sq, is_zero);
    return ((float *)tmp)[0];
}

/* Swing_DLL.xex 0x88661B60 */
void ts4_shot_timing_reset_88661B60(Q5sR7TimingOwner *self)
{
    Q5sR7Timing *t = q5s_r7_timing(self->player);
    Ts4BallPrediction *pred;
    Ts4BallSample *s;
    float x;
    float zero = g_ts4_event_value;
    float window = g_ts4_script_constants[0x314 / 4];

    t->f_18 = zero;
    t->base_frame = 0;
    t->f_1c = zero;
    t->autoswing_good = 0;
    t->frames_left = zero;
    t->depth_gap = zero;
    t->speed = zero;
    t->value = zero;
    t->ability = zero;
    t->basis.v = lbl_880FC650;
    {
        Q5sR7Timing *u = q5s_r7_timing(self->player);
        u->f_18 = window;
        u->f_1c = g_ts4_script_constants[0x3C / 4];
    }
    {
        __vector4 here;
        x = ts4_if_get_u32_off4c_8865EC70(&here, self->player)->v[0];
    }
    pred = self->player->ball_link->prediction;
    t->speed = zero;
    if (pred->samples_begin != pred->samples_end) {
        int i = ts4_prediction_ticks_until_x_886600E0(pred, x);
        if (i != -1)
            s = pred->samples_begin + i;
        else
            s = pred->samples_end - 1;
        t->frames_left = (float)(s->tick - self->player->match->flow->frame);
        {
            __vector4 here;
            t->depth_gap = (float)fabs(s->pos.f[2] - ts4_if_get_u32_off4c_8865EC70(&here, self->player)->v[2]);
        }
        {
            __vector4 tmp;
            t->speed = q5s_r7_len3((Ts4Vec4 *)((char *)s + 0x10), &tmp) * g_ts4_script_constants[0x2A4 / 4];
        }
    }
}
