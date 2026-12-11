/* nearmiss: 32 off, same size (perm --targeted 240 s, 372 candidates: best 32); blocker: register numbering and three operand orders.
 * 0x88676668: picks the "tension" state hash at state+0x64 (previous value kept at +0x60):
 *   0xC920AC38 (high) / 0x4850AF43 (medium) / 0x26296DD2 (none), from five mode bytes of the state (+0x34, +0x35,
 *   +0x38, +0x39, +0x3A), the two sides' game counts (sum, and the other side's own count), the set difference of
 *   the two players and two per-player flag bytes (+0xC / +0xD of 0x10-byte records). Plain route, default flags.
 * What is proven: all control flow and every load/store; the three self-relative arrays must be read through
 * inline accessors taking `&obj->rel` (a macro folds the member offsets: 131 off); the two "any player" flags must
 * be `if (a || b) f = 1; else f = 0;` (`f = a || b` and a bool helper give clrlwi/subfe forms).
 * Left: (1) the target keeps turn/offset/copy in r5/r7/r6, sum in r4 and diff in r8 (here r6/r5/r7, r5, r4);
 * (2) it loads info[1].sets (+0x78) before info[0].sets; (3) the first sides access is (i*24 + base) + offset and
 * the first flags access is base + offset, while every later access (and all of them here) is (i*24 + offset) +
 * base / offset + base. Tried: five accessor spellings, nested data()+i accessors, int index, const, locals for
 * ctx/st/turn, sum before/after diff, s1/s0 locals (34), int side/other, sum operands swapped.
 */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1eRel { int offset; };
struct Q5f1eSide { u32 w0, w4, w8; int games; u32 w10, w14; };   /* 0x18 */
struct Q5f1eScoreInfo { u8 pad_00[0x38]; int sets; u32 w3c; };   /* 0x40 */
struct Q5f1eFlags { u8 pad_00[0xC]; u8 b_c, b_d; u8 pad_0e[2]; }; /* 0x10 */
struct Q5f1eWorld { u8 pad_000[0x33C]; struct Q5f1eRel flags; u8 pad_340[0xC]; struct Q5f1eRel info; };
struct Q5f1eTurn { u8 pad_00[0x54]; u32 side; };
struct Q5f1eCtx { u8 pad_00[0x38]; struct Q5f1eWorld *world; u8 pad_3c[8]; struct Q5f1eTurn *turn; };
struct Q5f1eState {
    u8 pad_00[0x24];
    struct Q5f1eRel sides;     /* +0x24 */
    u8 pad_28[0xC];
    u8 b34, b35, b36, b37, b38, b39, b3a, b3b;
    u8 pad_3c[0x24];
    u32 prev;                  /* +0x60 */
    u32 cur;                   /* +0x64 */
};
struct Q5f1eSelf { void *vt; struct Q5f1eCtx *ctx; struct Q5f1eState *st; };

static __inline struct Q5f1eSide *q5f1e_side(struct Q5f1eRel *r, u32 i) { return (struct Q5f1eSide *)((char *)r + r->offset) + i; }
static __inline struct Q5f1eScoreInfo *q5f1e_info(struct Q5f1eRel *r, u32 i) { return (struct Q5f1eScoreInfo *)((char *)r + r->offset) + i; }
static __inline struct Q5f1eFlags *q5f1e_flags(struct Q5f1eRel *r, u32 i) { return (struct Q5f1eFlags *)((char *)r + r->offset) + i; }

void ts4_rules_update_tension_88676668(struct Q5f1eSelf *self)
{
    u8 b34, b35, b38, b39, b3a, fa, fb, hi, mid;
    u32 side, other;
    int sum, diff, og;

    self->st->prev = self->st->cur;
    b34 = self->st->b34; b35 = self->st->b35; b38 = self->st->b38; b39 = self->st->b39; b3a = self->st->b3a;
    side = self->ctx->turn->side;
    other = side ^ 1;
    sum = q5f1e_side(&self->st->sides, side)->games + q5f1e_side(&self->st->sides, other)->games;
    diff = q5f1e_info(&self->ctx->world->info, 0)->sets - q5f1e_info(&self->ctx->world->info, 1)->sets;
    if (diff < 0) diff = -diff;
    if (q5f1e_flags(&self->ctx->world->flags, 0)->b_c || q5f1e_flags(&self->ctx->world->flags, 1)->b_c) fa = 1; else fa = 0;
    if (q5f1e_flags(&self->ctx->world->flags, 0)->b_d || q5f1e_flags(&self->ctx->world->flags, 1)->b_d) fb = 1; else fb = 0;
    hi = 0; mid = 0;
    og = q5f1e_side(&self->st->sides, other)->games;
    if (b34) {
        if (sum >= 9) hi = 1; else if (sum >= 5) mid = 1;
    } else if (b35) {
        if (sum >= 15) hi = 1; else if (sum >= 7) mid = 1;
    } else if (b39 || b3a) {
        hi = 1;
    } else if (b38) {
        if (diff <= 1) hi = 1; else mid = 1;
    } else if (fa || og >= 2 || (fb && diff <= 1)) {
        mid = 1;
    }
    if (hi) self->st->cur = 0xC920AC38u;
    else if (mid) self->st->cur = 0x4850AF43u;
    else self->st->cur = 0x26296DD2u;
}
