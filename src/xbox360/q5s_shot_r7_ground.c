/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - Q5S shot r7: set a line from two points flattened onto the ground plane.
 * Caller: ts4_call_with_range_endpoints_8869FCF0 (q5f_range_endpoints.c), which passes the current and last key
 * positions. The vectors arrive in v1/v2 and are spilled, so the parameters are __vector4 and the floats are read
 * through the Ts4Vec4 union. LTCG route; the callee ts4_line_init_two_points_88189888 (q5_line_init.c) is inlined. */
#include "include/ts4/ts4.h"

typedef struct Q5sR7LineOwner {
    char pad_00[0x10];
    Ts4Line line;               /* +0x10 */
} Q5sR7LineOwner;

extern const float g_ts4_event_value;   /* 0.0f */

/* the point's x and z with y = w = 0 */
static __inline __vector4 q5s_r7_flat(__vector4 pv)
{
    Ts4Vec4 r;
    Ts4Vec4 p;
    p.v = pv;
    r.f[0] = p.f[0];
    r.f[1] = g_ts4_event_value;
    r.f[2] = p.f[2];
    r.f[3] = g_ts4_event_value;
    return r.v;
}

/* Swing_DLL.xex 0x88692670 */
void ts4_line_owner_set_ground_88692670(Q5sR7LineOwner *o, __vector4 from, __vector4 to)
{
    __vector4 b = q5s_r7_flat(to);
    __vector4 a = q5s_r7_flat(from);
    ts4_line_init_two_points_88189888(&o->line, &a, &b);
}
