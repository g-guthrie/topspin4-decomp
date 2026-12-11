/* Player movement tracker: reset the per-slot tables (Swing_DLL.xex 0x88668DF8, 0xf0 bytes).
 * Zeroes the three words of every 0x10-byte record of the self-relative array at sub+0x3c and the +0x84 word
 * of the matching 0x134-byte record of the array at sub+0x5c, then, when the config flag is on, marks the
 * first two records (and their second flag when the mode is 1), and clears the count and the three words
 * at +0x360. Hands the object back in r3 (0x88668EE8 chains on it).
 * Match (F1 2026-12-10, LTCG /Oc, pool primer only). The dead `addi r11,r3,0x360` followed by three zero
 * stores is a 3-iteration loop over a member array that the compiler unrolled; a plain run of stores or an
 * inline helper on the sub-object leaves no addi here. The record flags go through an inline accessor that
 * re-reads obj->sub each time. */
typedef struct Q5f1RelHdr { int rel; unsigned int count; int pad8; int tail; } Q5f1RelHdr;
typedef struct Q5f1SlotRec { int w0, w4, w8; unsigned char on, alt; char pad[2]; } Q5f1SlotRec;    /* 0x10 */
typedef struct Q5f1WideRec { char pad[0x84]; int f84; char pad88[0x134 - 0x88]; } Q5f1WideRec;  /* 0x134 */
typedef struct Q5f1Sub { char pad[0x3c]; Q5f1RelHdr slots; char pad4c[0x10]; Q5f1RelHdr wide; } Q5f1Sub;
typedef struct Q5f1Cfg { char pad[8]; int mode; unsigned char on; } Q5f1Cfg;
typedef struct Q5f1Tail { int w[3]; int n; } Q5f1Tail;
typedef struct Q5f1Tracker {
    char pad[0x24];
    Q5f1Cfg *cfg;       /* +0x24 */
    Q5f1Sub *sub;       /* +0x28 */
    char pad2c[0x360 - 0x2c];
    Q5f1Tail tail;      /* +0x360 */
} Q5f1Tracker;

static __inline Q5f1SlotRec *q5f1_slots(Q5f1Tracker *o)
{
    Q5f1RelHdr *h = &o->sub->slots;
    return (Q5f1SlotRec *)((char *)h + h->rel);
}

Q5f1Tracker *ts4_move_tracker_reset_slots_88668DF8(Q5f1Tracker *o)
{
    Q5f1RelHdr *ha = &o->sub->slots;
    unsigned int n = ha->count;
    unsigned int i;
    ha->tail = 0;
    for (i = 0; i < n; i++) {
        Q5f1SlotRec *r = (Q5f1SlotRec *)((char *)ha + (i * 0x10 + ha->rel));
        Q5f1RelHdr *hb;
        r->w0 = 0; r->w4 = 0; r->w8 = 0;
        hb = &o->sub->wide;
        ((Q5f1WideRec *)((char *)hb + (hb->rel + i * 0x134)))->f84 = 0;
    }
    if (o->cfg->on) {
        q5f1_slots(o)[0].on = 1;
        q5f1_slots(o)[1].on = 1;
        if (o->cfg->mode == 1) {
            q5f1_slots(o)[0].alt = 1;
            q5f1_slots(o)[1].alt = 1;
        }
    }
    {
        int k;
        o->tail.n = 0;
        for (k = 0; k < 3; k++)
            o->tail.w[k] = 0;
    }
    return o;
}
