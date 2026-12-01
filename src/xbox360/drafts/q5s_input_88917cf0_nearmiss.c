/* nearmiss: 53 off (/Oc); scheduler orders the g/in->slot prologue loads and the descriptor zero stores vs the tag reload differently; size 0x1e8 vs 0x1ec */
/* Input/UI: record a finished match result in the player's slot table and announce it
 * (Swing_DLL.xex 0x88917CF0). The game state keeps a self-relative array of 0xE0-byte slots at +0x130;
 * each slot's result block at +0xD0 holds two "best" counters, a result hash and a valid byte. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sMeResult { int best1; int best0; u32 tag; u8 valid; } Q5sMeResult;
typedef struct Q5sMeSlot { char pad[0xd0]; Q5sMeResult res; } Q5sMeSlot; /* 0xE0 */
typedef struct Q5sMeArr { int off; } Q5sMeArr;
static Q5sMeSlot *q5s_me_slot(Q5sMeArr *a, int i) { return (Q5sMeSlot *)((char *)a + a->off) + i; }
typedef struct Q5sMeGame {
    char pad[0x130];
    Q5sMeArr slots;     /* +0x130 self-relative Q5sMeSlot[] */
    char pad134[0x38a - 0x134];
    u8 b38a;            /* +0x38A */
    char pad38b[0x3d0 - 0x38b];
    int round;          /* +0x3D0 */
    char pad3d4[0x3e8 - 0x3d4];
    u8 busy0;           /* +0x3E8 */
    u8 busy1;           /* +0x3E9 */
} Q5sMeGame;
typedef struct Q5sMeFlags { char pad[0x74]; u8 b74; } Q5sMeFlags;
typedef struct Q5sMeStats { char pad[0x2d4]; int best; } Q5sMeStats;
typedef struct Q5sMeOwner {
    char pad[0x32];
    u8 b32;             /* +0x32 */
    char pad33[0x5];
    Q5sMeGame *game;    /* +0x38 */
    Q5sMeFlags *flags;  /* +0x3C */
    char pad40[0x10];
    Q5sMeStats *stats;  /* +0x50 */
    char pad54[0x78];
    u8 bcc;             /* +0xCC */
    u8 bcd;
    u8 unlimited;       /* +0xCE */
    char padcf[0x21];
    u8 done;            /* +0xF0 */
} Q5sMeOwner;
typedef struct Q5sMeInfo {
    char pad[0x42c];
    int slot;           /* +0x42C */
    int min0;           /* +0x430 */
    int min1;           /* +0x434 */
    int kind;           /* +0x438 */
    u8 flag;            /* +0x43C */
} Q5sMeInfo;
typedef struct Q5sMeOpts { char pad[0x38]; u8 mode; } Q5sMeOpts;
typedef struct Q5sMeKind { u32 a; u32 tag; } Q5sMeKind;
typedef struct Q5sMeDesc4 { u32 size; u32 hash; u32 value; u32 key; } Q5sMeDesc4;
typedef struct Q5sMeDesc5 { u32 size; u32 hash; u32 value; u32 key; u32 extra; } Q5sMeDesc5;

extern Q5sMeKind lbl_88C6B728[];
extern void *lbl_88D45B08;
void ts4_desc_emit_88172D50(void *self, Q5sMeDesc4 *d);
void ts4_desc_emit_88172DC8(void *self, Q5sMeDesc5 *d, u8 flag);

/* 0x88917CF0 (0x1EC) */
void ts4_match_result_record_88917CF0(Q5sMeOwner *o, Q5sMeInfo *in, Q5sMeOpts *opt)
{
    Q5sMeGame *g;
    Q5sMeResult *r;
    int v;
    if (o->done)
        return;
    g = o->game;
    o->bcc = 0;
    v = g->round + 1;
    r = &q5s_me_slot(&g->slots, in->slot)->res;
    if (v < in->min0)
        v = in->min0;
    r->best0 = v;
    v = o->game->round + 1;
    r->best1 = v < in->min1 ? in->min1 : v;
    r->tag = lbl_88C6B728[in->kind].tag;
    r->valid = 1;
    if (in->flag) {
        o->flags->b74 = 1;
        o->game->b38a = 1;
    }
    if (o->unlimited) {
        if (opt->mode == 1 && o->stats->best < 0x7fffffff)
            o->stats->best = 0x7fffffff;
    } else {
        v = in->min0 + 30;
        if (opt->mode == 1 && v > o->stats->best)
            o->stats->best = v;
    }
    o->b32 = 1;
    g = o->game;
    if (!g->busy0 && !g->busy1) {
        Q5sMeDesc4 d1;
        Q5sMeDesc5 d2;
        u32 key;
        d1.key = 0;
        d1.hash = 0;
        d1.size = 0;
        d1.value = 0;
        key = 0x9C1C9375u;
        if (r->tag == 0xC222A5E0u || r->tag == 0xA03CA0EDu)
            key = 0x0B5A6538u;
        d1.key = key;
        if (lbl_88D45B08)
            ts4_desc_emit_88172D50(lbl_88D45B08, &d1);
        d2.size = 0;
        d2.hash = 0;
        d2.value = 0;
        d2.key = 0x0B352785u;
        d2.extra = 0;
        if (lbl_88D45B08)
            ts4_desc_emit_88172DC8(lbl_88D45B08, &d2, 0);
    }
}
