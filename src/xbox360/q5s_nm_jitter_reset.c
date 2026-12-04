/* Swing_DLL.xex 0x88693FA8: re-roll the three jitter components in [0, 1) and reset the owner's sequence at +0x44.
 * The bounds are the literals 0.0f / 1.0f (pooled at g_ts4_event_value / g_ts4_script_constants[0] by the LTCG
 * link with pp1_pool_primer.c); as literals they are loaded straight into f31/f30.
 * Supersedes drafts/q5s_ai_88693FA8_nearmiss.c. */
#include "include/ts4/ts4.h"
typedef struct Q5Jitter { char pad[0x1c4]; float x, y, z; } Q5Jitter;
typedef struct Q5JitOwner { char pad[0x44]; char seq[1]; } Q5JitOwner;
extern void ts4_loop_call_seq_u32_off2c_8890E988(void *seq);
void ts4_jitter_reset_88693FA8(Q5Jitter *j, Q5JitOwner *o, void *rng)
{
    j->x = ts4_rng_range_8861E598(rng, 0.0f, 1.0f);
    j->y = ts4_rng_range_8861E598(rng, 0.0f, 1.0f);
    j->z = ts4_rng_range_8861E598(rng, 0.0f, 1.0f);
    ts4_loop_call_seq_u32_off2c_8890E988(o->seq);
}
