/* nmo6 2026-12-02: __forceinline helper taking p, s->player as the call arg only, a second copy q of p, call moved before pos/bx (45-48 off) or between: none moves the first load into r4 (still 4 off at best). */
/* nearmiss: 4 off; the target loads s->player into r4 and copies it to the saved r31 (`mr r31,r4`), using r4 for the
 * loads before the 8865EC70 call; ours loads straight into r31 and copies `mr r4,r31`. Tried: member-function form
 * (same 4), s->player re-read at every use (24), perm_auto --targeted 122 candidates (no gain). Concrete blocker: the
 * load-into-arg-then-copy order of a value live across a call (regalloc.md "mr r4,r3 vs mr r31,r3", no rule found).
 * Vtable lbl_880F4608 slot +0x30. Check: fn_check_ltcg <this> ts4_ai_rule_ball_far_side_88662578=0x88662578 --flags /Oc
 * --include ts4_if_get_u32_off4c_8865EC70 --context src/xbox360/fk5_001.c --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
extern "C" double fabs(double);
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif
inline float fabs(float x) { return (float)fabs((double)x); }
extern "C" float g_ts4_script_constants[];
struct Q5sAiRule { void *vt; struct Ts4Player *player; };
static struct Ts4Ball *ai_ball(struct Ts4Player *p) { return (struct Ts4Ball *)p->match->balls->f_020; }
static __inline unsigned char nonneg(float f) { return ~(*(unsigned short *)&f >> 15) & 1; }
extern "C" int ts4_ai_rule_ball_far_side_88662578(struct Q5sAiRule *s)
{
    struct Ts4Player *p = s->player;
    __vector4 pos = p->state->local_position.v;
    __vector4 here;
    float bx = ai_ball(p)->pos.f[0];
    float hx = ts4_if_get_u32_off4c_8865EC70(&here, p)->v[0];
    unsigned char same = nonneg(hx * bx);
    unsigned char inside = fabs(pos.v[0]) < fabs(ai_ball(p)->pos.f[0]) - g_ts4_script_constants[0x364 / 4];
    return same && inside;
}
