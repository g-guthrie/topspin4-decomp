/* nearmiss: 25 off (LTCG /Oc, pp1_pool_primer.c); concrete blocker: register numbering only. Every instruction and branch matches, but the target keeps the constants 1 and 0 in r11/r10 across the whole switch (global pseudos), while cl gives 0->r11, 1->r9. Variants tried: C/C++, bool/u8/int, inline bool helper, ternary, flipped compare, local zero, case order, if-chain (worse), perm_auto --targeted 211 candidates (best 21 with a different shape). */
#include "include/ts4/ts4.h"

extern const float g_ts4_event_value; /* 0.0f */

void ts4_glue_ball_net_flags_889C0C70(Ts4Ball *b, unsigned int mode)
{
    if ((unsigned int)b->bounce_count == 0) {
        switch (mode) {
        case 0x9CAFB633u:
        case 0xCAA7531Fu:
            break;
        case 0x8F903DFBu:
        case 0x02315629u:
            b->net_flag33 = 1;
            b->net_flag32 = 0;
            b->net_flag31 = 1;
            return;
        case 0x9EA301C2u:
        case 0x5D25ED1Du:
            b->net_flag31 = 0;
            b->net_flag32 = 0;
            b->net_flag33 = 0;
            return;
        case 0x81A72B79u:
        case 0xCA68AAECu: {
            unsigned char same = b->P1.f[0] * b->P0.f[0] > g_ts4_event_value;
            b->net_flag33 = 0;
            if (same) {
                b->net_flag32 = 1;
                b->net_flag31 = 1;
            } else {
                b->net_flag31 = 0;
                b->net_flag32 = 0;
            }
            return;
        }
        default:
            return;
        }
    }
    b->net_flag33 = 0;
    b->net_flag32 = 1;
    b->net_flag31 = 1;
}
