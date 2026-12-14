#include "host_compat.h"
/* q5s nmo34 0x887E70C0: begin a slot round. Resets the slot table (ts4_slots_reset_887D0468) and the
 * per-round words/flags, sets blk(+0xa8)->b225 from the context's live flag (+0x1c set, +0x1d clear), the
 * player's +0x444 value against script constant 267 or +0x160, the mode word (+0x58) and the +0x99/+0x9a
 * pair, then runs fn_887D97C8 and the rng table fill, saving blk words +0x240/+0x244 around the fill
 * while live; returns 1 (and sets blk->b24a and +0x9c) when an entry attaches, else sets +0x68 = 4.
 * LTCG route, /Oc, context flags(/Ob1):src/xbox360/cx40_a.c (LTCG knows the reset keeps r3, so the
 * caller keeps self in r3 for the stores after the call). Codegen: store order is reverse source order
 * for the +0xa0/+0xa4 pair and the saved pair; the live test is a u8 inline (mr r11,r29/r30 bool).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34MfCtx { char pad[0x1c]; u8 b1c; u8 b1d; char p1e[0x99 - 0x1e]; u8 b99; u8 b9a; char p9b[0xd5 - 0x9b]; u8 bd5; } Q5sNmo34MfCtx;
typedef struct Q5sNmo34MfPl { char pad[0x160]; float f160; char p164[0x444 - 0x164]; float f444; } Q5sNmo34MfPl;
typedef struct Q5sNmo34MfBlk { char pad[0x225]; u8 b225; char p226[0x228 - 0x226]; u32 w228; char p22c[0x22f - 0x22c]; u8 b22f; u32 w230; u8 b234; char p235[0x240 - 0x235]; u32 w240; u32 w244; char p248[0x24a - 0x248]; u8 b24a; } Q5sNmo34MfBlk;
typedef struct Q5sNmo34MfSelf {
    char pad[0x58]; int w58; char p5c[0x68 - 0x5c]; u32 w68; char p6c[0x9c - 0x6c]; u8 b9c; char p9d[0xa0 - 0x9d];
    u32 wa0; u32 wa4; Q5sNmo34MfBlk *blk; char pac[0xec - 0xac]; u32 wec; u32 wf0; char pf4[0x104 - 0xf4];
    Q5sNmo34MfPl *pl; char p108[0x11c - 0x108]; Q5sNmo34MfCtx *ctx; char p120[0x126 - 0x120]; u8 b126;
    char p127[0x1a8 - 0x127]; int w1a8; int w1ac; char p1b0[0x2fe - 0x1b0]; u8 b2fe;
} Q5sNmo34MfSelf;
extern float g_ts4_script_constants[];
extern void ts4_slots_reset_887D0468(Q5sNmo34MfSelf *);
extern void fn_887D97C8(Q5sNmo34MfSelf *);
extern void ts4_rng_fill_table_887CECA8(Q5sNmo34MfSelf *);
extern u8 ts4_attach_first_usable_887E6FE8(Q5sNmo34MfSelf *);
static __inline u8 q5s_nmo34_mf_live(Q5sNmo34MfCtx *c) { return c->b1c && !c->b1d; }
TS4_UNUSED_HELPER static __inline u8 q5s_nmo34_mf_ok(Q5sNmo34MfCtx *c) { return !c->b99 || c->b9a; }

u8 ts4_slots_begin_887E70C0(Q5sNmo34MfSelf *self)
{
    Q5sNmo34MfCtx *c;
    ts4_slots_reset_887D0468(self);
    self->wa0 = 0;
    self->wa4 = 0;
    self->b2fe = 0;
    self->b126 = 0;
    self->blk->b234 = 0;
    self->blk->w230 = 0;
    self->blk->w228 = 0;
    self->blk->b22f = 0;
    self->w1a8 = -1;
    self->w1ac = -1;
    c = self->ctx;
    if (q5s_nmo34_mf_live(c) && self->pl->f444 >= g_ts4_script_constants[267] && self->w58 == 1 && (!c->b99 || c->b9a))
        self->blk->b225 = 1;
    else if (!q5s_nmo34_mf_live(c) && self->pl->f160 <= self->pl->f444 && !c->bd5 && (!c->b99 || c->b9a))
        self->blk->b225 = 1;
    else
        self->blk->b225 = 0;
    fn_887D97C8(self);
    if (q5s_nmo34_mf_live(self->ctx)) {
        Q5sNmo34MfBlk *b = self->blk;
        u32 lo = b->w240;
        u32 hi = b->w244;
        self->wec = lo;
        self->wf0 = hi;
    }
    ts4_rng_fill_table_887CECA8(self);
    if (q5s_nmo34_mf_live(self->ctx)) {
        self->blk->w240 = self->wec;
        self->blk->w244 = self->wf0;
    }
    if (ts4_attach_first_usable_887E6FE8(self)) {
        self->blk->b24a = 1;
        self->b9c = 1;
        return 1;
    }
    self->w68 = 4;
    return 0;
}
