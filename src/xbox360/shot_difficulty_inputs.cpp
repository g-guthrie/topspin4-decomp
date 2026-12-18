#include "include/ts4/ts4.h"
#include "vx1_vector.h"
extern "C" const float g_ts4_event_value;
extern "C" const float g_ts4_script_constants[];
extern "C" void ts4_loop_call_seq_u32_off2c_8890E988(void *seq);

static __inline float length3(__vector4 v)
{
    __vector4 half = __vcfsx(__vspltisw(1), 1);
    __vector4 zero = __vspltisw(0);
    __vector4 len_sq = __vmsum3fp(v, v);
    __vector4 r = __vrsqrtefp(len_sq);
    /* Addressing this intermediate preserves the original VMX register order. */
    __vector4 half_sq;
    __vector4 *out = &half_sq;
    *out = __vmulfp(len_sq, half);
    __vector4 is_zero = __vcmpeqfp(len_sq, zero);
    __vector4 r_sq = __vmulfp(r, r);
    __vector4 step = __vnmsubfp(half_sq, r_sq, half);
    Vx1Vec o;
    r = __vmaddfp(r, step, r);
    o.v = __vsel(__vmulfp(len_sq, r), len_sq, is_zero);
    return o.v.v[0];
}

/* Convert cm to metres and ticks to seconds before evaluating ShotDifficulty. */
extern "C" void fn_8868E248(Ts4Player *p, const __vector4 *pos, int sample_tick)
{
    float t, d;
    __vector4 player_pos = *(__vector4 *)((char *)p->state + 0xE30);
    float len = length3(__vsubfp(player_pos, *pos));
    t = (float)(sample_tick - p->team->state->launch_frame) * g_ts4_script_constants[0xE0 / 4];
    d = len * g_ts4_script_constants[0x1BC / 4];
    if (t == g_ts4_event_value)
        t = g_ts4_script_constants[0];
    *(float *)((char *)p->state + 0x7A0) = d;
    *(float *)((char *)p->state + 0x7A4) = d / t;
    ts4_loop_call_seq_u32_off2c_8890E988((char *)p + 0x154);
}
