/* Swing_DLL.xex 0x88887A00: device selector reset (called from ts4_device_selector_update_8888A1B8 when the
   storage device is gone, and from ts4_slot_table_reset_88867A40). Clears the selector's device id (+0x20) and
   the pad record's device (+0x1c), then clears every 0x48-byte slot of the pad record's self-relative slot
   table: tag from lbl_88D45B1C->0x27c, 0x40 data bytes zeroed (same loop as 0x88867A40).
   LTCG route: the original keeps r4 (pad index) live across ts4_pad_record_find_88614938. */
typedef unsigned int u32;
typedef struct Q5f2bSlot { u32 a; unsigned char d[0x40]; u32 tag; } Q5f2bSlot;              /* 0x48 */
typedef struct Q5f2bPadRec { int rel; int n; char pad08[0x14]; u32 device; } Q5f2bPadRec;
typedef struct Q5f2bEngine { char pad[0x234]; void *modules; char pad238[0x44]; u32 tag; } Q5f2bEngine;
typedef struct Q5f2bDevSel { char pad[0x1c]; u32 pad_index; u32 device_id; } Q5f2bDevSel;
extern Q5f2bEngine *lbl_88D45B1C;
extern Q5f2bPadRec *ts4_pad_record_find_88614938(void *modules, u32 pad_index);
extern void *ts4_memset(void *dst, int c, u32 n);
static Q5f2bSlot *q5f2b_slot_begin(Q5f2bPadRec *o)
{
    Q5f2bSlot *e = 0;
    if (o->rel != -1) e = (Q5f2bSlot *)((char *)o + o->rel);
    return e;
}
static Q5f2bSlot *q5f2b_slot_end(Q5f2bPadRec *o)
{
    Q5f2bSlot *e = 0;
    if (o->rel != -1) e = (Q5f2bSlot *)((char *)o + o->rel) + o->n;
    return e;
}
void ts4_device_selector_reset_88887A00(Q5f2bDevSel *s)
{
    s->device_id = 0;
    ts4_pad_record_find_88614938(lbl_88D45B1C->modules, s->pad_index)->device = 0;
    {
        u32 idx = s->pad_index;   /* read once: s then shares its register with `end` */
        void *m = lbl_88D45B1C->modules;
        Q5f2bSlot *end = q5f2b_slot_end(ts4_pad_record_find_88614938(m, idx));
        Q5f2bSlot *e;
        for (e = q5f2b_slot_begin(ts4_pad_record_find_88614938(m, idx)); end != e; e++) {
            e->tag = lbl_88D45B1C->tag;
            ts4_memset(e->d, 0, 0x40);
        }
    }
}
