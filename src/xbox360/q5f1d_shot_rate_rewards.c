/* Shot evaluator: push the reward hashes earned by the shot just summarised (Swing_DLL.xex 0x88673C50,
 * 0x1f0 bytes). Reads the summary record at shot (+0x20) + 0x110 (filled by 0x88675840) against the tuning
 * block (+0x28) and appends to the reward list (+0x38, 0x88673630): the summary's own hash at +0x64 when it
 * is 0x990377a5 (and the efficiency +0x308 beats tuning +0x10c) or 0x7eb30f90, a pair chosen by +0x8d and
 * the value +0x314, the kind hash 0x9cafb633, the 0x2e20a34e kind (which also sets list +0x74a) or the
 * two-threshold reward 0xadacb502 (sets +0x375), and the two latched flags +0x374 / +0x37f, which are
 * then cleared.
 * The hash is passed as a one-word struct by value (as Ga3Id elsewhere): the compared constant then stays
 * in r11 and reaches the call through `mr r4,r11`; a plain u32 argument is built straight into r4. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1dRwSummary {
    char pad0[0x5c];
    u32 kind;
    char pad60[4];
    u32 f64;
    float f68;
    char pad6c[8];
    float f74;
    float f78;
    char pad7c[0x11];
    u8 f8d;
} Q5f1dRwSummary;
typedef struct Q5f1dRwShot { char pad0[0x110]; Q5f1dRwSummary sum; } Q5f1dRwShot;
typedef struct Q5f1dRwTuning {
    char pad0[0xd0];
    float fd0, fd4, fd8, fdc, fe0;
    char pade4[0x28];
    float f10c;
} Q5f1dRwTuning;
typedef struct Q5f1dRwList { char pad0[0x74a]; u8 f74a; } Q5f1dRwList;
typedef struct Q5f1dRwSelf {
    char pad0[0x20];
    Q5f1dRwShot *shot;
    char pad24[4];
    Q5f1dRwTuning *tuning;
    char pad2c[0xc];
    Q5f1dRwList *rewards;
    char pad3c[0x308 - 0x3c];
    float eff;
    char pad30c[8];
    float f314;
    char pad318[0x374 - 0x318];
    u8 f374;
    u8 f375;
    char pad376[9];
    u8 f37f;
} Q5f1dRwSelf;
typedef struct Q5f1dRwId { u32 v; } Q5f1dRwId;
extern void ts4_shot_reward_list_push_88673630(Q5f1dRwList *list, Q5f1dRwId id);
static __inline void q5f1d_rw_push(Q5f1dRwList *list, u32 id) { Q5f1dRwId t; t.v = id; ts4_shot_reward_list_push_88673630(list, t); }

void ts4_shot_rate_rewards_88673C50(Q5f1dRwSelf *self)
{
    Q5f1dRwSummary *s = &self->shot->sum;
    float c = s->f74;
    float d = s->f78;
    float e = s->f68;
    u32 id;

    id = 0x990377a5;
    if (s->f64 == id && self->eff > self->tuning->f10c) {
        q5f1d_rw_push(self->rewards, id);
    }
    id = 0x7eb30f90;
    if (s->f64 == id) {
        q5f1d_rw_push(self->rewards, id);
    }
    if (s->f8d && self->f314 < self->tuning->fe0) {
        if (c > self->tuning->fdc) {
            q5f1d_rw_push(self->rewards, 0x6d63f44a);
        } else {
            q5f1d_rw_push(self->rewards, 0x50bf2728);
        }
    }
    if (s->f8d) {
        q5f1d_rw_push(self->rewards, 0x71198650);
    }
    id = 0x9cafb633;
    if (s->kind == id) {
        q5f1d_rw_push(self->rewards, id);
    }
    if (s->kind == 0x2e20a34e) {
        self->rewards->f74a = 1;
        if (d > self->tuning->fd0) {
            q5f1d_rw_push(self->rewards, 0x7f1731e8);
        }
    } else if (d > self->tuning->fd4 && e > self->tuning->fd8) {
        q5f1d_rw_push(self->rewards, 0xadacb502);
        self->f375 = 1;
    }
    if (self->f374 == 1) {
        q5f1d_rw_push(self->rewards, 0x555999b1);
    }
    if (self->f37f == 1) {
        q5f1d_rw_push(self->rewards, 0x731f583e);
    }
    self->f374 = 0;
    self->f37f = 0;
}
