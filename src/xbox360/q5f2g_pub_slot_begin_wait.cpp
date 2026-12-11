/* Swing_DLL.xex 0x889085E8: start the wait state of a publisher slot. When the slot is active (+0, +1) and
 * its two source flags (*+0x38, *+0x3C) are not both set, and the owner is busy (+0x1D set, or +0x20 clear
 * with the session's +0x22 set), report the slot's two texts (lbl_880D98F0 for handle +0x5C, lbl_880D9908
 * for handle +0x58, value +0x10), then set counter +0x4C to -1, state +0x18 to 1 and latch *+0x3C at +0x54.
 * Codegen note: bool inlines. The "both flags" test is evaluated into a local before the active test, and
 * the combined test is `c = pending; if (c) c = busy;` (a plain `&&` drops the second clrlwi). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2gPubSession { char pad[0x22]; u8 b22; };
struct Q5f2gPubSlotOwner { char pad[0x1d]; u8 b1d; char p1e[2]; u8 b20; char p21[0x237]; Q5f2gPubSession *session; };
struct Q5f2gPubSlot {
    u8 b0, b1; char p2[0xe]; u32 value; char p14[4]; u32 state; char p1c[0x1c];
    u8 *src_a; u8 *src_b; char p40[0xc]; int counter; char p50[4]; u32 latched; u32 h58; u32 h5c;
};
extern "C" {
extern const char lbl_880D98F0[];
extern const char lbl_880D9908[];
void fn_88907570(Q5f2gPubSlotOwner *self, u32 handle, const char *text, u32 value);
void ts4_pub_slot_begin_wait_889085E8(Q5f2gPubSlotOwner *self, Q5f2gPubSlot *e);
}

static inline bool q5f2g_pub_slot_sources_set(Q5f2gPubSlot *e) { return *e->src_a && *e->src_b; }
static inline bool q5f2g_pub_slot_pending(Q5f2gPubSlot *e)
{
    bool r = q5f2g_pub_slot_sources_set(e);
    return e->b1 && e->b0 && !r;
}
static inline bool q5f2g_pub_owner_busy(Q5f2gPubSlotOwner *s) { return s->b1d || (!s->b20 && s->session->b22); }
static inline bool q5f2g_pub_slot_should_wait(Q5f2gPubSlotOwner *s, Q5f2gPubSlot *e)
{
    bool c = q5f2g_pub_slot_pending(e);
    if (c)
        c = q5f2g_pub_owner_busy(s);
    return c;
}

extern "C" void ts4_pub_slot_begin_wait_889085E8(Q5f2gPubSlotOwner *self, Q5f2gPubSlot *e)
{
    if (q5f2g_pub_slot_should_wait(self, e)) {
        fn_88907570(self, e->h5c, lbl_880D98F0, e->value);
        fn_88907570(self, e->h58, lbl_880D9908, e->value);
        e->counter = -1;
        e->state = 1;
        e->latched = *e->src_b;
    }
}
