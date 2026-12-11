/* Movement tracker: run the pending rebuild / clear / refresh requests (Swing_DLL.xex 0x88669040, 0x5c bytes).
 * Each request byte (+0x1c, +0x1d, +0x1e) equal to 1 is cleared and served: slot rebuild, record clear, or
 * the dirty flag at +0x37c. LTCG route: the callees are in the link, so the object stays in r3 and the zero
 * in r5 across the calls. */
typedef unsigned char u8;
typedef struct Q5f1cPending {
    char pad0[0x1c];
    u8 rebuild;
    u8 clear;
    u8 refresh;
    char pad1f[0x37c - 0x1f];
    u8 dirty;
} Q5f1cPending;
extern void ts4_move_tracker_reset_slots_88668DF8(Q5f1cPending *o);
extern void ts4_clear_records_88668D70(Q5f1cPending *o);

void ts4_move_pending_flush_88669040(Q5f1cPending *o)
{
    if (o->rebuild == 1) {
        o->rebuild = 0;
        ts4_move_tracker_reset_slots_88668DF8(o);
    }
    if (o->clear == 1) {
        o->clear = 0;
        ts4_clear_records_88668D70(o);
    }
    if (o->refresh == 1) {
        o->refresh = 0;
        o->dirty = 1;
    }
}
