/* nearmiss: 30 off aligned (sd), same length minus 1 insn; blocker: target hoists &clip->b (addi r10,clip,0x7c) above the kind compare for the second arm but recomputes it in the first arm (lwz 0x7c(clip); addi; add) and loads b->angle before heading; every source form tried either CSEs the two or folds offsets. LTCG context must NOT include the angle-wrap body (it frees f2 and drops the f31 save). check: python3 tools/fn_check_ltcg.py <abs src> ts4_swing_turn_886CBD68=0x886CBD68 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* Swing animation engine: turn target of a swing clip. */

typedef struct Q5sR8TurnA { char pad_00[0x38]; float start; /* +0x38 */ } Q5sR8TurnA;
typedef struct Q5sR8TurnB { char pad_00[4]; float angle; /* +0x04 */ char pad_08[4]; float angle2; /* +0x0C */ } Q5sR8TurnB;
typedef struct Q5sR8TurnClip {
    char pad_00[0x70];
    int a;                       /* +0x70 self-relative -> Q5sR8TurnA */
    char pad_74[0x7C - 0x74];
    int b;                       /* +0x7C self-relative -> Q5sR8TurnB */
    unsigned int kind;           /* +0x80 */
} Q5sR8TurnClip;
typedef struct Q5sR8TurnRef { char pad_00[8]; Q5sR8TurnClip *clip; /* +0x08 */ } Q5sR8TurnRef;
typedef struct Q5sR8Turn {
    char pad_00[4];
    Q5sR8TurnRef *ref;           /* +0x04 */
    char pad_08[4];
    float time;                  /* +0x0C */
    char pad_10[4];
    float now;                   /* +0x14 */
    char pad_18[0x34 - 0x18];
    struct Q5sR8Turn *prev;      /* +0x34 */
    char pad_38[0x48 - 0x38];
    float turn;                  /* +0x48 */
    float heading;               /* +0x4C */
    float heading2;              /* +0x50 */
} Q5sR8Turn;

extern void ts4_angle_wrap_pi_8817B608(float *angle);
static const float q5s_r8_turn_zero = 0.0f;

#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline Q5sR8TurnA *q5s_r8_turn_a(int *p) { return (Q5sR8TurnA *)((char *)p + *p); }
static __forceinline Q5sR8TurnB *q5s_r8_turn_b(int *p) { return (Q5sR8TurnB *)((char *)p + *p); }

static __inline unsigned char q5s_r8_neg(float f) { return (unsigned char)(*(unsigned short *)&f >> 15); }

/* 0x886CBD68: turn of a swing clip. A start clip turns towards its angle once its start time has
 * passed (0 before); a follow-up clip turns from the previous clip's heading (0 when the previous clip
 * has not started) and remembers the heading it used. */
void ts4_swing_turn_886CBD68(Q5sR8Turn *self)
{
    Q5sR8TurnClip *clip = self->ref->clip;
    int *pb = &clip->b;
    if (clip->kind == 0x490B9918u) {
        Q5sR8TurnA *a = q5s_r8_turn_a(&clip->a);
        Q5sR8TurnB *b = q5s_r8_turn_b(&clip->b);
        if (q5s_r8_neg(self->now - a->start)) {
            self->turn = q5s_r8_turn_zero;
        } else {
            float t = self->heading - b->angle;
            ts4_angle_wrap_pi_8817B608(&t);
            self->turn = t;
        }
    } else if (clip->kind == 0x82047F82u) {
        Q5sR8TurnB *b = q5s_r8_turn_b(pb);
        Q5sR8Turn *p = self->prev;
        if (p != 0) {
            Q5sR8TurnClip *pc = p->ref->clip;
            float h = q5s_r8_turn_zero;
            Q5sR8TurnA *pa = q5s_r8_turn_a(&pc->a);
            float t;
            if (pc->kind == 0x490B9918u) {
                if (!q5s_r8_neg(self->time - pa->start))
                    h = p->heading;
            } else if (pc->kind == 0x82047F82u) {
                if (q5s_r8_neg(self->time - pa->start))
                    h = p->heading2;
                else
                    h = p->heading;
            }
            t = h - b->angle2;
            ts4_angle_wrap_pi_8817B608(&t);
            self->heading2 = h;
            self->turn = t;
        }
    }
}
