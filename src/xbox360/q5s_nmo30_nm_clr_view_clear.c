/* nmo30: 0x887CA228 - under the locks at +0x44/+0x54, clear the device (+0x114) with flags 0x1f to the
 * unpacked D3DCOLOR 0 (scale/bias 880F3210/880F3200, as in 886EB188) and z = g_ts4_script_constants[0]. LTCG, /Oc. */
#include "vx1_vector.h"
typedef unsigned int u32;
typedef struct Q5sNmo30ClrView { char pad0[0x44]; u32 lock44[4]; u32 lock54[48]; void *dev; } Q5sNmo30ClrView;
extern const __vector4 lbl_880F3200;
extern const __vector4 lbl_880F3210;
extern const float g_ts4_script_constants[];
__vector4 __vsldoi(__vector4 a, __vector4 b, int imm);
#ifdef _MSC_VER
#pragma intrinsic(__vsldoi)
#endif
void ts4_loop_get_u32_off8_881878A0(void *p);
void fn_8828FA98(void *dev, u32 flags, void *rects, void *color, float z);
void ts4_clr_view_clear_887CA228(Q5sNmo30ClrView *o)
{
    u32 c;
    __vector4 v;
    __vector4 col;
    ts4_loop_get_u32_off8_881878A0(o->lock44);
    c = 0;
    v = __lvlx(&c, 0);
    col = __vmaddfp(lbl_880F3210, __vupkd3d(__vsldoi(v, v, 4), 0), lbl_880F3200);
    fn_8828FA98(o->dev, 0x1f, 0, &col, g_ts4_script_constants[0]);
    ts4_loop_get_u32_off8_881878A0(o->lock54);
}
