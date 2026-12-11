/* nearmiss: 10 off (same size 0xc8); blocker: register naming/scheduling only - the target loads self->info24 off r3 before mr r31,r3, numbers the post-call info24 reload r8 (constant in r10/r9 first) and negates in place into f0; this source loads info24 off r31, uses r11 and f12/f11. C++ member form, unsigned/switch/reversed compares, in-place negation locals and perm_auto --targeted (181 candidates) gave no gain. Odds improve with a GPR-numbering rule for post-call reloads vs rematerialised constants (docs/agents/regalloc.md). */
/* Set the x lanes of four rig vectors from the info record, negated unless the hash is 0xA2EDA1E7. Swing_DLL.xex 0x8868D510. Check: fn_check_ltcg.py <this> ts4_set_rig_x_lanes_8868D510=0x8868d510 --flags /Oc --include ts4_loop_call_seq_u32_off2c_8890E988 --context src/xbox360/fk5_001.c --context src/xbox360/pp1_pool_primer.c */
#include "w6b_types.h"
typedef struct W6eInfo { unsigned char pad[8]; float f08; float f0c; unsigned char pad10[0xb0 - 0x10]; int hash; } W6eInfo;
typedef struct W6eRig {
    unsigned char pad00[0x24];
    W6eInfo *info24;               /* +0x24 */
    unsigned char pad28[0x34 - 0x28];
    unsigned char sub34[0x160 - 0x34];
    __vector4 v160;
    __vector4 v170;
    __vector4 v180;
    __vector4 v190;
} W6eRig;
void ts4_loop_call_seq_u32_off2c_8890E988(void *p);
static __inline void w6e_setx(__vector4 *p, float x) { *p = vx1_set_x(*p, x); }

void ts4_set_rig_x_lanes_8868D510(W6eRig *self)
{
    int h = self->info24->hash;
    float a[2];
    ts4_loop_call_seq_u32_off2c_8890E988(self->sub34 + 0);
    if (h == (int)0xa2eda1e7) {
        a[0] = self->info24->f0c;
        a[1] = self->info24->f08;
    } else {
        a[0] = -self->info24->f0c;
        a[1] = -self->info24->f08;
    }
    w6e_setx(&self->v160, a[0]);
    w6e_setx(&self->v170, a[0]);
    w6e_setx(&self->v180, a[1]);
    w6e_setx(&self->v190, a[1]);
}
