/* nearmiss: 132 off, size equal 0x278 (perm not run); blockers: (1) target loads balls->ball twice before the first store and keeps a second copy of the balls pointer (mr r11,r10) for the later fills; (2) 0x8F903DFB is hoisted into r28 with the other two mode constants; (3) the 0xCA68AAEC case keeps its compare. LTCG, /Oc, context pp1_pool_primer.c. Private view structs here; a match should use Ts4Match/Ts4BallSys/Ts4BallPrediction from include/ts4. */
/* Swing_DLL.xex 0x8867B2D8 (move/ball): build the ball event schedule (docs/gameplay/gp3.md). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1sEv { int frame; int pad; } Q5f1sEv;
typedef struct Q5f1sBall {
    char pad_000[0x2c];
    u32 mode;                  /* +0x02C */
    char pad_030[4];
    u8 flag34;                 /* +0x034 */
    char pad_035[0x7b];
    Q5f1sEv ev[8];             /* +0x0B0 */
    char pad_0f0[0x344];
    u32 shot_mode;             /* +0x434 */
} Q5f1sBall;
typedef struct Q5f1sSample { char pad[0x24]; int tick; char pad28[8]; } Q5f1sSample;
typedef struct Q5f1sList { Q5f1sSample *begin; Q5f1sSample *end; } Q5f1sList;
typedef struct Q5f1sPred {
    char pad_000[0x50];
    int f50, f54, f58, f5c;
    char pad_060[0x540];
    Q5f1sList samples;         /* +0x5A0 */
    char pad_5a8[0x14];
    u32 first_sample;          /* +0x5BC */
} Q5f1sPred;
typedef struct Q5f1sBallSys { char pad[0x20]; Q5f1sBall *ball; Q5f1sPred *pred; } Q5f1sBallSys;
typedef struct Q5f1sFlow { char pad[0x310]; int frame; char pad314[0x16]; u8 serve_phase; } Q5f1sFlow;
typedef struct Q5f1sMatch { char pad[0x30]; Q5f1sFlow *flow; char pad34[0x28]; Q5f1sBallSys *balls; } Q5f1sMatch;

static __inline Q5f1sSample *q5f1s_at(Q5f1sList *l, u32 i)
{
    Q5f1sSample *r = 0;
    if (l->begin != l->end)
        r = l->begin + i;
    return r;
}
static __inline Q5f1sSample *q5f1s_back(Q5f1sList *l)
{
    Q5f1sSample *r = 0;
    if (l->begin != l->end)
        r = l->end - 1;
    return r;
}
static __inline Q5f1sSample *q5f1s_front(Q5f1sList *l)
{
    Q5f1sSample *r = 0;
    if (l->begin != l->end)
        r = l->begin;
    return r;
}

void ts4_ball_build_event_frames_8867B2D8(Q5f1sMatch *self, u8 init)
{
    u32 mode = self->balls->ball->shot_mode;
    Q5f1sBall *ball = self->balls->ball;
    Q5f1sPred *pred = self->balls->pred;
    Q5f1sList *l;
    ball->ev[3].frame = 0x7fffffff;
    self->balls->ball->ev[4].frame = 0x7fffffff;
    self->balls->ball->ev[5].frame = 0x7fffffff;
    self->balls->ball->ev[6].frame = 0x7fffffff;
    self->balls->ball->ev[7].frame = 0x7fffffff;
    if (!init) {
        self->balls->ball->ev[0].frame = 0x7fffffff;
        self->balls->ball->ev[1].frame = 0x7fffffff;
        self->balls->ball->ev[2].frame = 0x7fffffff;
    }
    ball = self->balls->ball;
    l = &pred->samples;
    if (l->begin != l->end) {
        ball->ev[5].frame = l->begin->tick;
        ball->ev[6].frame = q5f1s_at(l, pred->first_sample)->tick;
        ball->ev[7].frame = q5f1s_back(l)->tick;
    } else if (mode == 0x81A72B79) {
        ball->ev[6].frame = pred->f58;
        ball->ev[7].frame = pred->f5c;
    }
    if (mode == 0x8F903DFB || mode == 0x02315629)
        ball->ev[2].frame = q5f1s_front(l)->tick;
    if (!init) {
        self->balls->ball->mode = mode;
        switch (mode) {
        case 0x02315629:
        case 0x81A72B79:
            ball->ev[0].frame = pred->f54;
            if (self->balls->ball->flag34)
                ball->ev[1].frame = pred->f50;
            break;
        case 0x9CAFB633:
            ball->ev[0].frame = self->flow->frame + 15;
            ball->ev[6].frame = self->flow->frame + 15;
            ball->ev[7].frame = self->flow->frame + 25;
            break;
        case 0xCA68AAEC:
            break;
        case 0xCAA7531F:
            ball->ev[1].frame = pred->f50;
            break;
        }
        if (self->flow->serve_phase) {
            int f = self->balls->ball->ev[2].frame;
            u8 none = (f == 0x7fffffff || f < 0);
            u8 due;
            if (none)
                due = 0;
            else
                due = f >= self->flow->frame;
            if (due)
                ball->ev[0].frame = ball->ev[2].frame;
        }
    }
}
