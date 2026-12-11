/* nmo4 2026-12-02: still 11 off (LTCG /Oc + pp1). Tried pointer-to-field stores (w6c, w70, w74, wb0) and memcpy of w6c (lever N/D), p[0..2] word pointer (26), mode loop as pointer walk / count-down / per-element pointer: all 11. */
/* nearmiss: 11 off (scheduling only: the six zero stores at +0x6C..+0xB0 interleave with the mode-loop setup li/addi in the target; tried field arrays, float fields, an inline 3-word clear helper, perm_auto 161 candidates best 10). Concrete blocker: no source form found for the scheduler order; needs a scheduling probe. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
extern void *memset(void *d, int c, unsigned int n);

typedef struct EngFlag4 { u8 on; u8 pad[3]; } EngFlag4;
typedef struct EngLatchSet {
    u8 pad_00[0x30];
    EngFlag4 held[12];   /* +0x30 */
    u8 enable[12];       /* +0x60 */
    u32 w6c, w70, w74;   /* +0x6C */
    u8 latch[12];        /* +0x78 */
    u8 pad_84[0x9c - 0x84];
    u16 mode[6];         /* +0x9C */
    u32 wa8, wac, wb0;   /* +0xA8 */
} EngLatchSet;

void ts4_latch_set_reset_886096C0(EngLatchSet *s)
{
    int i;
    for (i = 0; i < 12; ++i)
        if (s->latch[i])
            s->latch[i] = s->held[i].on == 0;
    memset(s->held, 0, sizeof(s->held));
    s->w6c = 0;
    s->w70 = 0;
    s->w74 = 0;
    s->wa8 = 0;
    s->wac = 0;
    s->wb0 = 0;
    for (i = 0; i < 6; ++i)
        s->mode[i] = 1;
    for (i = 0; i < 12; ++i)
        s->enable[i] = 1;
}
