/* nearmiss: 97 off (LTCG). Concrete blocker: the target is the fully unrolled form of per-array init loops (dead addi r9,r3,0xb0 / r11,r3,0x150 are the leftover loop bases; every vector store gets its own vor128 copy of v63, one per unrolled iteration, and r31 is used as a spare offset reg). Our cl unrolls only the 5-vector loops (no vor copies) and keeps ctr loops for the 7-int / 18-float loops; straight-line stores give a single v63 and 91 off. The unroll heuristic that produced the target (likely a C++ ctor with arrays of inline-ctor members built by another compiler setting) is not reproduced. */
/*
 * Q5S math r7: state block reset (zero floats/ints, identity vectors, (0, -1) pairs).
 */
#include "vx1_vector.h"

extern const float g_ts4_event_value;   /* 0.0f */
extern const __vector4 lbl_880FC650;

typedef struct Q5sPair { int a; int b; } Q5sPair;

typedef struct Q5sStateBlock {
    float f00;                /* +0x000 */
    int i04;                  /* +0x004 */
    float f08, f0c, f10;      /* +0x008 */
    int i14[7];               /* +0x014 */
    unsigned char b30[5];     /* +0x030 */
    unsigned char pad35[0xb];
    __vector4 v40[5];         /* +0x040 */
    float f90[3];             /* +0x090 */
    unsigned char pad9c[4];
    __vector4 va0;            /* +0x0A0 */
    Q5sPair pairs[10];        /* +0x0B0 */
    unsigned char padf8[8];
    __vector4 v100[5];        /* +0x100 */
    float f150[18];           /* +0x150 */
} Q5sStateBlock;

/* Swing_DLL.xex 0x88273188 */
void ts4_state_block_reset_88273188(Q5sStateBlock *s)
{
    int i;
    s->f00 = g_ts4_event_value;
    s->i04 = 0;
    s->f08 = g_ts4_event_value;
    s->f0c = g_ts4_event_value;
    s->f10 = g_ts4_event_value;
    s->i14[0] = 0; s->i14[1] = 0; s->i14[2] = 0; s->i14[3] = 0;
    s->i14[4] = 0; s->i14[5] = 0; s->i14[6] = 0;
    s->b30[0] = 0; s->b30[1] = 0; s->b30[2] = 0; s->b30[3] = 0; s->b30[4] = 0;
    for (i = 0; i < 5; i++) s->v40[i] = lbl_880FC650;
    s->f90[0] = g_ts4_event_value;
    s->f90[1] = g_ts4_event_value;
    s->f90[2] = g_ts4_event_value;
    s->va0 = lbl_880FC650;
    { Q5sPair *p = s->pairs; for (i = 0; i < 10; i++) { p->a = 0; p->b = -1; p++; } }
    for (i = 0; i < 5; i++) s->v100[i] = lbl_880FC650;
    { float *f = s->f150; for (i = 0; i < 18; i++) *f++ = g_ts4_event_value; }
}
