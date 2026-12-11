/* World subsystem, round 3: state resets (plain route). */
typedef unsigned char u8;
typedef unsigned int u32;

/* ---- 0x888C93E8 */
typedef struct Q5RVec12 { void *first; void *last; void *end; } Q5RVec12;
typedef struct Q5RClock { char pad0[0x27c]; u32 now; } Q5RClock;
extern Q5RClock *lbl_88D45B1C;
void ts4_vec12_move_tail_88161620(Q5RVec12 *v);

/* 0x14-byte block at +0xb0: two counters, a tag word and two flags. */
typedef struct Q5RTagBlock {
    u32 count0;         /* +0x00 */
    u32 count1;         /* +0x04 */
    u32 tag;            /* +0x08 */
    u8 flag0;           /* +0x0c */
    u8 flag1;           /* +0x0d */
    char pad0e[2];
} Q5RTagBlock;

typedef struct Q5RState {
    char pad00[0x1c];
    u32 stamp;          /* +0x1c */
    Q5RVec12 list_a;    /* +0x20 */
    Q5RVec12 list_b;    /* +0x2c */
    u8 active;          /* +0x38 */
    char pad39[3];
    u32 w3c;            /* +0x3c */
    char pad40[0x40];
    u32 w80;            /* +0x80 */
    u32 w84;            /* +0x84 */
    float f88;          /* +0x88 */
    float f8c;          /* +0x8c */
    float f90;          /* +0x90 */
    float f94;          /* +0x94 */
    float vec98[6];     /* +0x98: two float3 */
    Q5RTagBlock blk;    /* +0xb0 */
    u32 wc0;            /* +0xc0 */
    u32 wc4;            /* +0xc4 */
} Q5RState;

static void q5r_set3(float *p, float a, float b, float c)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
}

/* The tag block init as its own helper gives the target's store order (tag, flags, counters). */
static void q5r_tag_block_init(Q5RTagBlock *b)
{
    b->tag = 0xD2C0AEC0;
    b->flag0 = 0;
    b->flag1 = 0;
    b->count0 = 0;
    b->count1 = 0;
}

/* Swing_DLL.xex 0x888C93E8: stamp +0x1c from the clock (lbl_88D45B1C +0x27c), trim both 12-byte lists, then
 * clear the flags, counters and floats and reset the tag block. */
void ts4_state_reset_888C93E8(Q5RState *t)
{
    t->stamp = lbl_88D45B1C->now;
    ts4_vec12_move_tail_88161620(&t->list_a);
    ts4_vec12_move_tail_88161620(&t->list_b);
    t->active = 0;
    t->w3c = 0;
    t->f90 = 0.0f;
    t->w80 = 0;
    t->f94 = 0.0f;
    t->w84 = 0;
    t->f88 = 0.0f;
    t->f8c = 0.0f;
    q5r_tag_block_init(&t->blk);
    q5r_set3(&t->vec98[0], 0.0f, 0.0f, 0.0f);
    q5r_set3(&t->vec98[3], 0.0f, 0.0f, 0.0f);
    t->wc0 = 0;
    t->wc4 = 0;
}
