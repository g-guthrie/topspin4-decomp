/* AI random choices (ai subsystem). Swing_DLL.xex, LTCG route /Oc /fp:strict (as w11g_ltcg_a.c, its sibling
 * 0x886821A0: under /fp:strict the sums a + b are recomputed at every use instead of being shared). */
#include "include/ts4/ts4.h"

extern const float g_ts4_event_value;           /* 0.0f */
extern float g_ts4_script_constants[];          /* [0] = 1.0f, [0x38 / 4] = -1.0f */

/* The owner's +0x1C link (class unidentified) holds the player at +0x08. */
struct Q5sAiLink { char pad_00[0x8]; struct Ts4Player *player; };
struct Q5sAiOwner { char pad_00[0x1c]; struct Q5sAiLink *link; };

/* 0x88682290: draws r in [0, a + b + c) from the world RNG and returns -1 when r falls strictly inside the first
 * segment (0, a), +1 inside the third (a + b, a + b + c), 0 otherwise (middle segment or a boundary). */
float ts4_ai_pick_random_sign_88682290(struct Q5sAiOwner *o, float a, float b, float c)
{
    float zero = g_ts4_event_value;
    float r = ts4_rng_range_8861E598(&o->link->player->world->rng, zero, a + b + c);
    if (r > zero && r < a)
        return g_ts4_script_constants[0x38 / 4];
    if (a < r && r < a + b)
        return zero;
    {
        float ab = a + b;
        if (ab < r && r < ab + c)
            return g_ts4_script_constants[0];
    }
    return zero;
}
