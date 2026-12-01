/* q5s_cont r6: slot table reset (LTCG route, /Oc). */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Ts4SlotHandle { u32 obj; u32 id; u32 x; } Ts4SlotHandle;
static __inline void hnd_reset(Ts4SlotHandle *h) { h->obj = 0; h->x = 0; h->id = 0xFFFFF; }
typedef struct Ts4Slot38 {
    u32 f00[4];
    u32 a, b, c, d;     /* +0x10 */
    u32 f20[3];
    Ts4SlotHandle h;    /* +0x2c */
} Ts4Slot38;
typedef struct Ts4SlotTable {
    u8 f0[7];
    u8 flag7;           /* +0x07 */
    u32 f8;             /* +0x08 */
    u32 fc;
    Ts4Slot38 slots[5];      /* +0x10 */
    u8 f128[0x150 - 0x128];
    u32 f150;
    u32 f154;
    u32 f158;
    u8 f15c[0x198 - 0x15c];
    u8 f198;            /* +0x198 */
} Ts4SlotTable;
static __inline void slot_reset(Ts4Slot38 *s) { s->a = 0; s->b = 0; s->c = 0; s->d = 0; hnd_reset(&s->h); }
/* 0x8817BD20: reset the five slots (four words cleared, handle set to {0, 0xFFFFF, 0}), then the
 * owner's flag bytes +0x7 / +0x198 and words +0x8, +0x150, +0x158. */
void ts4_slot_table_reset_8817BD20(Ts4SlotTable *o)
{
    int i;
    for (i = 0; i < 5; i++)
        slot_reset(&o->slots[i]);
    o->flag7 = 0;
    o->f150 = 0;
    o->f158 = 0;
    o->f8 = 0;
    o->f198 = 0;
}
