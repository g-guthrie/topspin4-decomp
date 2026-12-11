/* 0x888DBFC0: world slot tables, clear from a count. The first `keep` tables of the global set
 * lbl_88D45CC0 get a soft reset (the five slot handles back to {0, 0xFFFFF, 0}, flags and counters
 * zeroed, slot words kept); the tables from `keep` up to the set's count get the full
 * ts4_slot_table_reset_8817BD20; then the set's dirty byte is cleared. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sWorldSlotsClear_Handle { u32 obj; u32 id; u32 x; } Q5sWorldSlotsClear_Handle;
typedef struct Q5sWorldSlotsClear_Slot {
    u32 f00[4];
    u32 a, b, c, d;                 /* +0x10 */
    u32 f20[3];
    Q5sWorldSlotsClear_Handle h;    /* +0x2c */
} Q5sWorldSlotsClear_Slot;          /* 0x38 */
typedef struct Q5sWorldSlotsClear_Table {
    u8 f0[7];
    u8 flag7;                       /* +0x07 */
    u32 f8;                         /* +0x08 */
    u32 fc;
    Q5sWorldSlotsClear_Slot slots[5];   /* +0x10 */
    u8 f128[0x150 - 0x128];
    u32 f150;
    u32 f154;
    u32 f158;
    u8 f15c[0x198 - 0x15c];
    u8 f198;                        /* +0x198 */
    u8 f199[3];
} Q5sWorldSlotsClear_Table;         /* 0x19C */
typedef struct Q5sWorldSlotsClear_Set {
    u32 f0;
    u32 count;                      /* +0x04 */
    u8 dirty;                       /* +0x08 */
    u8 f9[3];
    Q5sWorldSlotsClear_Table tables[4]; /* +0x0C */
} Q5sWorldSlotsClear_Set;

extern Q5sWorldSlotsClear_Set lbl_88D45CC0;
extern void ts4_slot_table_reset_8817BD20(Q5sWorldSlotsClear_Table *o);

static __inline void q5s_slots_clear_handle(Q5sWorldSlotsClear_Handle *h) { h->obj = 0; h->x = 0; h->id = 0xFFFFF; }
static __inline void q5s_slots_clear_soft(Q5sWorldSlotsClear_Table *o)
{
    int i;
    for (i = 0; i < 5; i++)
        q5s_slots_clear_handle(&o->slots[i].h);
    o->flag7 = 0;
    o->f150 = 0;
    o->f158 = 0;
    o->f8 = 0;
    o->f198 = 0;
}

/* Swing_DLL.xex 0x888DBFC0 */
void ts4_world_slot_tables_clear_from_888DBFC0(u32 keep)
{
    Q5sWorldSlotsClear_Set *s = &lbl_88D45CC0;
    u32 i;
    for (i = 0; i < keep; i++)
        q5s_slots_clear_soft(&s->tables[i]);
    for (i = keep; i < s->count; i++)
        ts4_slot_table_reset_8817BD20(&s->tables[i]);
    s->dirty = 0;
}
