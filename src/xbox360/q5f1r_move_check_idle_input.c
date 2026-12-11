/* q5f1r_move: 0x88697750. Idle-input watchdog: when the countdown at +0x390 reaches zero, test the two stick
 * axes against the mode's limits (|ax| > 1300, or |ay| > limit + 50 with limit 549 in mode kind 2, else 412) and,
 * for level >= 2 states not tagged 0x6D2794E5, push event 0xBF9D9C32 or 0x2694CD88 for the current index,
 * depending on which of the two per-index slot tables is populated.
 * Codegen: abs is the fsel table select, written __fself(x - kZero, x, -x) with a named static zero. */
#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float c, float x, float y) { return c >= 0.0f ? x : y; }
#endif
static const float kZero = 0.0f;
static __inline float q5f1r_abs(float x) { return __fself(x - kZero, x, -x); }

typedef struct Q5f1rIdleState { unsigned char pad00[0x238]; unsigned tag; unsigned char pad23c[0x258 - 0x23c]; int level; } Q5f1rIdleState;
typedef struct Q5f1rIdleMode { unsigned char pad00[4]; int kind; } Q5f1rIdleMode;
typedef struct Q5f1rIdleCtx { unsigned char pad00[0x38]; Q5f1rIdleState *st; unsigned char pad3c[0x78 - 0x3c]; Q5f1rIdleMode *mode; } Q5f1rIdleCtx;
typedef struct Q5f1rIdleInput { unsigned char pad00[0x1b0]; float ax; unsigned char pad1b4[4]; float ay; } Q5f1rIdleInput;
typedef struct Q5f1rIdlePlayer {
    unsigned char pad00[0x20];
    Q5f1rIdleInput *in;         /* +0x20 */
    unsigned char pad24[0x34 - 0x24];
    Q5f1rIdleCtx *ctx;          /* +0x34 */
    void *own;                  /* +0x38 */
    unsigned char pad3c[0x318 - 0x3c];
    int idx;                    /* +0x318 */
    unsigned char pad31c[0x390 - 0x31c];
    int timer;                  /* +0x390 */
} Q5f1rIdlePlayer;

extern void ts4_push_pair_886965E0(void *st, unsigned id, int arg);

void ts4_check_idle_input_88697750(Q5f1rIdlePlayer *p)
{
    float lim, base;
    int over;
    if (--p->timer != 0)
        return;
    if (p->ctx->mode->kind == 2)
        lim = 549.0f;
    else
        lim = 412.0f;
    base = 1300.0f;
    over = (q5f1r_abs(p->in->ax) > base || q5f1r_abs(p->in->ay) > lim + 50.0f);
    if (!(unsigned char)over)
        return;
    if (p->ctx->st->level < 2)
        return;
    if (p->ctx->st->tag == 0x6d2794e5u)
        return;
    if (((unsigned *)p)[p->idx + 0x3b] != 0) {
        ts4_push_pair_886965E0(p->own, 0xbf9d9c32u, p->idx);
        return;
    }
    if (((unsigned *)p)[p->idx + 0x3f] != 0)
        ts4_push_pair_886965E0(p->own, 0x2694cd88u, p->idx);
}
