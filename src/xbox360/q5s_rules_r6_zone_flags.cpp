/*
 * q5s rules r6: court-zone flags from the projected position.
 *
 * 0x8867AC60 (LTCG route, byte match): project the owner's position K[0x42c] ticks ahead
 * (ts4_vec_with_offset_8867A908), then set five zone flags on the path state (+0x78):
 *   +0x3F2 = x > K[0x4fc], +0x3F3 = !+0x3F2, +0x3F4 = x < K[0x500];
 *   +0x3F1 / +0x3F0 = depth tests z < K[0x504] / z > K[0x468], swapped when the mode
 *   hash at owner->+0x28->+0xC is 0xDA554856.
 * K[o] = g_ts4_script_constants at byte offset o.
 *
 * Codegen notes: the flag must be a u8 local (stored unclipped, `!` on clrlwi); a bool local or
 * bool fields clip it in place. x and the second bound are locals read before the stores; the
 * depth bounds lo/hi and z are locals in that order. The C form of the same body is 8 off.
 */
#include "include/ts4/ts4.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" const float g_ts4_script_constants[];

/* Path state at owner+0x78 (position at +0x90, see q5_ctx_move_planner_callees.c); zone flags at +0x3F0. */
struct RulesZoneState { u8 pad0[0x3f0]; u8 flag_3f0, flag_3f1, flag_3f2, flag_3f3, flag_3f4; };
struct RulesZoneMode { u8 pad0[0xc]; u32 id; };
struct RulesZoneProbe {
    u8 pad0[0x28];
    RulesZoneMode *mode;    /* +0x28 */
    u8 pad2c[0x4c];
    RulesZoneState *state;  /* +0x78 */
    void update_zone_flags();
};

extern "C" void ts4_vec_with_offset_8867A908(RulesZoneProbe *self, __vector4 *out, float t);

#define RZ_K(o) g_ts4_script_constants[(o) / 4]

/* 0x8867AC60 */
void RulesZoneProbe::update_zone_flags()
{
    RulesZoneState *st = state;
    Ts4Vec4 v;
    ts4_vec_with_offset_8867A908(this, &v.v, RZ_K(0x42c));
    u8 f = v.f[0] > RZ_K(0x4fc);
    float x = v.f[0];
    float k = RZ_K(0x500);
    st->flag_3f2 = f;
    st->flag_3f3 = !f;
    st->flag_3f4 = x < k;
    float lo = RZ_K(0x504);
    float hi = RZ_K(0x468);
    float z = v.f[2];
    st->flag_3f1 = mode->id == 0xDA554856u ? z < lo : z > hi;
    st->flag_3f0 = mode->id == 0xDA554856u ? z > hi : z < lo;
}
