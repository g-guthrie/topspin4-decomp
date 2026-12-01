/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): school-play point add, sister of 0x888FBCA0 (q5s pub).
 * Route: plain (/Oc). Spec: work/specs/Q5S/q5s_pub_school_points.json.
 */
typedef unsigned char u8;
typedef struct Q5sSpFlag { u8 pad[0x4c]; int sum; int count; u8 dirty; } Q5sSpFlag;
typedef struct Q5sSpInner { u8 pad[0x10]; Q5sSpFlag *flag; } Q5sSpInner;
typedef struct Q5sSpDesc { u8 pad[0x60]; unsigned type; } Q5sSpDesc;
typedef struct Q5sSpCtx { u8 pad[0x24]; Q5sSpDesc *desc; u8 pad28[0x1c]; Q5sSpInner *inner; } Q5sSpCtx;
typedef struct Q5sSpBlock {
    int pad0;
    Q5sSpCtx *ctx;      /* +0x04 */
    int cursor;         /* +0x08 */
    int prev_cursor;    /* +0x0C */
    u8 pad10[0x8a];
    u8 refresh;         /* +0x9A */
    u8 pad9b[5];
    int a0;             /* +0xA0 */
    int pada4;
    int a8;             /* +0xA8 */
    u8 pending;         /* +0xAC */
    u8 padad[3];
    int b0;             /* +0xB0 */
} Q5sSpBlock;

void ts4_school_play_add_score_888FBA90(int points);

/* Swing_DLL.xex 0x888FBD40: add `n` points. With descriptor type 0x30F9B07C the points are pooled into the
 * pending block (sum/count mirrored into the flag record); otherwise the cursor advances by b0 * n (or by n when
 * negative), the score is optionally credited, and the refresh byte is set. Returns 0 only for n == 0 outside
 * the pooled mode with b0 * n <= 0. */
int ts4_school_play_add_points_888FBD40(Q5sSpBlock *o, int n, u8 credit)
{
    Q5sSpCtx *ctx = o->ctx;
    if (ctx->desc->type == 0x30F9B07C) {
        if (n > 0) {
            if (!o->pending) {
                o->pending = 1;
                o->a0 = n;
                o->a8 = 1;
            } else {
                o->a0 += n;
                o->a8 += 1;
            }
            ctx->inner->flag->sum = o->a0;
            o->ctx->inner->flag->count = o->a8;
            o->ctx->inner->flag->dirty = 1;
        }
        return 1;
    }
    {
        int p = o->b0 * n;
        if (p > 0) {
            int c = o->cursor;
            o->cursor = c + p;
            o->prev_cursor = c;
            if (credit)
                ts4_school_play_add_score_888FBA90(p);
            o->refresh = 1;
            return 1;
        }
    }
    if (n < 0) {
        int c = o->cursor;
        o->cursor = c + n;
        o->prev_cursor = c;
        if (credit)
            ts4_school_play_add_score_888FBA90(n);
        o->refresh = 1;
        return 1;
    }
    return 0;
}
