/* nmo5 2026-12-02: 8 -> 2 off (LTCG /Oc + pp1, also plain): stores in natural order f6c, f70, f74, fa8, fac, fb0 with f6c and f74 stored through a pointer to the field (lever N; 54 of 64 pointer masks give 2). Left: stw 0xa8 vs the on9c-loop subi r10 swapped. Tried on top: 6 loop forms (pointer walk, count-down, u32 index, one local), grouped q[] stores (size grows), adjacent-swap and sub-permutation orders x 8 masks (96), 150 random orders x 3 masks: none below 2. */
/* nearmiss: 8 off (best, perm_auto autobest order); same instructions, the li r11,0 / li r9,6 / li r8,1
 * schedule differs. Insensitive to: store order, chained stores, loop order/form, C vs C++, grouped sub-structs
 * {flags; u32 a,b,c} at +0x60/+0x9C. Blocker: list-scheduler order of the constant loads; revisit once a sister
 * reset of this record (same layout, +0x60/+0x9C flag groups) is matched and shows the source shape. */
/* Reset of an engine record holding flag tables (eng subsystem, Q5S round 3). */
#ifdef _MSC_VER
extern void *memset(void *dst, int c, unsigned int n);
#else
#include <string.h>
#endif

typedef struct Ts4SlotTable {
    char pad_0000[0x30];
    unsigned int words30[12];                    /* +0x30 cleared */
    unsigned char on60[12];                      /* +0x60 set to 1 */
    unsigned int f6c, f70, f74;                  /* +0x6C cleared */
    char pad_0078[0x24];
    unsigned short on9c[6];                      /* +0x9C set to 1 */
    unsigned int fa8, fac, fb0;                  /* +0xA8 cleared */
} Ts4SlotTable;

/* 0x88606D18: clear the +0x30 block and the counters, set the six halfword and twelve byte enables to 1. */
void ts4_slot_table_reset_88606D18(Ts4SlotTable *t)
{
    int i;
    memset(t->words30, 0, sizeof(t->words30));
    { unsigned int *p = &t->f6c; *p = 0; }
    t->f70 = 0;
    { unsigned int *p = &t->f74; *p = 0; }
    t->fa8 = 0;
    t->fac = 0;
    t->fb0 = 0;
    for (i = 0; 6 > i; i++)
        t->on9c[i] = 1;
    for (i = 0; i < 12; i++)
        t->on60[i] = 1;
}
