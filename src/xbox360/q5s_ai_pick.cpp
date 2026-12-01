/* AI weighted hash pick (ai subsystem). Swing_DLL.xex, LTCG route /Oc /fp:strict: under /fp:strict the
 * running sums a + b, ab + c, ... are recomputed per use. The result is a one-word class with a user ctor,
 * returned through the hidden sret pointer (r3), so the function is extern "C" C++. Caller fn_886B7208. */
#include "include/ts4/ts4.h"
extern "C" const float g_ts4_event_value;
struct Q5sAiHash { unsigned int v; Q5sAiHash(unsigned int x) : v(x) {} };
struct Q5sAiRule { void *vt; struct Ts4Player *player; };
extern "C" Q5sAiHash ts4_ai_pick_weighted_hash_8867EA10(Q5sAiRule *s, float a, float b, float c, float d, float e)
{
    float zero = g_ts4_event_value;
    float r = ts4_rng_range_8861E598(&s->player->world->rng, zero, a + b + c + d + e);
    if (r > zero && r < a)
        return Q5sAiHash(0xFC6F57A1);
    if (a < r && r < a + b)
        return Q5sAiHash(0xD9FA1B37);
    {
        float ab = a + b;
        if (ab < r && r < ab + c)
            return Q5sAiHash(0xF578057A);
        {
            float abc = ab + c;
            if (abc < r && r < abc + d)
                return Q5sAiHash(0x990377A5);
            {
                float abcd = abc + d;
                if (abcd < r && r < abcd + e)
                    return Q5sAiHash(0xC718DAAA);
            }
        }
    }
    return Q5sAiHash(0xF578057A);
}
