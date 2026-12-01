/*
 * Q5S math r7: ball state frame change (local metres relative to the origin -> world centimetres).
 */
#include "include/ts4/ts4.h"

extern __vector4 lbl_88D463A0; /* (100, 100, 100, 0) */

struct Q5sBallFrameFlags {
    unsigned char pad_00[0x40];
    unsigned char local_frame; /* +0x40 */
};

static void q5s_add(__vector4 *a, const __vector4 *o)
{
    *a = __vaddfp(*a, *o);
}

/* Swing_DLL.xex 0x889C0FE8: when the state is in the local frame, scale the six vectors by 100 and add the
 * origin (+0x70) back to the four positions. */
void ts4_ball_to_world_frame_889C0FE8(struct Q5sBallFrameFlags *s, Ts4Ball *b)
{
    Ts4Vec4 t0, t1, t2, t3, t4, t5;
    if (s->local_frame == 0)
        return;
    s->local_frame = 0;
    t0.v = __vmulfp(b->pos.v, lbl_88D463A0);
    b->pos = t0;
    t1.v = __vmulfp(b->prev.v, lbl_88D463A0);
    b->prev = t1;
    t2.v = __vmulfp(b->P0.v, lbl_88D463A0);
    b->P0 = t2;
    t3.v = __vmulfp(b->P1.v, lbl_88D463A0);
    b->P1 = t3;
    t4.v = __vmulfp(b->arc2_pos.v, lbl_88D463A0);
    b->arc2_pos = t4;
    t5.v = __vmulfp(b->arc2_vel.v, lbl_88D463A0);
    b->arc2_vel = t5;
    q5s_add(&b->pos.v, &b->origin.v);
    q5s_add(&b->prev.v, &b->origin.v);
    q5s_add(&b->P0.v, &b->origin.v);
    q5s_add(&b->arc2_pos.v, &b->origin.v);
}

extern __vector4 lbl_88D46390; /* (0.01, 0.01, 0.01, 0) */

static void q5s_sub(__vector4 *a, const __vector4 *o)
{
    *a = __vsubfp(*a, *o);
}

/* Swing_DLL.xex 0x889C1160: inverse of 0x889C0FE8. When the state is in the world frame, subtract the origin from
 * the four positions and scale the six vectors by 0.01. */
void ts4_ball_to_local_frame_889C1160(struct Q5sBallFrameFlags *s, Ts4Ball *b)
{
    Ts4Vec4 t0, t1, t2, t3, t4, t5;
    if (s->local_frame != 0)
        return;
    s->local_frame = 1;
    q5s_sub(&b->pos.v, &b->origin.v);
    q5s_sub(&b->prev.v, &b->origin.v);
    q5s_sub(&b->P0.v, &b->origin.v);
    q5s_sub(&b->arc2_pos.v, &b->origin.v);
    t0.v = __vmulfp(b->pos.v, lbl_88D46390);
    b->pos = t0;
    t1.v = __vmulfp(b->prev.v, lbl_88D46390);
    b->prev = t1;
    t2.v = __vmulfp(b->P0.v, lbl_88D46390);
    b->P0 = t2;
    t3.v = __vmulfp(b->P1.v, lbl_88D46390);
    b->P1 = t3;
    t4.v = __vmulfp(b->arc2_pos.v, lbl_88D46390);
    b->arc2_pos = t4;
    t5.v = __vmulfp(b->arc2_vel.v, lbl_88D46390);
    b->arc2_vel = t5;
}
