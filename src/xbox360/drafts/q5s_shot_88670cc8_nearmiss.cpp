/* nearmiss: 5 off; blocker: vector register roles. Target keeps the zero splat in v63 and lbl_880FC650 in v62, both live, ordered stb, stfs out+0x30, lvx, stvx out, stvx d; every statement order and local form gives 5-7 off (better than skipcat_88670CC8_nearmiss.c, 9 off).
 * Check: python3 tools/fn_check_ltcg.py <abs path> f=0x88670CC8 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#include "vx1_vector.h"
extern "C" const __vector4 lbl_880FC650;
extern "C" const float g_ts4_event_value;
struct Dir { __vector4 v; float x, y, z; };
struct Aim { char p[0x30]; Dir dir; char q[0x8d-0x50]; unsigned char b8d; };
struct St { char p[0xd20]; Aim aim; };
struct Pl { char p[0x74]; St *state; };
struct Out { __vector4 v; char p[0x20]; float f30; };
extern "C" void f(void *self, Out *out, Pl *pl)
{
    Aim *s = &pl->state->aim;
    Dir *d = &s->dir;
    s->b8d = 0;
    d->v = lbl_880FC650;
    out->f30 = g_ts4_event_value;
    out->v = __vspltisw(0);
    d->x = g_ts4_event_value; d->y = g_ts4_event_value; d->z = g_ts4_event_value;
}
