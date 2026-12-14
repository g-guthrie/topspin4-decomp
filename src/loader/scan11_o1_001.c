/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Loader_DLL.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
#ifdef _MSC_VER
typedef char *ts4_va_list;
#define TS4_VA_START(ap, v) __va_start(&ap, v)
#else
#include <stdarg.h>
typedef va_list ts4_va_list;
#define TS4_VA_START(ap, v) va_start(ap, v)
#endif
#include "../xbox360/ts4_vector.h"
void __debugbreak(void);
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, __debugbreak)
#endif

extern char lbl_830009F8[];
extern char lbl_83002814[];
extern char lbl_83071C80[];
extern char lbl_83072E1C[];
extern char lbl_83072E20[];
extern char lbl_83072E24[];
extern char lbl_8307ABB0[];
extern char lbl_8307E200[];
extern char lbl_8307E210[];
extern char lbl_8307E220[];
extern char lbl_8307E230[];
extern char lbl_8307E2C0[];
extern char lbl_8307E2D0[];
extern char lbl_83086AC0[];
extern char lbl_8352CA10[];
extern char lbl_8352D220[];
extern char lbl_8352DA08[];
extern char lbl_8352DA0C[];
extern char lbl_8352DB6C[];
extern char lbl_8352DB70[];
extern char lbl_8353168C[];
extern char lbl_83543A38[];
extern char lbl_835446B8[];
extern char lbl_835446D8[];
ts4_word ts4l_if_get_u32_off4_830B9BE8();
ts4_word fn_830B9C30();
ts4_word fn_8310F2D0();
ts4_word fn_8311A5B0();
ts4_word fn_83120540();
ts4_word fn_83141428();
ts4_word fn_83146740();
ts4_word fn_83156600();
ts4_word fn_83161840();
ts4_word fn_83161D60();
ts4_word ts4l_loop_get_fn_83188640_83188B68();
ts4_word fn_8318B248();
float fn_8321C650();
ts4_word fn_833E2510();
ts4_word fn_833E25B8();
ts4_word fn_833E3A30();
ts4_word fn_833E4AF8();
ts4_word fn_833E5B90();
ts4_word fn_833E5C38();
ts4_word fn_833E7E48();
ts4_word fn_833E89B0();
ts4_word fn_833E9E70();
ts4_word fn_833F9020();
ts4_word fn_833FA880();
ts4_word fn_834005F8();
ts4_word fn_834039A8();
ts4_word fn_834040D8();
ts4_word fn_83404278();
ts4_word fn_83406190();
ts4_word fn_8340F088();
ts4_word fn_8340F0C0();
ts4_word fn_8342B350();
ts4_word fn_8346DE20();
ts4_word fn_8346F260();
ts4_word fn_83472F68();
ts4_word ts4_call_seq_RtlInitAnsiString_8340F288();
ts4_word ts4_get_u32_off3ea0_8316F8F0();
ts4_word ts4_if_call_seq_fn_833E8350_833E9F90();
ts4_word ts4_if_get_u32_off0_8311E1A0();
ts4_word ts4_loop_get_u16_off0_833E1C00();
ts4_word ts4_tailcall_fn_8340D710_83120518();
ts4_word ts4l_box_downsample_xrgb_8342B478();
ts4_word ts4l_box_downsample_xrgb_83473090();
ts4_word ts4l_call_handler_or_break_833E9D50();
ts4_word ts4l_call_worker_clamp_833E2760();
ts4_word ts4l_call_worker_clamp_833E5DE0();
ts4_word ts4l_if_call_seq_lbl_8353107C_83146818();
ts4_word ts4l_if_tail_fn_83413AE8_8340D830();
ts4_word ts4l_import_KeInsertQueueDpc_83517528();
ts4_word ts4l_import_RtlEnterCriticalSection_835173A8();
ts4_word ts4l_import_RtlInitAnsiString_835176D8();
ts4_word ts4l_import_XMsgStartIORequest_83516BB8();
ts4_word ts4l_import_XamGetSystemVersion_835169B8();
ts4_word ts4l_import_XamInputGetKeystrokeEx_83517168();
ts4_word ts4l_import_XexCheckExecutablePrivilege_83517768();
ts4_word ts4l_import__vsnprintf_83517638();
ts4_word ts4l_overlapped_status_8340D680();
ts4_word ts4l_pool_free_83188F68();
ts4_word ts4l_query_frequency_8340BD08();

/* Loader_DLL.xex 0x830BE448: if_call_seq u32@0x14, u32@0x4, u32@0x8, u32@0xc, u32@0x10, u32@0x0 */
ts4_word ts4l_if_call_seq_u32_off14_830BE448(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p5;
    ts4_word p9;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t7;
    ts4_word t11;

    *(ts4_word *)((char *)(ts4_word)(a3) + 20) = (ts4_word)a0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)128;
    *(ts4_word *)((char *)(ts4_word)(a3) + 12) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 16) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)0;
    fn_830B9C30((ts4_word)a3);
    t2 = *(ts4_word *)((char *)(ts4_word)(a3) + 12);
    t3 = *(ts4_word *)((char *)(ts4_word)(a3) + 16);
    p5 = (ts4_word)t2;
    if ((ts4_word)(t2 + 8) > (ts4_word)t3) {
        t4 = fn_830B9C30((ts4_word)a3);
        p5 = (ts4_word)t4;
    }
    *(ts4_word *)((char *)(ts4_word)(p5) + 4) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(p5) + 0) = (ts4_word)(a2 | a4);
    *(ts4_word *)((char *)(ts4_word)(a3) + 12) = (ts4_word)(p5 + 8);
    ts4l_if_get_u32_off4_830B9BE8((ts4_word)a3);
    t7 = *(ts4_word *)((char *)(ts4_word)(a3) + 0);
    if ((ts4_word)t7 == 0) {
        p9 = (ts4_word)0;
    } else {
        p9 = (ts4_word)((((((t7) >> 20) + 512) & 0x1000) + (t7 & 0x1fffffff)) - 1073741824);
    }
    t11 = ts4l_import_KeInsertQueueDpc_83517528((ts4_word)((((int)(*(ts4_word *)((char *)(ts4_word)(a0) + 11324)) * 108) + a0) + 11360), (ts4_word)p9, (ts4_word)0);
    return t11;
}

/* Loader_DLL.xex 0x8313C340: loop_call_seq fn_8310F2D0, ts4_loop_get_u16_off0_833E1C00, ts4_tailcall_fn_8340D710_83120518, lbl_83002814, fn_833E4AF8, u16@0x0 */
void ts4l_loop_call_seq_fn_8310F2D0_8313C340(ts4_word a0, ts4_word a1)
{
    ts4_word lv4;
    ts4_word lv6;
    ts4_word lv7;
    ts4_word lv8;
    ts4_word p10;
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word p17;
    ts4_word t2;
    ts4_word t3;
    ts4_word t5;

    fn_8310F2D0((ts4_word)a1);
    if ((ts4_word)a0 != 0) {
        t2 = ts4_loop_get_u16_off0_833E1C00((ts4_word)a0);
        t3 = ts4_tailcall_fn_8340D710_83120518((ts4_word)((t2 + 1) << 1));
        if ((int)t3 != 0) {
            lv4 = (ts4_word)a0;
            do {
                t5 = fn_833E4AF8((ts4_word)lv4, (ts4_word)(ts4_word)lbl_83002814);
                if ((int)t5 == 0) {
                    fn_83120540((ts4_word)t3);
                    return;
                }
                p13 = (ts4_word)0;
                if ((ts4_word)t5 != (ts4_word)lv4) {
                    lv6 = (ts4_word)(t3 + -2);
                    lv7 = (ts4_word)0;
                    lv8 = (ts4_word)lv4;
                    do {
                        *(unsigned short *)((char *)(ts4_word)((lv6 + 2)) + 0) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(lv8) + 0));
                        p10 = (ts4_word)(lv6 + 2);
                        p11 = (ts4_word)(lv7 + 1);
                        p12 = (ts4_word)(lv8 + 2);
                        lv6 = p10;
                        lv7 = p11;
                        lv8 = p12;
                    } while ((ts4_word)p12 != (ts4_word)t5);
                    p13 = (ts4_word)lv7;
                }
                *(unsigned short *)((char *)(ts4_word)((p13 << 1)) + t3) = (unsigned short)0;
                fn_8311A5B0((ts4_word)a1, (ts4_word)t3);
                p17 = (ts4_word)(t5 + 4);
                lv4 = p17;
            } while (1);
        }
    }
    return;
}

/* Loader_DLL.xex 0x831413A0: if_atomic interlocked_dec, u32@0x24, fn_83141428, fn_83141428, fn_83120540 */
ts4_word ts4l_if_atomic_interlocked_dec_831413A0(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 24)));
    if ((ts4_word)t1 == 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
        if ((int)(t2 & 0x4) == 0) {
            fn_83141428((ts4_word)a0);
            fn_83120540((ts4_word)a0);
        } else {
            fn_83141428((ts4_word)a0);
        }
    }
    return t1;
}

/* Loader_DLL.xex 0x83142038: if_call_seq u16@0x0, fn_83120540, u32@0x4 */
void ts4l_if_call_seq_u16_off0_83142038(ts4_word a0, ts4_word a1)
{
    ts4_word p4;

    p4 = (ts4_word)a1;
    if ((ts4_word)a1 != 0 && (ts4_word)(*(unsigned short *)((char *)(ts4_word)(a1) + 0)) == 0) {
        fn_83120540((ts4_word)a1);
        p4 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)p4;
    return;
}

/* Loader_DLL.xex 0x83144C50: if_atomic interlocked_dec, u32@0x8, u32@0x8, fn_83146740, ts4l_if_call_seq_lbl_8353107C_83146818 */
void ts4l_if_atomic_interlocked_dec_83144C50(ts4_word a0, ts4_word a1)
{
    int t1;
    ts4_word t3;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 24)));
    if ((int)t1 != 0) {
        return;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((ts4_word)t3 == 0) {
        return;
    }
    if ((int)(a1 & 0xff) != 0) {
        ts4l_if_call_seq_lbl_8353107C_83146818((ts4_word)t3);
        return;
    }
    fn_83146740((ts4_word)t3);
    return;
}


/* Loader_DLL.xex 0x8315FC70: if_call_seq u32@0x24, u32@0x4, fn_83161840, fn_83120540, u32@0x24, u32@0x2c */
void ts4l_if_call_seq_u32_off24_8315FC70(ts4_word a0)
{
    ts4_word t1;
    ts4_word t6;
    ts4_word t11;
    ts4_word t16;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
    if ((ts4_word)t1 != 0) {
        fn_83161840((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 4)));
        fn_83120540((ts4_word)t1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
    if ((ts4_word)t6 != 0) {
        fn_83161D60((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t6) + 4)));
        fn_83120540((ts4_word)t6);
        *(ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
    }
    t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    if ((ts4_word)t11 != 0) {
        fn_83161840((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t11) + 4)));
        fn_83120540((ts4_word)t11);
        *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
    }
    t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
    if ((ts4_word)t16 != 0) {
        fn_83161D60((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t16) + 4)));
        fn_83120540((ts4_word)t16);
        *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)0;
    }
    return;
}

/* Loader_DLL.xex 0x83162C90: if_get u32@0x4, fn_83120540 */
void ts4l_if_get_u32_off4_83162C90(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t1 == 0) {
        return;
    }
    fn_83120540((ts4_word)t1);
    return;
}

/* Loader_DLL.xex 0x83163808: if_get u32@0x0, u32@0x0, fn_83120540, u32@0x4, ts4_if_get_u32_off0_8311E1A0 */
void ts4l_if_get_u32_off0_83163808(ts4_word a0, ts4_word a1)
{
    int t2;

    if ((ts4_word)a0 == 0) {
        return;
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((int)t2 != 0) {
        ts4_if_get_u32_off0_8311E1A0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
        return;
    }
    fn_83120540((ts4_word)a1);
    return;
}


/* Loader_DLL.xex 0x8318B2C8: if_get fn_8318B248, u32@0x34, ts4l_loop_get_fn_83188640_83188B68, ts4l_pool_free_83188F68, u32@0x34, u32@0x80 */
ts4_word ts4l_if_get_fn_8318B248_8318B2C8(ts4_word a0)
{
    ts4_word p18;
    ts4_word t2;
    ts4_word t6;
    ts4_word t10;
    ts4_word t14;
    ts4_word t16;
    ts4_word t17;

    fn_8318B248((ts4_word)a0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    if ((ts4_word)t2 != 0) {
        ts4l_loop_get_fn_83188640_83188B68((ts4_word)t2);
        ts4l_pool_free_83188F68((ts4_word)t2);
        *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)0;
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 128);
    if ((ts4_word)t6 != 0) {
        ts4_get_u32_off3ea0_8316F8F0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 48)), (ts4_word)t6);
        *(ts4_word *)((char *)(ts4_word)(a0) + 128) = (ts4_word)0;
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 132);
    if ((ts4_word)t10 != 0) {
        ts4_get_u32_off3ea0_8316F8F0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 48)), (ts4_word)t10);
        *(ts4_word *)((char *)(ts4_word)(a0) + 132) = (ts4_word)0;
    }
    t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 120);
    if ((ts4_word)t14 != 0) {
        _InterlockedDecrement((volatile long *)(ts4_word)(t14));
        *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
    }
    t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 76);
    p18 = (ts4_word)t16;
    if ((ts4_word)t16 != 0) {
        t17 = ts4l_pool_free_83188F68((ts4_word)t16);
        *(ts4_word *)((char *)(ts4_word)(a0) + 76) = (ts4_word)0;
        p18 = (ts4_word)t17;
    }
    return p18;
}

/* Loader_DLL.xex 0x83354980: if_get u32@0x378, u32@0x370 */
void ts4l_if_get_u32_off378_83354980(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    if ((ts4_word)a1 == 0) {
        return;
    }
    if ((ts4_word)a0 == 0) {
        return;
    }
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 888);
    ((void (*)(ts4_word))(t1))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 880)));
    return;
}

/* Loader_DLL.xex 0x833DF630: if_call_seq ts4l_import_XMsgStartIORequest_83516BB8, ts4l_overlapped_status_8340D680 */
ts4_word ts4l_if_call_seq_ts4l_import_XMsgStartIORequest_83516BB8_833DF630(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p2;
    ts4_word p4;
    ts4_word p5;
    ts4_word p6;
    ts4_word p7;
    int t1;
    ts4_word t3;

    t1 = ts4l_import_XMsgStartIORequest_83516BB8((ts4_word)250, (ts4_word)a1, (ts4_word)a2, (ts4_word)(ts4_word)&a0, (ts4_word)4);
    if ((int)t1 >= 0) {
        p4 = (ts4_word)t1;
        if ((ts4_word)a2 == 0) {
            t3 = ts4l_overlapped_status_8340D680((ts4_word)0);
            p4 = (ts4_word)t3;
        }
        if ((int)p4 >= 0) {
            p6 = (ts4_word)0;
        } else {
            p5 = (ts4_word)(p4 & 0xffff);
            if ((int)(p4 & 0x1fff0000) != (int)(458752)) {
                p5 = (ts4_word)1627;
            }
            p6 = (ts4_word)p5;
        }
        p7 = (ts4_word)p6;
    } else {
        p2 = (ts4_word)(t1 & 0xffff);
        if ((int)(t1 & 0x1fff0000) != (int)(458752)) {
            p2 = (ts4_word)1627;
        }
        p7 = (ts4_word)p2;
    }
    return p7;
}

/* Loader_DLL.xex 0x833DF6B0: if_fn  */
ts4_word ts4l_if_fn_833DF6B0(int a0)
{
    if ((int)a0 != 0) {
        return (((a0 + -2) == 0) ? ((546045952) | 32769) : 0);
    }
    return ((546045952) | 32770);
}

/* Loader_DLL.xex 0x833DF6E0: call_seq ts4l_import_XamGetSystemVersion_835169B8 */
ts4_word ts4l_call_seq_ts4l_import_XamGetSystemVersion_835169B8_833DF6E0(void)
{
    ts4_word t1;

    t1 = ts4l_import_XamGetSystemVersion_835169B8();
    return ((ts4_word)(t1 & 0xffff00) < (ts4_word)((524288) | 41216));
}

/* Loader_DLL.xex 0x833E1A10: call_seq fn_833E5B90 */
ts4_word ts4l_call_seq_fn_833E5B90_833E1A10(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a3);
    t1 = fn_833E5B90((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E1A50: call_seq fn_833E5C38 */
ts4_word ts4l_call_seq_fn_833E5C38_833E1A50(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a4);
    t1 = fn_833E5C38((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E1A90: call_seq ts4l_call_worker_clamp_833E5DE0 */
ts4_word ts4l_call_seq_ts4l_call_worker_clamp_833E5DE0_833E1A90(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a3);
    t1 = ts4l_call_worker_clamp_833E5DE0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E1DE8: call_seq fn_833E2510 */
ts4_word ts4l_call_seq_fn_833E2510_833E1DE8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a3);
    t1 = fn_833E2510((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E1E70: call_seq fn_833E25B8 */
ts4_word ts4l_call_seq_fn_833E25B8_833E1E70(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a4);
    t1 = fn_833E25B8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E1EF8: call_seq ts4l_call_worker_clamp_833E2760 */
ts4_word ts4l_call_seq_ts4l_call_worker_clamp_833E2760_833E1EF8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a3);
    t1 = ts4l_call_worker_clamp_833E2760((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x833E7FB0: if_call_seq fn_833E7E48, u32@0x0, ts4_if_call_seq_fn_833E8350_833E9F90, u32@0x0, ts4_if_call_seq_fn_833E8350_833E9F90, u32@0x0 */
ts4_word ts4l_if_call_seq_fn_833E7E48_833E7FB0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p4;
    ts4_word p7;
    ts4_word t5;
    ts4_word t1;
    ts4_word t2;

    if ((ts4_word)a0 == 0) {
        t5 = ts4_if_call_seq_fn_833E8350_833E9F90();
        *(ts4_word *)((char *)(ts4_word)(t5) + 0) = (ts4_word)22;
        ts4l_call_handler_or_break_833E9D50();
        p7 = (ts4_word)22;
    } else {
        t1 = fn_833E7E48((ts4_word)a1, (ts4_word)a2, (ts4_word)128);
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)t1;
        if ((ts4_word)t1 != 0) {
            p4 = (ts4_word)0;
        } else {
            t2 = ts4_if_call_seq_fn_833E8350_833E9F90();
            p4 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 0));
        }
        p7 = (ts4_word)p4;
    }
    return p7;
}

/* Loader_DLL.xex 0x833E9D30: if_get u32@lbl_83543A38 */
ts4_word ts4l_if_get_u32_lbl_83543A38_833E9D30(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)lbl_83543A38;
    if ((ts4_word)t1 != 0) {
        return ((ts4_word (*)(ts4_word))(t1))((ts4_word)a0);
    }
    __debugbreak();
    return a0;
}

/* Loader_DLL.xex 0x833E9E50: if_get u32@lbl_83543A38 */
ts4_word ts4l_if_get_u32_lbl_83543A38_833E9E50(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)lbl_83543A38;
    if ((ts4_word)t1 != 0) {
        return ((ts4_word (*)(ts4_word))(t1))((ts4_word)a0);
    }
    __debugbreak();
    return a0;
}

/* Loader_DLL.xex 0x833EB3F8: if_tailcall fn_833FA880 */
void ts4l_if_tailcall_fn_833FA880_833EB3F8(int a0, ts4_word a1)
{
    if ((int)a0 == -1) {
        return;
    }
    fn_833FA880((ts4_word)a0, (ts4_word)a1);
    return;
}

/* Loader_DLL.xex 0x833EC7B0: if_tailcall fn_833FA880 */
void ts4l_if_tailcall_fn_833FA880_833EC7B0(int a0, ts4_word a1)
{
    if ((int)a0 == -1) {
        return;
    }
    fn_833FA880((ts4_word)a0, (ts4_word)a1);
    return;
}

/* Loader_DLL.xex 0x833F1A68: if_tailcall fn_833E9E70 */
void ts4l_if_tailcall_fn_833E9E70_833F1A68(int a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    if ((int)a0 == 0) {
        return;
    }
    fn_833E9E70((ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    return;
}

/* Loader_DLL.xex 0x833F9160: if_call_seq lbl_8352CA10, fn_833F9020, fn_833E89B0, ts4l_import_RtlEnterCriticalSection_835173A8 */
ts4_word ts4l_if_call_seq_lbl_8352CA10_833F9160(ts4_word a0)
{
    ts4_word t1;
    int t2;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_8352CA10);
    if ((ts4_word)t1 == 0) {
        t2 = fn_833F9020((ts4_word)a0);
        if ((int)t2 == 0) {
            fn_833E89B0((ts4_word)17);
        }
    }
    t7 = ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)(*(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_8352CA10)));
    return t7;
}



/* Loader_DLL.xex 0x83401118: if_call_seq u8@0x4, lbl_835446B8, fn_834005F8, u32@0x0, u32@0x8, lbl_83071C80 */
void ts4l_if_call_seq_u8_off4_83401118(ts4_word a0, ts4_word a1)
{
    ts4_word p3;
    ts4_word t1;
    ts4_word t2;

    if ((ts4_word)a1 != 0) {
        t1 = fn_834005F8((ts4_word)(ts4_word)lbl_835446B8, (ts4_word)16, (ts4_word)0);
        if ((ts4_word)t1 != 0) {
            t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
            *(ts4_word *)((char *)(ts4_word)(t1) + 8) = (ts4_word)a1;
            *(ts4_word *)((char *)(ts4_word)(t1) + 12) = (ts4_word)-1;
            *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(ts4_word)lbl_83071C80;
            *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)t2;
            p3 = (ts4_word)t1;
        } else {
            p3 = (ts4_word)0;
        }
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)p3;
        if ((ts4_word)p3 == 0) {
            *(unsigned char *)((char *)(ts4_word)(a0) + 4) = (unsigned char)3;
        }
    } else {
        *(unsigned char *)((char *)(ts4_word)(a0) + 4) = (unsigned char)3;
    }
    return;
}

/* Loader_DLL.xex 0x834047F0: if_call_seq u32@lbl_835446D8, u8@0x0, u8@0x0, fn_83404278, u8@0x0, u32@lbl_835446D8 */
ts4_word ts4l_if_call_seq_u32_lbl_835446D8_834047F0(ts4_word a0)
{
    ts4_word t1;
    unsigned char t2;
    unsigned char t5;

    t1 = *(ts4_word *)lbl_835446D8;
    t2 = *(unsigned char *)((char *)(ts4_word)(t1) + 0);
    if ((ts4_word)t2 == 63) {
        t5 = *(unsigned char *)((char *)(ts4_word)((t1 + 1)) + 0);
        if ((ts4_word)t5 == 36) {
            fn_834040D8((ts4_word)a0, (ts4_word)1);
        } else {
            *(ts4_word *)lbl_835446D8 = (ts4_word)(t1 + 1);
            fn_834039A8((ts4_word)a0, (ts4_word)0, (ts4_word)0);
        }
    } else {
        fn_83404278((ts4_word)a0, (ts4_word)1, (ts4_word)0);
    }
    return a0;
}

/* Loader_DLL.xex 0x8340B1F0: if_call_seq ts4l_import_XamInputGetKeystrokeEx_83517168 */
ts4_word ts4l_if_call_seq_ts4l_import_XamInputGetKeystrokeEx_83517168_8340B1F0(ts4_word a0, ts4_word a1)
{
    ts4_word p1;
    ts4_word t2;

    p1 = (ts4_word)a1;
    if ((ts4_word)a0 == 255) {
        a0 = (ts4_word)0;
        p1 = (ts4_word)(a1 | 1073741824);
    }
    t2 = ts4l_import_XamInputGetKeystrokeEx_83517168((ts4_word)(ts4_word)&a0, (ts4_word)p1);
    return t2;
}

/* Loader_DLL.xex 0x8340B3C8: if_call_seq ts4l_import_XMsgStartIORequest_83516BB8, fn_8340F0C0, ts4l_import_XexCheckExecutablePrivilege_83517768, ts4l_import_XMsgStartIORequest_83516BB8, fn_8340F0C0 */
ts4_word ts4l_if_call_seq_ts4l_import_XMsgStartIORequest_83516BB8_8340B3C8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word p3;
    ts4_word p4;
    ts4_word p8;
    ts4_word p9;
    ts4_word p10;
    ts4_word p11;
    ts4_word loc50[8];
    ts4_word t5;
    int t6;
    ts4_word t7;
    int t1;
    ts4_word t2;

    loc50[0] = (ts4_word)a0;
    loc50[4] = (ts4_word)a1;
    loc50[5] = (ts4_word)a2;
    loc50[6] = (ts4_word)a3;
    *(ts4_u64 *)((char *)loc50 + 8) = (ts4_u64)0;
    if ((ts4_word)(a1 & 0xf0000000) == (ts4_word)(1073741824)) {
        t5 = ts4l_import_XexCheckExecutablePrivilege_83517768((ts4_word)36);
        if ((ts4_word)t5 == 0) {
            p10 = (ts4_word)5;
        } else {
            t6 = ts4l_import_XMsgStartIORequest_83516BB8((ts4_word)251, (ts4_word)((720896) | 7), (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)32);
            if ((int)t6 < 0) {
                p9 = (ts4_word)1627;
            } else {
                if ((ts4_word)a4 == 0) {
                    t7 = fn_8340F0C0((ts4_word)t6);
                    p8 = (ts4_word)((t7 != 0) ? 1627 : 0);
                } else {
                    p8 = (ts4_word)997;
                }
                p9 = (ts4_word)p8;
            }
            p10 = (ts4_word)p9;
        }
        p11 = (ts4_word)p10;
    } else {
        t1 = ts4l_import_XMsgStartIORequest_83516BB8((ts4_word)251, (ts4_word)((720896) | 7), (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)32);
        if ((int)t1 < 0) {
            p4 = (ts4_word)1627;
        } else {
            if ((ts4_word)a4 == 0) {
                t2 = fn_8340F0C0((ts4_word)t1);
                p3 = (ts4_word)((t2 != 0) ? 1627 : 0);
            } else {
                p3 = (ts4_word)997;
            }
            p4 = (ts4_word)p3;
        }
        p11 = (ts4_word)p4;
    }
    return p11;
}

/* Loader_DLL.xex 0x8340D878: call_seq ts4l_import__vsnprintf_83517638, ts4_call_seq_RtlInitAnsiString_8340F288 */
ts4_word ts4l_call_seq_ts4l_import_vsnprintf_83517638_8340D878(ts4_word a0, ...)
{
    ts4_va_list ap;
    ts4_word loc60[68];
    ts4_word t1;

    TS4_VA_START(ap, a0);
    t1 = ts4l_import__vsnprintf_83517638((ts4_word)(ts4_word)&loc60[0], (ts4_word)260, (ts4_word)a0, (ts4_word)(ts4_word)ap);
    *(unsigned char *)((char *)loc60 + 259) = (unsigned char)0;
    ts4_call_seq_RtlInitAnsiString_8340F288((ts4_word)(ts4_word)&loc60[0]);
    return t1;
}

/* Loader_DLL.xex 0x8340F1D8: if_get ts4l_import_RtlInitAnsiString_835176D8, u32@lbl_8352D220, u32@0x2c, vcall, fn_8340F088, u32@0x0 */
ts4_word ts4l_if_get_ts4l_import_RtlInitAnsiString_835176D8_8340F1D8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p9;
    ts4_word loc50[2];
    ts4_word loc58[3];
    ts4_word loc70[16];
    int t4;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;

    (void)a1;
    ts4l_import_RtlInitAnsiString_835176D8((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0);
    loc58[0] = (ts4_word)-3;
    loc58[2] = (ts4_word)64;
    loc58[1] = (ts4_word)(ts4_word)&loc50[0];
    t4 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_8352D220)) + 44))))((ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&loc70[0]);
    if ((int)t4 >= 0) {
        t6 = loc70[12];
        t7 = loc70[10];
        t8 = loc70[11];
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t6;
        *(ts4_u64 *)((char *)(ts4_word)(a2) + 4) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 0);
        *(ts4_u64 *)((char *)(ts4_word)(a2) + 12) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 8);
        *(ts4_u64 *)((char *)(ts4_word)(a2) + 20) = (ts4_u64)*(ts4_u64 *)((char *)loc70 + 16);
        *(ts4_word *)((char *)(ts4_word)(a2) + 28) = (ts4_word)t7;
        *(ts4_word *)((char *)(ts4_word)(a2) + 32) = (ts4_word)t8;
        p9 = (ts4_word)1;
    } else {
        fn_8340F088((ts4_word)t4);
        p9 = (ts4_word)0;
    }
    return p9;
}

/* Loader_DLL.xex 0x83413880: if_get u32@lbl_8352D220, u32@0x20, vcall, u64@0x0, fn_8340F088 */
ts4_word ts4l_if_get_u32_lbl_8352D220_83413880(ts4_word a0, ts4_word a1)
{
    ts4_word p5;
    ts4_word loc60[16];
    ts4_word loc50[4];
    int t3;

    t3 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_8352D220)) + 32))))((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc60[0], (ts4_word)56, (ts4_word)34);
    if ((int)t3 < 0) {
        fn_8340F088((ts4_word)t3);
        p5 = (ts4_word)0;
    } else {
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)*(ts4_u64 *)((char *)loc60 + 40);
        p5 = (ts4_word)1;
    }
    return p5;
}

/* Loader_DLL.xex 0x8341BA98: if_get  */
float ts4l_if_get_8341BA98(ts4_word a0, ts4_word a1)
{
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;

    if ((ts4_word)a1 != 1) {
        if ((ts4_word)a1 != 2) {
            if ((ts4_word)a1 != 4) {
                if ((ts4_word)a1 != 8) {
                    if ((ts4_word)a1 != 16) {
                        return (*(float *)lbl_830009F8);
                    }
                    t5 = *(float *)((char *)(ts4_word)(a0) + 4);
                    t6 = *(float *)((char *)(ts4_word)(a0) + 8);
                    t7 = *(float *)((char *)(ts4_word)(a0) + 0);
                    t8 = *(float *)lbl_83072E24;
                    t9 = *(float *)lbl_83072E20;
                    return ((t7 * (*(float *)lbl_83072E1C)) + ((t6 * t9) + (t5 * t8)));
                }
                return (*(float *)((char *)(ts4_word)(a0) + 12));
            }
            return (*(float *)((char *)(ts4_word)(a0) + 4));
        }
        return (*(float *)((char *)(ts4_word)(a0) + 8));
    }
    return (*(float *)((char *)(ts4_word)(a0) + 0));
}

/* Loader_DLL.xex 0x8341C058: fn  */
__vector4 ts4l_fn_8341C058(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;

    vv1 = __vpermwi(vp1, 99);
    vv2 = __vpermwi(vp2, 135);
    vv3 = __vpermwi(vp2, 99);
    vv4 = __vpermwi(vp1, 135);
    vv5 = __vmulfp(vv1, vv2);
    vv6 = __vnmsubfp(vv4, vv3, vv5);
    return vv6;
}

/* Loader_DLL.xex 0x8342B558: call_seq fn_8342B350, ts4l_box_downsample_xrgb_8342B478, u32@lbl_8352DA08, u32@lbl_8352DA0C, fn_8342B350 */
ts4_word ts4l_call_seq_fn_8342B350_8342B558(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    *(ts4_word *)lbl_8352DA08 = (ts4_word)(ts4_word)fn_8342B350;
    *(ts4_word *)lbl_8352DA0C = (ts4_word)(ts4_word)ts4l_box_downsample_xrgb_8342B478;
    t1 = fn_8342B350((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    return t1;
}

/* Loader_DLL.xex 0x8342B5A0: call_seq fn_8342B350, ts4l_box_downsample_xrgb_8342B478, u32@lbl_8352DA08, u32@lbl_8352DA0C, ts4l_box_downsample_xrgb_8342B478 */
ts4_word ts4l_call_seq_fn_8342B350_8342B5A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    *(ts4_word *)lbl_8352DA08 = (ts4_word)(ts4_word)fn_8342B350;
    *(ts4_word *)lbl_8352DA0C = (ts4_word)(ts4_word)ts4l_box_downsample_xrgb_8342B478;
    t1 = ts4l_box_downsample_xrgb_8342B478((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    return t1;
}


/* Loader_DLL.xex 0x83452898: call_seq u32@0x44, u32@0x3c, u32@0x24, u32@0x34, u16@-0x2, u32@0x3c */
void ts4l_call_seq_u32_off44_83452898(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 36)) << 1);
    *(unsigned short *)((char *)(ts4_word)(((t1 << 1) + t2)) + -2) = (unsigned short)0;
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
    fn_833E3A30((ts4_word)t4, (ts4_word)0, (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 68)) + -1) << 1));
    t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 124);
    *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)(*(unsigned short *)((char *)(ts4_word)(((int)t7 * 12)) + ((ts4_word)lbl_8307ABB0 + 2)));
    *(ts4_word *)((char *)(ts4_word)(a0) + 132) = (ts4_word)(*(unsigned short *)((char *)(ts4_word)(((int)t7 * 12)) + (ts4_word)lbl_8307ABB0));
    *(ts4_word *)((char *)(ts4_word)(a0) + 136) = (ts4_word)(*(unsigned short *)((char *)(ts4_word)(((int)t7 * 12)) + ((ts4_word)lbl_8307ABB0 + 4)));
    *(ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)(*(unsigned short *)((char *)(ts4_word)(((int)t7 * 12)) + ((ts4_word)lbl_8307ABB0 + 6)));
    *(ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    return;
}

/* Loader_DLL.xex 0x8346D5E0: fn  */
void ts4l_fn_8346D5E0(ts4_word a0, ts4_word a1)
{
    __vector4 vv1;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a0)) = vv1;
    return;
}

/* Loader_DLL.xex 0x8346D5F0: fn  */
__vector4 ts4l_fn_8346D5F0(ts4_word a0)
{
    __vector4 vv1;

    vv1 = __lvlx((void *)(a0), 0);
    return vv1;
}

/* Loader_DLL.xex 0x8346D5F8: fn  */
__vector4 ts4l_fn_8346D5F8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv1;
    ts4_word locm10[4];

    locm10[0] = (ts4_word)a0;
    locm10[1] = (ts4_word)a1;
    locm10[2] = (ts4_word)a2;
    locm10[3] = (ts4_word)a3;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    return vv1;
}

/* Loader_DLL.xex 0x8346D618: set  */
__vector4 ts4l_set_8346D618(float f1, ts4_word a1, __vector4 vp1)
{
    __vector4 vv1;
    ts4_word locm10[4];

    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vp1;
    *(float *)((char *)(ts4_word)((a1 << 2)) + (ts4_word)&locm10[0]) = f1;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    return vv1;
}

/* Loader_DLL.xex 0x8346D668: fn  */
__vector4 ts4l_fn_8346D668(__vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;

    vv1 = __vperm(vp1, vp2, vp3);
    return vv1;
}

/* Loader_DLL.xex 0x8346D670: fn  */
__vector4 ts4l_fn_8346D670(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vcmpeqfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x8346D678: fn  */
__vector4 ts4l_fn_8346D678(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vminfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x8346D680: fn  */
__vector4 ts4l_fn_8346D680(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmaxfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x8346D688: fn  */
__vector4 ts4l_fn_8346D688(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;

    vv1 = __vspltisw(0);
    vv2 = __vmaxfp(vv1, vp1);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __vspltw(vv3, 3);
    vv5 = __vminfp(vv4, vv2);
    return vv5;
}

/* Loader_DLL.xex 0x8346D6D0: fn  */
void ts4l_fn_8346D6D0(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __vmulfp(vv1, vp1);
    *(__vector4 *)((ts4_word)(a0)) = vv2;
    return;
}

/* Loader_DLL.xex 0x8346D6E0: fn  */
__vector4 ts4l_fn_8346D6E0(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vminfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x8346D6E8: fn  */
__vector4 ts4l_fn_8346D6E8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmaxfp(vp1, vp2);
    return vv1;
}


/* Loader_DLL.xex 0x8346E180: addr lbl_8307E230, lbl_8307E220, lbl_8307E210 */
void ts4l_addr_lbl_8307E230_8346E180(ts4_word a0, ts4_word a1, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    ts4_word locm10[1];

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __vspltisw(0);
    locm10[0] = (ts4_word)0;
    vv3 = __lvlx((void *)((ts4_word)&locm10[0]), 0);
    vv4 = __vrlimi(vv1, vv3, 4, 3);
    vv5 = __vperm(vv4, vv4, vp1);
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E230));
    vv7 = __vupkd3d(vv2, 0);
    vv8 = __vcfux(vv5, 0);
    vv9 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E220));
    vv10 = __vmulfp(vv8, vv6);
    vv11 = __vperm(vv10, vv7, vv9);
    *(__vector4 *)((ts4_word)(a1)) = vv11;
    vv12 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E210));
    vv13 = __vperm(vv10, vv7, vv12);
    *(__vector4 *)((ts4_word)(a1 + 16)) = vv13;
    return;
}

/* Loader_DLL.xex 0x8346E358: loop_call_seq fn_8346DE20 */
ts4_word ts4l_loop_call_seq_fn_8346DE20_8346E358(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    __vector4 vv5;
    ts4_word c2;
    ts4_word lv3;
    ts4_word p6;
    ts4_word t1;

    t1 = fn_8346DE20((ts4_word)a0, (ts4_word)a1);
    c2 = (ts4_word)16;
    lv3 = (ts4_word)a1;
    do {
        vv4 = *(__vector4 *)((ts4_word)(lv3));
        vv5 = __vspltw(vv4, 3);
        *(__vector4 *)((ts4_word)(lv3)) = vv5;
        p6 = (ts4_word)(lv3 + 16);
        lv3 = p6;
    } while (--c2 != 0);
    return t1;
}

/* Loader_DLL.xex 0x8346E3D0: addr lbl_8307E2C0, lbl_8307E230, lbl_8307E220, lbl_8307E210 */
void ts4l_addr_lbl_8307E2C0_8346E3D0(ts4_word a0, ts4_word a1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv14;
    ts4_word locm10[1];

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __vspltisw(0);
    locm10[0] = (ts4_word)0;
    vv3 = __lvlx((void *)((ts4_word)&locm10[0]), 0);
    vv4 = __vrlimi(vv1, vv3, 4, 3);
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E2C0));
    vv6 = __vupkd3d(vv2, 0);
    vv7 = __vperm(vv4, vv4, vv5);
    vv8 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E230));
    vv9 = __vcfux(vv7, 0);
    vv10 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E220));
    vv11 = __vmulfp(vv9, vv8);
    vv12 = __vperm(vv11, vv6, vv10);
    *(__vector4 *)((ts4_word)(a1)) = vv12;
    vv13 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E210));
    vv14 = __vperm(vv11, vv6, vv13);
    *(__vector4 *)((ts4_word)(a1 + 16)) = vv14;
    return;
}

/* Loader_DLL.xex 0x8346E448: addr lbl_8307E2D0, lbl_8307E230, lbl_8307E220, lbl_8307E210 */
void ts4l_addr_lbl_8307E2D0_8346E448(ts4_word a0, ts4_word a1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv14;
    ts4_word locm10[1];

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __vspltisw(0);
    locm10[0] = (ts4_word)0;
    vv3 = __lvlx((void *)((ts4_word)&locm10[0]), 0);
    vv4 = __vrlimi(vv1, vv3, 4, 3);
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E2D0));
    vv6 = __vupkd3d(vv2, 0);
    vv7 = __vperm(vv4, vv4, vv5);
    vv8 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E230));
    vv9 = __vcfux(vv7, 0);
    vv10 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E220));
    vv11 = __vmulfp(vv9, vv8);
    vv12 = __vperm(vv11, vv6, vv10);
    *(__vector4 *)((ts4_word)(a1)) = vv12;
    vv13 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8307E210));
    vv14 = __vperm(vv11, vv6, vv13);
    *(__vector4 *)((ts4_word)(a1 + 16)) = vv14;
    return;
}

/* Loader_DLL.xex 0x8346E738: get u32@0x4, fn_833E3A30, vcall */
ts4_word ts4l_get_u32_off4_8346E738(ts4_word a0, ts4_word a1, ts4_word a2, __vector4 vp1, __vector4 vp2, __vector4 vp3, __vector4 vp4, __vector4 vp5, __vector4 vp6, __vector4 vp7)
{
    __vector4 vv1;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    ts4_word t2;
    ts4_word t10;

    vv1 = __vmaxfp(vp5, vp1);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    vv3 = __vminfp(vp6, vv1);
    vv4 = __vmaddfp(vv3, vp3, vp4);
    fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)((t2) >> 3));
    vv6 = __vrfin(vv4);
    vv7 = __vctuxs(vv6, 0);
    vv8 = __vsel(vv4, vv7, vp2);
    vv9 = __vxor(vv8, vp7);
    t10 = ((ts4_word (*)(ts4_word, ts4_word, __vector4))(a2))((ts4_word)a0, (ts4_word)a1, vv9);
    return t10;
}

/* Loader_DLL.xex 0x8346F520: loop_call_seq fn_8346F260 */
ts4_word ts4l_loop_call_seq_fn_8346F260_8346F520(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    __vector4 vv5;
    ts4_word c2;
    ts4_word lv3;
    ts4_word p6;
    ts4_word t1;

    t1 = fn_8346F260((ts4_word)a0, (ts4_word)a1, (ts4_word)3);
    c2 = (ts4_word)16;
    lv3 = (ts4_word)a1;
    do {
        vv4 = *(__vector4 *)((ts4_word)(lv3));
        vv5 = __vspltw(vv4, 3);
        *(__vector4 *)((ts4_word)(lv3)) = vv5;
        p6 = (ts4_word)(lv3 + 16);
        lv3 = p6;
    } while (--c2 != 0);
    return t1;
}

/* Loader_DLL.xex 0x8346F570: loop_call_seq fn_8346F260, fn_8346F260 */
ts4_word ts4l_loop_call_seq_fn_8346F260_8346F570(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    __vector4 vv6;
    ts4_word c3;
    ts4_word lv4;
    ts4_word p7;
    ts4_word t2;

    fn_8346F260((ts4_word)a0, (ts4_word)a1, (ts4_word)0);
    t2 = fn_8346F260((ts4_word)(a0 + 8), (ts4_word)a1, (ts4_word)1);
    c3 = (ts4_word)16;
    lv4 = (ts4_word)a1;
    do {
        vv5 = *(__vector4 *)((ts4_word)(lv4));
        vv6 = __vpermwi(vv5, 17);
        *(__vector4 *)((ts4_word)(lv4)) = vv6;
        p7 = (ts4_word)(lv4 + 16);
        lv4 = p7;
    } while (--c3 != 0);
    return t2;
}

/* Loader_DLL.xex 0x83470BB0: fn  */
void ts4l_fn_83470BB0(ts4_word a0, ts4_word a1, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __vperm(vv1, vv1, vp1);
    *(__vector4 *)((ts4_word)(a0)) = vv2;
    return;
}

/* Loader_DLL.xex 0x83473170: call_seq fn_83472F68, ts4l_box_downsample_xrgb_83473090, u32@lbl_8352DB6C, u32@lbl_8352DB70, fn_83472F68 */
ts4_word ts4l_call_seq_fn_83472F68_83473170(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    *(ts4_word *)lbl_8352DB6C = (ts4_word)(ts4_word)fn_83472F68;
    *(ts4_word *)lbl_8352DB70 = (ts4_word)(ts4_word)ts4l_box_downsample_xrgb_83473090;
    t1 = fn_83472F68((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    return t1;
}

/* Loader_DLL.xex 0x834731B8: call_seq fn_83472F68, ts4l_box_downsample_xrgb_83473090, u32@lbl_8352DB6C, u32@lbl_8352DB70, ts4l_box_downsample_xrgb_83473090 */
ts4_word ts4l_call_seq_fn_83472F68_834731B8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    *(ts4_word *)lbl_8352DB6C = (ts4_word)(ts4_word)fn_83472F68;
    *(ts4_word *)lbl_8352DB70 = (ts4_word)(ts4_word)ts4l_box_downsample_xrgb_83473090;
    t1 = ts4l_box_downsample_xrgb_83473090((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5);
    return t1;
}

/* Loader_DLL.xex 0x83489530: call_seq u32@0x0, fn_8321C650 */
void ts4l_call_seq_u32_off0_83489530(ts4_word a0, ts4_word a1)
{
    float t2;

    t2 = fn_8321C650((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 0)));
    *(float *)((char *)(ts4_word)(a0) + 4) = t2;
    return;
}

/* Loader_DLL.xex 0x83516050: call_seq ts4l_query_frequency_8340BD08, u64@0x1708 */
void ts4l_call_seq_ts4l_query_frequency_8340BD08_83516050(void)
{
    ts4_word loc50[2];

    ts4l_query_frequency_8340BD08((ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)((2203254784)) + 5896) = (ts4_u64)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 0)) / (ts4_u64)1000);
    return;
}

/* Loader_DLL.xex 0x83516088: call_seq ts4l_query_frequency_8340BD08, u64@0x1708 */
void ts4l_call_seq_ts4l_query_frequency_8340BD08_83516088(void)
{
    ts4_word loc50[2];

    ts4l_query_frequency_8340BD08((ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)((2203254784)) + 5896) = (ts4_u64)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 0)) / (ts4_u64)1000);
    return;
}

/* Loader_DLL.xex 0x835160C0: call_seq ts4l_query_frequency_8340BD08, u64@0x1708 */
void ts4l_call_seq_ts4l_query_frequency_8340BD08_835160C0(void)
{
    ts4_word loc50[2];

    ts4l_query_frequency_8340BD08((ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)((2203254784)) + 5896) = (ts4_u64)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 0)) / (ts4_u64)1000);
    return;
}
