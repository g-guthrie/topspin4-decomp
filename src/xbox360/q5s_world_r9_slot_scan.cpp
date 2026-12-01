/* 0x888DC088: for each child of the bound handle (count from the service, slot 7): a 0xC64ED0AF child
 * sets up slot group 0, a 0x026CFE33 child slot group 1, each with its 0x413DF12C bool; then the child
 * itself is forwarded to the per-child sequence. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldSlotScan_H;
struct Q5sWorldSlotScan_Svc {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6();
    virtual int Count(Q5sWorldSlotScan_H *h);     /* slot 7 (+0x1C) */
};

struct Q5sWorldSlotScan_H {
    Q5sWorldSlotScan_Svc *svc;
    u32 id;
    u32 serial;
    bool is_null() const { return svc == 0 || id == 0xFFFFF; }
};

struct Q5R5Slots {
    char pad0[0x1C];
    Q5sWorldSlotScan_H handle;   /* +0x1C */
    void setup(int alt, bool single);
    void scan();
};

extern "C" Q5sWorldSlotScan_H *ts4_handle_forward0_88610AC8(Q5sWorldSlotScan_H *out, Q5sWorldSlotScan_H *src);
extern "C" Q5sWorldSlotScan_H *ts4_handle_forward0_88610948(Q5sWorldSlotScan_H *out, Q5sWorldSlotScan_H *src);
extern "C" Q5sWorldSlotScan_H *ts4_handle_forward_88150770(Q5sWorldSlotScan_H *out, Q5sWorldSlotScan_H *src, u32 *key);
extern "C" u32 *ts4_handle_release_881506A0(u32 *out, Q5sWorldSlotScan_H *h);
extern "C" bool ts4_gp0_xdata_get_bool_88163C60(Q5sWorldSlotScan_H *h);
extern "C" void ts4_if_call_seq_ts4_handle_forward_88150770_888CEC78(Q5sWorldSlotScan_H h);

void Q5R5Slots::scan()
{
    int n = 0;
    u32 k1, k2, t1, t2;
    Q5sWorldSlotScan_H h = handle;
    if (!h.is_null())
        n = h.svc->Count(&h);
    Q5sWorldSlotScan_H src = handle;
    Q5sWorldSlotScan_H cur;
    ts4_handle_forward0_88610AC8(&cur, &src);
    if (n <= 0)
        return;
    int i = n;
    do {
        if (*ts4_handle_release_881506A0(&t1, &cur) == 0xC64ED0AF) {
            k1 = 0x413DF12C;
            Q5sWorldSlotScan_H tmp;
            Q5sWorldSlotScan_H a = *ts4_handle_forward_88150770(&tmp, &cur, &k1);
            setup(0, ts4_gp0_xdata_get_bool_88163C60(&a));
            ts4_if_call_seq_ts4_handle_forward_88150770_888CEC78(cur);
        } else {
            if (*ts4_handle_release_881506A0(&t2, &cur) == 0x026CFE33) {
                k2 = 0x413DF12C;
                Q5sWorldSlotScan_H tmp;
                Q5sWorldSlotScan_H a = *ts4_handle_forward_88150770(&tmp, &cur, &k2);
                setup(1, ts4_gp0_xdata_get_bool_88163C60(&a));
                ts4_if_call_seq_ts4_handle_forward_88150770_888CEC78(cur);
            }
        }
        Q5sWorldSlotScan_H nx;
        cur = *ts4_handle_forward0_88610948(&nx, &cur);
    } while (--i != 0);
}
