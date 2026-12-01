/* nearmiss: 4 off; target loads g_ts4_script_constants[0] / g_ts4_event_value straight into callee-saved f31/f30 and
 * copies fmr f2,f31 / fmr f1,f30 before each of the three rng calls; every C form tried (locals in both orders, globals
 * inline, inline helper with lo/hi params, loop, /fp:strict, perm_auto 98 candidates at score 4) loads into f2/f1 for the
 * first call and copies to f31/f30. Same pattern blocks 0x886811A0 and 0x8867E968; a match of any of them will show
 * the source form. Check: python3 tools/fn_check_ltcg.py <this> ts4_jitter_reset_88693FA8=0x88693FA8 --flags /Oc
 * --include ts4_rng_range_8861E598 --include ts4_loop_call_seq_u32_off2c_8890E988
 * --context flags(/Ob1):src/xbox360/me_ts4_rng_range_8861E598.c --context src/xbox360/fk5_001.c
 * --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
typedef struct Q5Jitter { char pad[0x1c4]; float x, y, z; } Q5Jitter;
typedef struct Q5JitOwner { char pad[0x44]; char seq[1]; } Q5JitOwner;
extern const float g_ts4_event_value;    /* 0.0f */
extern float g_ts4_script_constants[];
extern void ts4_loop_call_seq_u32_off2c_8890E988(void *seq);
void ts4_jitter_reset_88693FA8(Q5Jitter *j, Q5JitOwner *o, void *rng)
{
    float hi = g_ts4_script_constants[0];
    float lo = g_ts4_event_value;
    j->x = ts4_rng_range_8861E598(rng, lo, hi);
    j->y = ts4_rng_range_8861E598(rng, lo, hi);
    j->z = ts4_rng_range_8861E598(rng, lo, hi);
    ts4_loop_call_seq_u32_off2c_8890E988(o->seq);
}
