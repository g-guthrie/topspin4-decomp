/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88039BC8[];
extern char lbl_88B3302C[];
extern char lbl_88C31510[];
void RtlEnterCriticalSection(void *);
void fn_88290718();
void fn_88290778();
ts4_word fn_88315F10();
ts4_word fn_88564400();
ts4_word fn_8856F698();
ts4_word ts4_get_u32_off0_88428980();
ts4_word ts4_get_u32_off4_88428AC0();
ts4_word ts4_if_call_seq_fn_8832BFC0_88318260();
ts4_word ts4_if_get_u8_offd_884263F0();

/* Swing_DLL.xex 0x882DDED8: loop_call_seq u32@0x0, fn_88290718 */
ts4_word fn_882DDED8(ts4_word context, ts4_word slot, ts4_word source, int dest, ts4_word count)
{
    ts4_word c1;
    ts4_word lv2;
    ts4_word p4;

    if ((ts4_word)count != 0) {
        lv2 = (ts4_word)dest;
        c1 = (ts4_word)count;
        do {
            *(ts4_word *)((char *)(ts4_word)(lv2) + 0) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)((source - dest)) + lv2)) != 0);
            p4 = (ts4_word)(lv2 + 4);
            lv2 = p4;
        } while (0 != --c1);
    }
    fn_88290718((ts4_word)context, (ts4_word)slot, (ts4_word)source, (ts4_word)count);
    return 0;
}

/* Swing_DLL.xex 0x882DE1F8: loop_call_seq u32@0x0, fn_88290778 */
ts4_word fn_882DE1F8(ts4_word context, ts4_word slot, ts4_word source, ts4_word dest, ts4_word count)
{
    ts4_word c1;
    ts4_word p4;
    ts4_word lv2;

    if ((ts4_word)count != 0) {
        lv2 = (ts4_word)dest;
        c1 = (ts4_word)count;
        do {
            *(ts4_word *)((char *)(ts4_word)(lv2) + 0) = (ts4_word)((*(ts4_word *)(lv2 + (char *)(ts4_word)((source - dest)))) != 0);
            p4 = (ts4_word)(lv2 + 4);
            lv2 = p4;
        } while (--c1 != 0);
    }
    fn_88290778((ts4_word)context, (ts4_word)slot, (ts4_word)source, (ts4_word)count);
    return 0;
}

/* Swing_DLL.xex 0x883EE528: if_call_seq u32@0x9c, ts4_if_call_seq_fn_8832BFC0_88318260, u32@0x8, u32@0x4, lbl_88039BC8, u32@0x0 */
ts4_word fn_883EE528(ts4_word a0)
{
    ts4_word t1;
    ts4_word t4;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 156);
    if ((ts4_word)t1 != 0) {
        ts4_if_call_seq_fn_8832BFC0_88318260((ts4_word)t1);
    }
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    *(ts4_word *)((char *)(ts4_word)(t4) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    *(ts4_word *)((char *)(ts4_word)(t6) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8));
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(a0 + 4);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(a0 + 4);
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    fn_88315F10((ts4_word)(*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_88B3302C)) + 4)), (ts4_word)a0, (ts4_word)(ts4_word)lbl_88039BC8, (ts4_word)110);
    return 0;
}

/* Swing_DLL.xex 0x88431B10: loop_call_seq ts4_get_u32_off4_88428AC0, ts4_if_get_u8_offd_884263F0, ts4_get_u32_off4_88428AC0, ts4_if_get_u8_offd_884263F0, ts4_get_u32_off0_88428980, ts4_get_u32_off0_88428980 */
ts4_word fn_88431B10(ts4_word a0, ts4_word a1)
{
    ts4_word c10;
    ts4_word lv11;
    ts4_word lv12;
    ts4_word p14;
    ts4_word p15;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    int t7;
    ts4_word t8;
    ts4_word t9;

    t1 = ts4_get_u32_off4_88428AC0((ts4_word)a0);
    t2 = ts4_if_get_u8_offd_884263F0((ts4_word)t1);
    t3 = ts4_get_u32_off4_88428AC0((ts4_word)a1);
    t4 = ts4_if_get_u8_offd_884263F0((ts4_word)t3);
    t5 = ts4_get_u32_off0_88428980((ts4_word)a0);
    t6 = ts4_get_u32_off0_88428980((ts4_word)a1);
    t7 = *(volatile ts4_word *)((char *)(ts4_word)(t5) + 4);
    t8 = *(volatile ts4_word *)((char *)(ts4_word)(t5) + 0);
    t9 = *(volatile ts4_word *)((char *)(ts4_word)(t6) + 0);
    if ((int)t7 > 0) {
        c10 = (ts4_word)t7;
        lv11 = (ts4_word)(t9 - t4);
        lv12 = (ts4_word)(t8 - t2);
        do {
            *(volatile ts4_word *)((char *)(ts4_word)((lv11 + t4)) + 0) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)((lv12 + t2)) + 0));
            p14 = (ts4_word)(lv11 + t4);
            p15 = (ts4_word)(lv12 + t2);
            lv11 = p14;
            lv12 = p15;
        } while (--c10 != 0);
    }
    return t6;
}

/* Swing_DLL.xex 0x8856F7D8: if_call_seq lbl_88C31510, fn_8856F698, fn_88564400, RtlEnterCriticalSection */
void fn_8856F7D8(ts4_word a0)
{
    ts4_word t1;
    int t2;

    t1 = *(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_88C31510);
    if ((ts4_word)t1 == 0) {
        t2 = fn_8856F698((ts4_word)a0);
        if ((int)t2 == 0) {
            fn_88564400((ts4_word)17);
        }
    }
    RtlEnterCriticalSection((void *)(*(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_88C31510)));
}
