/* Shot tracker: fill the shot summary record from the hitting player (Swing_DLL.xex 0x88675840, 0x1d4 bytes).
 * The record is at ctx (+4) -> state (+0x44) + 0x110. Its kind hash (+0x5c) is picked from, in order: the
 * config flag (+0x30 -> +0x32a) with the player's two ids equal, the stats flag +0x575, and the shot kind
 * hashes 0x9ffd33de / 0xfb91f6da (else 0). The rest copies shot (+0x88) and stats (+0x74) fields; +0x6c is
 * forced to 1.0 when the stats flag +0x6f1 is set, and +0x70 is 1.0 / 0.0 / 0.5 by the signs of the stats
 * values +0x3dc and +0x3d4.
 * The 0.0 and 0.5 literals share one base in the original: 0.0 is addressed as lbl_8814B910 (0.5f) - 0x4d0,
 * which is g_ts4_event_value at 0x8814B440; the negative index reproduces that relocation. 1.0 is read once
 * into a local before the copies. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1dFsOut {
    char pad0[0x5c];
    u32 kind;
    float f60;
    u32 f64;
    float f68;
    float f6c;
    float f70;
    char pad74[8];
    float f7c;
    char pad80[8];
    u8 f88;
    u8 f89;
    u8 f8a;
    u8 f8b;
    u8 f8c;
    u8 f8d;
} Q5f1dFsOut;
typedef struct Q5f1dFsShot { char pad0[0x4c]; float f4c; char pad50[0x38]; u32 kind; u32 f8c; float f90; } Q5f1dFsShot;
typedef struct Q5f1dFsStats {
    char pad0[0x3d4];
    float f3d4;
    char pad3d8[4];
    float f3dc;
    char pad3e0[0x24];
    u8 f404;
    u8 f405;
    char pad406[0x544 - 0x406];
    float f544;
    char pad548[0x575 - 0x548];
    u8 f575;
    char pad576[0x5d9 - 0x576];
    u8 f5d9;
    char pad5da[0x6f0 - 0x5da];
    u8 f6f0;
    u8 f6f1;
} Q5f1dFsStats;
typedef struct Q5f1dFsA44 { char pad0[0x54]; int id; } Q5f1dFsA44;
typedef struct Q5f1dFsA { char pad0[0x44]; Q5f1dFsA44 *f44; } Q5f1dFsA;
typedef struct Q5f1dFsB { char pad0[0x28]; int id; } Q5f1dFsB;
typedef struct Q5f1dFsPlayer {
    char pad0[0x48];
    Q5f1dFsA *f48;
    Q5f1dFsB *f4c;
    char pad50[0x24];
    Q5f1dFsStats *stats;
    char pad78[0x10];
    Q5f1dFsShot *shot;
} Q5f1dFsPlayer;
typedef struct Q5f1dFsCfg { char pad0[0x32a]; u8 f32a; } Q5f1dFsCfg;
typedef struct Q5f1dFsD20 { char pad0[0x1a0]; float f1a0; } Q5f1dFsD20;
typedef struct Q5f1dFsD { char pad0[0x20]; Q5f1dFsD20 *f20; } Q5f1dFsD;
typedef struct Q5f1dFsCtx {
    char pad0[0x30];
    Q5f1dFsCfg *cfg;
    char pad34[0x10];
    char *state;
    char pad48[0x14];
    Q5f1dFsD *f5c;
} Q5f1dFsCtx;
typedef struct Q5f1dFsSelf { void *vt; Q5f1dFsCtx *ctx; } Q5f1dFsSelf;

extern float g_ts4_script_constants[];
extern float lbl_8814B910[];
void ts4_shot_fill_summary_88675840(Q5f1dFsSelf *self, Q5f1dFsPlayer *p)
{
    Q5f1dFsCtx *ctx = self->ctx;
    Q5f1dFsOut *out = (Q5f1dFsOut *)(ctx->state + 0x110);
    u32 kind = p->shot->kind;
    u8 is_a = kind == 0x9ffd33de;
    u8 is_b = kind == 0xfb91f6da;
    u8 hi, lo;
    float one;

    if (ctx->cfg->f32a && p->f48->f44->id == p->f4c->id) {
        out->kind = 0x2e20a34e;
    } else if (p->stats->f575) {
        out->kind = 0x7eb30f90;
    } else if (is_a) {
        out->kind = 0xe630e16b;
    } else if (is_b) {
        out->kind = 0x45fffb93;
    } else {
        out->kind = 0;
    }
    one = g_ts4_script_constants[0];
    out->f64 = p->shot->f8c;
    out->f60 = p->shot->f90;
    out->f8d = p->stats->f5d9;
    out->f68 = p->shot->f4c;
    out->f88 = p->stats->f405;
    out->f6c = p->stats->f544;
    out->f89 = p->stats->f404;
    out->f8b = p->stats->f6f0;
    out->f8c = p->stats->f6f1;
    if (out->f8c) {
        out->f6c = one;
    }
    hi = p->stats->f3dc > lbl_8814B910[-0x134];
    lo = p->stats->f3d4 > lbl_8814B910[-0x134];
    out->f70 = hi ? one : lo ? lbl_8814B910[-0x134] : lbl_8814B910[0];
    out->f7c = self->ctx->f5c->f20->f1a0;
}
