/* nearmiss: 60 off (perm not run); LTCG /Oc auto-context, same size 0x238. Blocker: target reads b (r5) stats/team before a, keeps two copies of the rel offset for count++ (mr r4,r5; separate load/store adds), third store is (ia*8+base) stwx offset, and li r8,1 sits only in the >= arm. Tried: 4 accessor forms, fb>fa vs fa<fb, split read/write of count (all 60..127). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1eRel { int offset; };
struct Q5f1eStreak { int count; u8 flag; u8 pad[3]; };   /* 8 bytes */
struct Q5f1eData { float threshold; int limit; u32 w8; struct Q5f1eRel streaks; };
struct Q5f1eP20 { u8 pad[0x16C]; u32 state; };
struct Q5f1eP28 { u8 pad_00[0x48]; u8 b48; u8 pad_49[0x5A]; u8 ba3; };
struct Q5f1eP34 { u8 pad[0x28]; struct Q5f1eP28 *p28; };
struct Q5f1eP38 { u8 pad[0x74C]; u8 b74c; };
struct Q5f1eSelf {
    u8 pad_00[0x20];
    struct Q5f1eP20 *p20;      /* +0x20 */
    u32 w24;
    struct Q5f1eData *data;    /* +0x28 */
    u8 pad_2c[8];
    struct Q5f1eP34 *p34;      /* +0x34 */
    struct Q5f1eP38 *p38;      /* +0x38 */
};
struct Q5f1eStats { u8 pad[0x588]; float value; };
struct Q5f1eTeam { u8 pad[0x28]; int index; };
struct Q5f1ePlayer { u8 pad_00[0x4C]; struct Q5f1eTeam *team; u8 pad_50[0x24]; struct Q5f1eStats *stats; };
extern char lbl_880F3E68[], lbl_880F3E7C[], lbl_880F3E80[], lbl_880F3E84[], lbl_880F3E9C[];
int ts4_format_text(char *buf, int size, const char *fmt, ...);

static __inline struct Q5f1eStreak *q5f1e_streak(struct Q5f1eRel *r, int i) { return (struct Q5f1eStreak *)((char *)r + r->offset) + i; }

void ts4_move_update_streaks_886674E8(struct Q5f1eSelf *self, struct Q5f1ePlayer *a, struct Q5f1ePlayer *b)
{
    float fb = b->stats->value;
    float fa = a->stats->value;
    int ib = b->team->index;
    int ia = a->team->index;
    if (fa < fb && fb > self->data->threshold && self->p20->state != 0x2E20A34Eu) {
        q5f1e_streak(&self->data->streaks, ib)->count++;
        q5f1e_streak(&self->data->streaks, ia)->flag = 0;
        q5f1e_streak(&self->data->streaks, ia)->count = 0;
    } else {
        q5f1e_streak(&self->data->streaks, ib)->count = 0;
    }
    if (q5f1e_streak(&self->data->streaks, ib)->count >= self->data->limit)
        q5f1e_streak(&self->data->streaks, ib)->flag = 1;
    else
        q5f1e_streak(&self->data->streaks, ib)->flag = 0;
    if ((self->p34->p28->ba3 && self->p34->p28->b48) || self->p38->b74c == 1) {
        char buf[0x40];
        ts4_format_text(buf, 0x40, lbl_880F3E68);
        ts4_format_text(buf, 0x40, lbl_880F3E84,
            q5f1e_streak(&self->data->streaks, 0)->flag == 1 ? lbl_880F3E7C : lbl_880F3E80,
            q5f1e_streak(&self->data->streaks, 0)->count,
            q5f1e_streak(&self->data->streaks, 1)->flag == 1 ? lbl_880F3E7C : lbl_880F3E80,
            q5f1e_streak(&self->data->streaks, 1)->count);
        ts4_format_text(buf, 0x40, lbl_880F3E9C, fb, fa);
    }
}
