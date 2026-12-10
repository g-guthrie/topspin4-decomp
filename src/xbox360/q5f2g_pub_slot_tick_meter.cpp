/* Swing_DLL.xex 0x88909360: tick a publisher slot's meter. With the slot's +3 flag set and *+0x3C clear, the
 * counter +0x4C is set from the source float (*+0x44): 41 - (int)((v - lbl_880D0938) * -73.33333), reported
 * with text lbl_880D9988, and the slot finishes. Otherwise it finishes when +0x20 is not 1, when it is held
 * (+0x2A set and +0x28 == 1) or when the counter reached 0x40; else, with the owner's +0x2B8 set, the counter
 * is incremented and reported. Finishing sets state +0x18 to 5, clears +0x34 and calls the slot report.
 * Route: LTCG /Oc (pool constant +0xA50).
 * Codegen note: the three finish conditions are one `||` test; an else-if chain gives one `li r29,1` each. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2gMeterOwner { char pad[0x2b8]; u8 b2b8; };
struct Q5f2gMeterSlot {
    u8 b0, b1, b2, b3; char p4[0xc]; u32 value; char p14[4]; u32 state; char p1c[4]; u8 b20; char p21[7];
    u8 b28, b29, b2a; char p2b[9]; u8 b34; char p35[7]; u8 *src_b; char p40[4]; float *level; char p48[4];
    int counter; char p50[8]; u32 h58; u32 h5c;
};
extern "C" {
extern const float lbl_880D0938;
extern const char lbl_880D9988[];
void fn_889074A8(Q5f2gMeterOwner *self, u32 handle, const char *text, u32 value, int n);
void ts4_slot_report_88908530(Q5f2gMeterOwner *o, Q5f2gMeterSlot *s);
void ts4_pub_slot_tick_meter_88909360(Q5f2gMeterOwner *self, Q5f2gMeterSlot *e);
}

static inline bool q5f2g_meter_slot_held(Q5f2gMeterSlot *e) { return e->b2a && e->b28 == 1; }

extern "C" void ts4_pub_slot_tick_meter_88909360(Q5f2gMeterOwner *self, Q5f2gMeterSlot *e)
{
    bool done = false;
    if (e->b3 && !*e->src_b) {
        e->counter = 0x29 - (int)((*e->level - lbl_880D0938) * -73.33332824707031f);
        fn_889074A8(self, e->h5c, lbl_880D9988, e->value, e->counter);
        done = true;
    } else if (e->b20 != 1 || q5f2g_meter_slot_held(e) || e->counter >= 0x40) {
        done = true;
    } else if (self->b2b8) {
        e->counter++;
        fn_889074A8(self, e->h5c, lbl_880D9988, e->value, e->counter);
    }
    if (done) {
        e->state = 5;
        e->b34 = 0;
        ts4_slot_report_88908530(self, e);
    }
}
