/* nearmiss: ~137 off, size 0x250 vs 0x254 (perm not run); missing the two dead addi (state+0xF20, +0xF44) of an inlined sub-object helper and the clrrwi copies that forward the two slot pointers to the 1.0 stores; rest is register drift from those */
/* q5f1r_ctrl: 0x886902E8. Fatigue_Init (docs/gameplay/timing-and-fatigue.md s2): at match start bind the four
 * per-player stat slots, zero the fatigue sums and outputs, set CurrentVigor = CurrentRecovery = VigorMax = 1,
 * run the constant graphs and keep a snapshot of the whole Fatigue block (state+0xF20, 24 floats). */
typedef struct Q5f1rFatigue {
    float in[5];                                 /* +0xF20 SumAcceleration, SumPowerfulFactor, anim cost, carried, Random */
    float f14, f18, f1c;
    float f20;                                   /* +0xF40 */
    float out[3];                                /* +0xF44 point cost, match total, +0xF4C */
    float f30;                                   /* +0xF50 recovery per rest unit */
    float vigor;                                 /* +0xF54 CurrentVigor */
    float recovery;                              /* +0xF58 CurrentRecovery */
    float f3c, f40;
    float vigor_max;                             /* +0xF64 VigorMax */
    float tired;                                 /* +0xF68 */
    float f4c, f50, f54, f58;
    float f5c;                                   /* +0xF7C */
} Q5f1rFatigue;
typedef struct Q5f1rState { char pad[0xf20]; Q5f1rFatigue fat; } Q5f1rState;
typedef struct Q5f1rStatRow { char pad[0x10]; float s10; float s14; float s18; float s1c; float s20; char pad24[0x11c]; } Q5f1rStatRow;
typedef struct Q5f1rStatTab { int off; } Q5f1rStatTab;
typedef struct Q5f1rStats { char pad[0x104]; Q5f1rStatTab tab; } Q5f1rStats;
typedef struct Q5f1rMatch { char pad[0x44]; Q5f1rStats *stats; } Q5f1rMatch;
typedef struct Q5f1rRoot {
    char pad00[0x14];
    int index;                                   /* +0x14 */
    char pad18[0x30];
    Q5f1rMatch *match;                           /* +0x48 */
    char pad4c[0x28];
    Q5f1rState *state;                           /* +0x74 */
} Q5f1rRoot;
typedef struct Q5f1rFatigueCtl {
    Q5f1rRoot *root;                             /* +0x000 */
    char pad004[0x88];
    char graph_const[0x44];                      /* +0x08C */
    char graph_reset[0x44];                      /* +0x0D0 */
    char graph_post[0x44];                       /* +0x114 */
    unsigned int vigor_slot;                           /* +0x158 */
    unsigned int recovery_slot;                        /* +0x15C */
    float *vigor_start;                          /* +0x160 */
    float *recovery_start;                       /* +0x164 */
    Q5f1rFatigue saved;                          /* +0x168 */
} Q5f1rFatigueCtl;

void ts4_loop_call_seq_u32_off2c_8890E988(void *graph);
void ts4_set_range_progress_8865F858(Q5f1rFatigueCtl *self);

static __inline Q5f1rStatRow *q5f1r_row(Q5f1rRoot *o)
{
    Q5f1rStatTab *t = &o->match->stats->tab;
    return (Q5f1rStatRow *)((char *)t + t->off) + o->index;
}

extern const float g_ts4_event_value;
extern const float g_ts4_script_constants[];

static __inline void q5f1r_out_touch(float *out) { (void)out; }
static __inline void q5f1r_fat_carry(Q5f1rFatigue *f)
{
    q5f1r_out_touch(f->out);
    f->f20 = f->f5c;
}

static __inline void q5f1r_latch(float *v, float *vs, float *r, float *rs)
{
    *vs = *v;
    *rs = *r;
}

void ts4_fatigue_init_886902E8(Q5f1rFatigueCtl *self)
{
    Q5f1rRoot *o;
    Q5f1rState *st, *s;
    float zero, one;
    ts4_loop_call_seq_u32_off2c_8890E988(self->graph_reset);
    o = self->root;
    zero = g_ts4_event_value;
    one = g_ts4_script_constants[988];
    st = o->state;
    q5f1r_fat_carry(&st->fat);
    self->vigor_slot = (unsigned int)&q5f1r_row(o)->s10;
    self->recovery_slot = (unsigned int)&q5f1r_row(o)->s14;
    self->vigor_start = &q5f1r_row(o)->s1c;
    self->recovery_start = &q5f1r_row(o)->s20;
    s = o->state;
    s->fat.in[0] = zero;
    s->fat.in[1] = zero;
    s->fat.in[3] = zero;
    s->fat.out[0] = zero;
    s->fat.out[1] = zero;
    s->fat.out[2] = zero;
    s->fat.vigor = one;
    s->fat.recovery = one;
    s->fat.vigor_max = one;
    *(float *)self->vigor_slot = one;
    *(float *)self->recovery_slot = one;
    s->fat.in[2] = zero;
    ts4_loop_call_seq_u32_off2c_8890E988(self->graph_const);
    ts4_set_range_progress_8865F858(self);
    ts4_loop_call_seq_u32_off2c_8890E988(self->graph_post);
    q5f1r_latch((float *)self->vigor_slot, self->vigor_start, (float *)self->recovery_slot, self->recovery_start);
    ((float *)&self->saved)[0] = ((const float *)&st->fat)[0];
    ((float *)&self->saved)[1] = ((const float *)&st->fat)[1];
    ((float *)&self->saved)[2] = ((const float *)&st->fat)[2];
    ((float *)&self->saved)[3] = ((const float *)&st->fat)[3];
    ((float *)&self->saved)[4] = ((const float *)&st->fat)[4];
    ((float *)&self->saved)[5] = ((const float *)&st->fat)[5];
    ((float *)&self->saved)[6] = ((const float *)&st->fat)[6];
    ((float *)&self->saved)[7] = ((const float *)&st->fat)[7];
    ((float *)&self->saved)[8] = ((const float *)&st->fat)[8];
    ((float *)&self->saved)[9] = ((const float *)&st->fat)[9];
    ((float *)&self->saved)[10] = ((const float *)&st->fat)[10];
    ((float *)&self->saved)[11] = ((const float *)&st->fat)[11];
    ((float *)&self->saved)[12] = ((const float *)&st->fat)[12];
    ((float *)&self->saved)[13] = ((const float *)&st->fat)[13];
    ((float *)&self->saved)[14] = ((const float *)&st->fat)[14];
    ((float *)&self->saved)[15] = ((const float *)&st->fat)[15];
    ((float *)&self->saved)[16] = ((const float *)&st->fat)[16];
    ((float *)&self->saved)[17] = ((const float *)&st->fat)[17];
    ((float *)&self->saved)[18] = ((const float *)&st->fat)[18];
    ((float *)&self->saved)[19] = ((const float *)&st->fat)[19];
    ((float *)&self->saved)[20] = ((const float *)&st->fat)[20];
    ((float *)&self->saved)[21] = ((const float *)&st->fat)[21];
    ((float *)&self->saved)[22] = ((const float *)&st->fat)[22];
    ((float *)&self->saved)[23] = ((const float *)&st->fat)[23];
}
