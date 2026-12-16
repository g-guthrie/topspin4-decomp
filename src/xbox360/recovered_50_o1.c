/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88C31FC4[];
extern char lbl_88D2ECB8[];
ts4_word fn_8832C330();
ts4_word fn_8857CDD0();
ts4_word fn_8857D5D8();
ts4_word fn_88580EB8();
ts4_word fn_8858D040();
ts4_word fn_8858DC80();
ts4_word fn_88888668();
#ifndef _MSC_VER
#define memcpy ts4_host_memcpy
#endif
void *memcpy(void *, const void *, unsigned int);
ts4_word ts4_call_seq_lbl_88D2ECB8_8857CD70();
ts4_word ts4_crt_get_errno_from_oserr_88567E68();
ts4_word ts4_get_u32_lbl_88D4E11C_88581A90();
ts4_word ts4_if_call_seq_fn_8856CD88_88567ED8();
ts4_word ts4_tailcall_fn_88582660_8857B840();

/* Swing_DLL.xex 0x8832CC58: loop_call_seq u8@0x230, memcpy, fn_8832C330 */
void fn_8832CC58(ts4_word a0, ts4_word a1)
{
    ts4_word lv2;
    ts4_word lv3;
    ts4_word p8;
    ts4_word p9;
    ts4_word loc50[32];

    *(volatile unsigned char *)((char *)(ts4_word)(a0) + 560) = (unsigned char)a1;
    lv3 = (ts4_word)0;
    lv2 = (ts4_word)(a0 + 28);
    do {
        loc50[0] = (ts4_word)lv3;
        if ((int)lv3 >= 0 && (int)lv3 < 4) {
            memcpy(loc50, (const void *)lv2, 124);
        }
        fn_8832C330((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0]);
        p8 = (ts4_word)(lv2 + 132);
        p9 = (ts4_word)(1 + lv3);
        lv3 = p9;
        lv2 = p8;
    } while ((int)p9 < 4);
    return;
}

/* Swing_DLL.xex 0x885651F8: if_call_seq ts4_get_u32_lbl_88D4E11C_88581A90, fn_88580EB8, ts4_if_call_seq_fn_8856CD88_88567ED8, ts4_tailcall_fn_88582660_8857B840, ts4_crt_get_errno_from_oserr_88567E68, u32@0x0 */
void fn_885651F8(ts4_word a0)
{
    int t2;
    int t4;
    int t3;

    if (a0) {
        t2 = fn_88580EB8((ts4_word)(ts4_get_u32_lbl_88D4E11C_88581A90()), (ts4_word)0, (ts4_word)a0);
        if ((int)t2 == 0) {
            t3 = ts4_if_call_seq_fn_8856CD88_88567ED8((ts4_word)t2);
            t4 = ts4_tailcall_fn_88582660_8857B840((ts4_word)t3);
            *(volatile ts4_word *)(0 + (char *)(ts4_word)(t3)) = (ts4_word)(ts4_crt_get_errno_from_oserr_88567E68((ts4_word)t4));
        }
    }
    return;
}

/* Swing_DLL.xex 0x8857DA00: if_call_seq lbl_88D2ECB8, u32@0x108, u32@0x100, u32@0x108, u32@0x104, u32@lbl_88C31FC4 */
void fn_8857DA00(ts4_word a0, int a1, ts4_word a2)
{
    ts4_word t121;
    ts4_word p10;
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t20;

    t1 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 264);
    if ((ts4_word)t1 < 1000) {
        t2 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 256);
        *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 264) = (ts4_word)(t1 + 1);
        if ((ts4_word)t2 == (ts4_word)((ts4_word)lbl_88D2ECB8 + 256)) {
            t5 = fn_88888668((ts4_word)4108, (ts4_word)(*(ts4_word *)lbl_88C31FC4));
            if (t5) {
                t6 = fn_8857CDD0((ts4_word)(t5 + 12), (ts4_word)4096, (ts4_word)4, (ts4_word)1);
                *(ts4_word *)((char *)(ts4_word)(t5) + 8) = (ts4_word)t6;
                t7 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 260);
                *(ts4_word *)((char *)(ts4_word)(t5) + 0) = (ts4_word)((ts4_word)lbl_88D2ECB8 + 256);
                *(ts4_word *)((char *)(ts4_word)(t5) + 4) = (ts4_word)t7;
                *(ts4_word *)((char *)(ts4_word)(t7) + 0) = (ts4_word)t5;
                *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 260) = (ts4_word)t5;
            }
            p10 = (ts4_word)t5;
        } else {
            t121 = (*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 260));
            p10 = (ts4_word)t121;
        }
        t12 = fn_8857D5D8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(p10) + 8)), (ts4_word)a1, (ts4_word)a2);
        if ((ts4_word)t12 == 0) {
            t15 = fn_88888668((ts4_word)4108, (ts4_word)(*(ts4_word *)lbl_88C31FC4));
            if ((int)t15 != 0) {
                t16 = fn_8857CDD0((ts4_word)(t15 + 12), (ts4_word)4096, (ts4_word)4, (ts4_word)1);
                *(ts4_word *)((char *)(ts4_word)(t15) + 8) = (ts4_word)t16;
                t17 = *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 260);
                *(ts4_word *)((char *)(ts4_word)(t15) + 0) = (ts4_word)((ts4_word)lbl_88D2ECB8 + 256);
                *(ts4_word *)((char *)(ts4_word)(t15) + 4) = (ts4_word)t17;
                *(ts4_word *)((char *)(ts4_word)(t17) + 0) = (ts4_word)t15;
                *(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_88D2ECB8) + 260) = (ts4_word)t15;
            }
            t20 = fn_8857D5D8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t15) + 8)), (ts4_word)a1, (ts4_word)a2);
            if ((ts4_word)t20 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t20) + 0) = (ts4_word)a0;
                ts4_call_seq_lbl_88D2ECB8_8857CD70((ts4_word)2);
            }
        } else {
            *(ts4_word *)((char *)(ts4_word)(t12) + 0) = (ts4_word)a0;
            ts4_call_seq_lbl_88D2ECB8_8857CD70((ts4_word)2);
        }
    }
    return;
}

/* Swing_DLL.xex 0x8858DA50: if_call_seq u32@0x450, u32@0x4320, u32@0x0, fn_8858DC80, fn_8858D040 */
void fn_8858DA50(int a0)
{
    int t4;

    t4 = fn_8858DC80((ts4_word)a0, (ts4_word)(((*(ts4_word *)(1104 + (char *)(ts4_word)(a0))) - (*(ts4_word *)((char *)(ts4_word)(a0) + 17184))) + (*(ts4_word *)(0 + (char *)(ts4_word)(a0)))), (ts4_word)((0) | 32768));
    if (0 < (int)t4) {
        fn_8858D040((ts4_word)a0, (ts4_word)t4);
    }
    return;
}
