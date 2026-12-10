/* nearmiss: 23 off (perm best 23); blocker: target reloads the row table offset for end() (lwz r9,0(r11)) with both self stores (+0x308, +0x2f8) scheduled before begin(); a store between begin and end gives the reload but stays after the begin branch; stores first gives CSE (107 off, mostly shifted) */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1dEffRow {
    u32 id;
    float b_lo, b_hi;
    float a_lo, a_hi;
    float c_lo, c_hi;
    float d_lo, d_hi;
    float e_lo, e_hi;
    u8 f2c;
    char pad2d[3];
} Q5f1dEffRow;
typedef struct Q5f1dEffTable { int rel; int count; } Q5f1dEffTable;
typedef struct Q5f1dEffTuning {
    char pad0[0x90];
    Q5f1dEffTable rows;
    char pad98[5];
    u8 f9d;
    char pad9e[0xe4 - 0x9e];
    int streak_min;
    float streak_eff;
} Q5f1dEffTuning;
typedef struct Q5f1dEffShot {
    char pad0[0x16c];
    u32 kind;
    char pad170[8];
    float f178;
    char pad17c[8];
    float f184;
    float f188;
} Q5f1dEffShot;
typedef struct Q5f1dEffStats { char pad0[0x588]; float eff; } Q5f1dEffStats;
typedef struct Q5f1dEffPlayer { char pad0[0x74]; Q5f1dEffStats *stats; } Q5f1dEffPlayer;
typedef struct Q5f1dEffSelf {
    char pad0[0x20];
    Q5f1dEffShot *shot;
    char pad24[4];
    Q5f1dEffTuning *tuning;
    char pad2c[0xc];
    void *rewards;
    char pad3c[0x2f8 - 0x3c];
    u32 cls;
    char pad2fc[0xc];
    float eff;
    u8 f30c;
    char pad30d[0x378 - 0x30d];
    u32 streak;
} Q5f1dEffSelf;
extern void ts4_shot_reward_list_push_88673630(void *list, u32 id);

static __inline Q5f1dEffRow *q5f1d_eff_begin(Q5f1dEffTable *t)
{
    Q5f1dEffRow *r = 0;
    if (t->rel != -1) r = (Q5f1dEffRow *)((char *)t + t->rel);
    return r;
}
static __inline Q5f1dEffRow *q5f1d_eff_end(Q5f1dEffTable *t)
{
    Q5f1dEffRow *r = 0;
    if (t->rel != -1) r = (Q5f1dEffRow *)((char *)t + t->rel) + t->count;
    return r;
}

void ts4_shot_rate_efficiency_88673A78(Q5f1dEffSelf *self, Q5f1dEffPlayer *a, Q5f1dEffPlayer *b)
{
    Q5f1dEffShot *shot;
    Q5f1dEffTuning *tuning;
    Q5f1dEffRow *row;
    Q5f1dEffRow *end;
    float c, d, e, ea, eb;
    Q5f1dEffTable *t;

    if (a == b) {
        return;
    }
    shot = self->shot;
    c = shot->f184;
    d = shot->f188;
    e = shot->f178;
    ea = a->stats->eff;
    eb = b->stats->eff;
    self->eff = ea;
    tuning = self->tuning;
    t = &tuning->rows;
    row = q5f1d_eff_begin(t);
    self->cls = 0x26296dd2;
    end = q5f1d_eff_end(t);
    if (ea > tuning->streak_eff) {
        self->streak++;
    } else {
        self->streak = 0;
    }
    if ((int)self->streak >= tuning->streak_min) {
        ts4_shot_reward_list_push_88673630(self->rewards, 0x035d301f);
    }
    if (self->tuning->f9d != 1 && self->shot->kind == 0x2e20a34e) {
        return;
    }
    for (; row != end; row++) {
        if (eb >= row->b_lo && eb <= row->b_hi && ea >= row->a_lo && ea <= row->a_hi &&
            c >= row->c_lo && c <= row->c_hi && d >= row->d_lo && d <= row->d_hi &&
            e > row->e_lo && e <= row->e_hi && (!self->f30c || row->f2c)) {
            ts4_shot_reward_list_push_88673630(self->rewards, row->id);
            self->cls = row->id;
            return;
        }
    }
}
