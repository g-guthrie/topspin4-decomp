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
typedef struct ts4_args2 { ts4_word w[2]; } ts4_args2;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;
#include "../xbox360/ts4_vector.h"
void __dcbt(int offset, void *base);
/* Explicit PowerPC synchronization barriers on Xbox MSVC. */
void __emit(unsigned int opcode);
extern long _InterlockedDecrement(volatile long *value);
extern long _InterlockedExchange(volatile long *value, long v);
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, _InterlockedExchange, _InterlockedIncrement, __dcbt, __emit)
#endif

extern char fn_833543D8[];
extern char lbl_830009E0[];
extern char lbl_830009F8[];
extern char lbl_8300D9A0[];
extern char lbl_83014510[];
extern char lbl_8302BC78[];
extern char lbl_8302BEB4[];
extern char lbl_83032928[];
extern char lbl_8303A7B8[];
extern char lbl_83084840[];
extern char lbl_83085D18[];
extern char lbl_83086AD8[];
extern char lbl_8353AF58[];
extern char lbl_83544EB8[];
extern char lbl_83544ECC[];
extern char lbl_83544F18[];
extern char lbl_83544FA8[];
ts4_word fn_830ADE48();
ts4_word fn_8311CB58(ts4_word, float);
ts4_word fn_831BE580(ts4_word, ts4_word, ts4_word, float, ts4_word);
ts4_word fn_831C1AB8();
ts4_word fn_831CC758();
ts4_word fn_831CCB90();
ts4_word fn_831FFEA0();
ts4_word fn_8320D850();
ts4_word fn_8320DA80();
ts4_word fn_832115A0();
ts4_word fn_832133D8();
ts4_word fn_83219FB0();
ts4_word fn_8322CD78();
ts4_word fn_83233D10();
ts4_word fn_83255668(ts4_word, ts4_word, ts4_word, float, ts4_word);
ts4_word fn_83259BC8();
ts4_word fn_832674B0();
ts4_word fn_832678F8();
ts4_word fn_83273CF8();
ts4_word fn_8327FAC8();
ts4_word fn_83280850();
ts4_word fn_832A0F20();
ts4_word fn_832A42E0();
ts4_word fn_832A8AB8();
ts4_word fn_832D4088();
ts4_word fn_832D89A8();
ts4_word fn_832FA4B0();
ts4_word fn_832FE848();
ts4_word fn_832FE900();
double ts4l_call_seq_fn_833E1598_833E1728(float);
ts4_word fn_833E3A30();
ts4_word fn_833E3AD0();
double fn_833E6DA0();
ts4_word fn_8340BCE8();
ts4_word fn_8340BD40();
ts4_word fn_8348F4C8();
ts4_word fn_83491290();
ts4_word fn_834D82C8();
ts4_word fn_834D8D08(ts4_word, ts4_word, ts4_word, ts4_word, __vector4);
ts4_word fn_834D8FA8(ts4_word, ts4_word, ts4_word, ts4_word, __vector4);
ts4_word fn_834DFFE8(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, __vector4);
ts4_word fn_834E0218(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, __vector4);
ts4_word fn_834E04A8(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, __vector4);
ts4_word ts4_get_u32_off4_832D9150();
ts4_word ts4_if_call_seq_NtClearEvent_8340F0E0();
ts4_word ts4_if_call_seq_NtSetEvent_8340AED8();
ts4_word ts4_tailcall_fn_8340A360_8321B730();
ts4_word ts4_tailcall_fn_8340D710_831BB268();
ts4_word ts4_tailcall_fn_8340D710_83252298();
ts4_word ts4_tailcall_fn_8340D710_83286398();
ts4_word ts4_tailcall_fn_8340D830_832863B0();
ts4_word ts4_tailcall_fn_83413818_8340CE50();
ts4_word ts4l_fill_info_83242E18();
ts4_word ts4l_if_get_u32__imp_KeCertMonitorData_830AAC58();
ts4_word ts4l_if_get_u32__imp_KeCertMonitorData_830AACF0();
ts4_word ts4l_if_get_u32_lbl_8352D220_8340A360();
ts4_word ts4l_if_set_u32_off9b0_83304470();
ts4_word ts4l_import_RtlEnterCriticalSection_835173A8();
ts4_word ts4l_import_RtlInitializeCriticalSection_83517608();
ts4_word ts4l_import_RtlLeaveCriticalSection_835173C8();
ts4_word ts4l_import_XGetVideoMode_83516988();
ts4_word ts4l_loop_call_seq_u32_offdb0_83353D00();
ts4_word ts4l_overlapped_status_8340D680();
ts4_word ts4l_va_format_830A3620(ts4_word, ts4_word, ...);

/* Loader_DLL.xex 0x830A0360: if_call_seq lbl_83086AD8, ts4l_call_seq_fn_833E1598_833E1728, lbl_83084840, lbl_83084840 */
float ts4l_if_call_seq_lbl_83086AD8_830A0360(float f1)
{
    float t1;
    double t2;

    t1 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 16);
    if (f1 == t1) {
        return (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 104));
    }
    t2 = ts4l_call_seq_fn_833E1598_833E1728(f1);
    return (((float)t2) * (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 108)));
}

/* Loader_DLL.xex 0x830A0408: if_get u8@0x10, u32@0x14, u8@0x10, ts4_if_call_seq_NtSetEvent_8340AED8 */
void ts4l_if_get_u8_off10_830A0408(ts4_word a0)
{
    unsigned char t1;
    ts4_word t2;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 16);
    if ((ts4_word)t1 != 0) {
        return;
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    *(unsigned char *)((char *)(ts4_word)(a0) + 16) = (unsigned char)1;
    ts4_if_call_seq_NtSetEvent_8340AED8((ts4_word)t2);
    return;
}

/* Loader_DLL.xex 0x830A0C78: if_addr lbl_83086AD8, lbl_83084840, lbl_83086AD8, lbl_83084840 */
float ts4l_if_addr_lbl_83086AD8_830A0C78(ts4_word a0, ts4_word a1)
{
    float t2;

    if ((int)((short)a0) > (int)((short)a1)) {
        return (((float)((double)((ts4_s64)(int)(((short)a0) - ((short)a1))))) / ((*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 92)) - ((float)((double)((ts4_s64)(int)((short)a1))))));
    }
    if ((int)((short)a0) < (int)(-(int)((short)a1))) {
        t2 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 92);
        return ((((float)((double)((ts4_s64)(int)(((short)a1) + ((short)a0))))) + (*(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 20))) / (t2 - ((float)((double)((ts4_s64)(int)((short)a1))))));
    }
    return (*(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 16));
}

/* Loader_DLL.xex 0x830A5070: addr lbl_83544FA8, interlocked_xchg */
ts4_word ts4l_addr_lbl_83544FA8_830A5070(void)
{
    ts4_word t1;

    t1 = _InterlockedExchange((volatile long *)(ts4_word)((ts4_word)lbl_83544FA8), (long)1);
    return t1;
}

/* Loader_DLL.xex 0x830A5888: get u32@0x0, u32@0x10, vcall, fn_8311CB58 */
ts4_word ts4l_get_u32_off0_830A5888(ts4_word a0, float f1)
{
    ts4_word t3;
    ts4_word t4;

    t3 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 16))))((ts4_word)a0);
    t4 = fn_8311CB58((ts4_word)t3, f1);
    return t4;
}

/* Loader_DLL.xex 0x830A5F18: call_seq fn_830ADE48, u32@0x0 */
ts4_word ts4l_call_seq_fn_830ADE48_830A5F18(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;

    (void)a0;
    t1 = fn_830ADE48((ts4_word)a1, (ts4_word)a2, (ts4_word)1, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6, (ts4_word)3);
    *(ts4_word *)((char *)(ts4_word)(a7) + 0) = (ts4_word)t1;
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x831B02D8: if_get u32@0x0, u32@0x0 */
void ts4l_if_get_u32_off0_831B02D8(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    float t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + ((65536) | 8));
    t2 = *(ts4_word *)((char *)(ts4_word)(((a0 + 65536) + 4)) + 0);
    if ((ts4_word)t1 == (ts4_word)t2) {
        *(ts4_word *)((char *)(ts4_word)(((a0 + 65536) + 4)) + 0) = (ts4_word)a1;
        t3 = *(float *)lbl_830009E0;
        *(ts4_word *)((char *)(ts4_word)(a0) + ((65536) | 12)) = (ts4_word)a1;
        *(float *)((char *)(ts4_word)(a0) + ((65536) | 20)) = t3;
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + ((65536) | 12)) = (ts4_word)a1;
    return;
}

/* Loader_DLL.xex 0x831B0390: if_get u32@0x0, u32@0x0 */
void ts4l_if_get_u32_off0_831B0390(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    float t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + ((131072) | 8));
    t2 = *(ts4_word *)((char *)(ts4_word)(((a0 + 131072) + 4)) + 0);
    if ((ts4_word)t1 == (ts4_word)t2) {
        t3 = *(float *)lbl_830009E0;
        *(ts4_word *)((char *)(ts4_word)(((a0 + 131072) + 4)) + 0) = (ts4_word)(a1 << 1);
        *(ts4_word *)((char *)(ts4_word)(a0) + ((131072) | 12)) = (ts4_word)(a1 << 1);
        *(float *)((char *)(ts4_word)(a0) + ((131072) | 20)) = t3;
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + ((131072) | 12)) = (ts4_word)(a1 << 1);
    return;
}

/* Loader_DLL.xex 0x831B1F00: if_get u32@0x400, u32@0x408, u32@0x404, u32@0x40c, u32@0x40c, u32@0x408 */
void ts4l_if_get_u32_off400_831B1F00(ts4_word a0, float f1)
{
    float pf11;
    ts4_word t1;
    ts4_word t2;
    float t3;
    ts4_word t4;
    float t5;
    float t6;
    float t7;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 1024);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 1032);
    t3 = *(float *)((char *)(ts4_word)(a0) + 1044);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 1028);
    t5 = *(float *)lbl_830009E0;
    t6 = *(float *)lbl_830009F8;
    t7 = *(float *)((char *)(ts4_word)((((t1 - t2) & 0xff) << 2)) + a0);
    *(float *)((char *)(ts4_word)(a0) + 1048) = (((*(float *)((char *)(ts4_word)((((t1 - t4) & 0xff) << 2)) + a0)) * (t5 - t3)) + (t7 * t3));
    if (t3 > t6) {
        *(float *)((char *)(ts4_word)(a0) + 1044) = (t3 - (*(float *)lbl_8300D9A0));
    } else {
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 1036);
        pf11 = t5;
        if ((ts4_word)t10 == (ts4_word)t4) {
            pf11 = t6;
        }
        *(float *)((char *)(ts4_word)(a0) + 1044) = pf11;
        *(ts4_word *)((char *)(ts4_word)(a0) + 1032) = (ts4_word)t4;
        *(ts4_word *)((char *)(ts4_word)(a0) + 1028) = (ts4_word)t10;
    }
    *(float *)((char *)(ts4_word)((t1 << 2)) + a0) = f1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 1024) = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 1024)) + 1) & 0xff);
    return;
}

/* Loader_DLL.xex 0x831BEB18: if_call_seq u32@0x4, u32@0xa4, u32@0x8, u32@0xa4, u32@0x9c, ts4_tailcall_fn_8340D710_831BB268 */
ts4_word ts4l_if_call_seq_u32_off4_831BEB18(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, float f1)
{
    ts4_word p9;
    ts4_word t1;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    int t7;
    ts4_word t8;
    ts4_word t10;

    (void)a3;
    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a5) + 4);
    if ((ts4_word)t1 > 32) {
        return ((2147942400) | 87);
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 164) = (ts4_word)t1;
    if ((int)t1 != 6 || (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a5) + 8)) != 63) {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 164);
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 156) = (ts4_word)1;
        t4 = ts4_tailcall_fn_8340D710_831BB268((ts4_word)((t3 + (t3 << 1)) << 3));
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 160) = (ts4_word)t4;
        if ((ts4_word)t4 == 0) {
            return ((2147942400) | 14);
        }
        t5 = *(volatile ts4_word *)((char *)(ts4_word)(a5) + 8);
        t7 = fn_831FFEA0((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 164)), (ts4_word)6, (ts4_word)t5, (ts4_word)63, (ts4_word)t4);
        p9 = (ts4_word)t7;
        if ((int)t7 >= 0) {
            t8 = fn_831BE580((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, f1, (ts4_word)a4);
            p9 = (ts4_word)t8;
        }
        return p9;
    }
    t10 = fn_831BE580((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, f1, (ts4_word)a4);
    return t10;
}

/* Loader_DLL.xex 0x831C6AF8: if_get u32@0x4, u32@0x40, lbl_83014510 */
float ts4l_if_get_u32_off4_831C6AF8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    float t5;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 64);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + (a2 << 2));
    p4 = (ts4_word)(t2 - t3);
    if ((int)(t2 - t3) >= 72) {
        p4 = (ts4_word)71;
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 0);
    return (((*(float *)((char *)(ts4_word)((p4 << 2)) + (ts4_word)lbl_83014510)) / ((float)((double)((ts4_s64)(int)(1 << ((int)p4 >> 2)))))) * t5);
}

/* Loader_DLL.xex 0x831C7518: fn  */
ts4_word ts4l_fn_831C7518(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    return ((int)(((int)(((a1 - a0) - a3) + a2) > 0) ? (((a1 - a0) - a3) + a2) : 0) >> 3);
}

/* Loader_DLL.xex 0x831C9B78: loop_call_seq u32@0x0, fn_831CCB90, fn_831C1AB8, u32@0x128, u32@0x128, fn_831C1AB8 */
ts4_word ts4l_loop_call_seq_u32_off0_831C9B78(ts4_word a0)
{
    ts4_word lv4;
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word loc50[2];
    ts4_word t1;
    int t2;
    int t3;
    int t8;
    ts4_word t9;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = fn_831CCB90((ts4_word)(a0 + 224), (ts4_word)21);
    p13 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t3 = fn_831C1AB8((ts4_word)(a0 + 224), (ts4_word)7, (ts4_word)(ts4_word)&loc50[0]);
        p12 = (ts4_word)t3;
        lv4 = (ts4_word)t3;
        while ((int)lv4 >= 0) {
            t8 = loc50[0];
            t9 = *(ts4_word *)((char *)(ts4_word)(t1) + 296);
            if ((int)t8 != 127) {
                *(ts4_word *)((char *)(ts4_word)(t1) + 296) = (ts4_word)(t9 + t8);
                break;
            }
            *(ts4_word *)((char *)(ts4_word)(t1) + 296) = (ts4_word)(t9 + 127);
            t10 = fn_831C1AB8((ts4_word)(a0 + 224), (ts4_word)7, (ts4_word)(ts4_word)&loc50[0]);
            p11 = (ts4_word)t10;
            lv4 = p11;
            p12 = (ts4_word)lv4;
        }
        p13 = (ts4_word)p12;
    }
    return p13;
}

/* Loader_DLL.xex 0x831CC930: fn  */
ts4_word ts4l_fn_831CC930(ts4_word a0)
{
    switch ((ts4_word)(((a0 & 0xffff) + -352))) {
        case 0:
        return 1;
        case 1:
        case 5:
        return 2;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        return 3;
        default:
        return 0;
    }
}

/* Loader_DLL.xex 0x831CC9B0: get u16@0x0, u32@0x8, u16@0x14, u32@0x4, fn_831CC758 */
ts4_word ts4l_get_u16_off0_831CC9B0(ts4_word a0)
{
    ts4_word p2;
    unsigned short t1;
    ts4_word t3;
    unsigned short t4;

    t1 = *(unsigned short *)((char *)(ts4_word)(a0) + 0);
    switch ((ts4_word)((t1 + -352))) {
        case 0:
        p2 = (ts4_word)1;
        break;
        case 1:
        case 5:
        p2 = (ts4_word)2;
        break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        p2 = (ts4_word)3;
        break;
        default:
        p2 = (ts4_word)0;
        break;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    t4 = *(unsigned short *)((char *)(ts4_word)(a0) + 20);
    return fn_831CC758((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)(t3 << 3), (ts4_word)p2, (ts4_word)t4);
}

/* Loader_DLL.xex 0x831CF760: fn  */
float ts4l_fn_831CF760(float f1)
{
    ts4_word locm10[1];
    ts4_word t1;

    *(float *)((char *)locm10 + 0) = f1;
    t1 = locm10[0];
    locm10[0] = (ts4_word)(t1 & 0x7fffffff);
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x831DEF88: fn  */
float ts4l_fn_831DEF88(float f1)
{
    ts4_word locm10[1];
    ts4_word t1;

    *(float *)((char *)locm10 + 0) = f1;
    t1 = locm10[0];
    locm10[0] = (ts4_word)(t1 & 0x7fffffff);
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x831DEFD8: fn  */
ts4_word ts4l_fn_831DEFD8(ts4_word a0, ts4_args3 sp1)
{
    ts4_word t1;

    t1 = sp1.w[1];
    return ((int)(a0 << t1) >> 6);
}

/* Loader_DLL.xex 0x831DEFF0: if_fn  */
ts4_word ts4l_if_fn_831DEFF0(ts4_word a0, ts4_args3 sp1)
{
    int t1;

    t1 = sp1.w[1];
    if ((int)t1 > 6) {
        return ((int)((1 << (t1 + -7)) + a0) >> (t1 + -6));
    }
    return (a0 << (6 - t1));
}

/* Loader_DLL.xex 0x831EA670: call_seq u16@0x14, u32@0x220, u32@0x28, u16@0x14, u32@0x0, u16@0x244 */
ts4_word ts4l_call_seq_u16_off14_831EA670(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    unsigned short t1;
    ts4_word t2;
    unsigned short t3;
    unsigned short t7;
    ts4_word t10;
    unsigned short t11;

    (void)a2;
    t1 = *(unsigned short *)((char *)(ts4_word)(a1) + 20);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 544);
    *(ts4_word *)((char *)(ts4_word)(a3) + 40) = (ts4_word)(((((short)t1) + (((short)t1) << 3)) << 2) + t2);
    t3 = *(unsigned short *)((char *)(ts4_word)(((((short)t1) + (((short)t1) << 3)) << 2)) + t2);
    *(unsigned short *)((char *)(ts4_word)(a3) + 20) = (unsigned short)t3;
    *(unsigned short *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 580) = (unsigned short)t3;
    fn_833E3AD0((ts4_word)(a3 + 22), (ts4_word)((((((short)t1) + (((short)t1) << 3)) << 2) + t2) + 2), (ts4_word)(((short)(*(unsigned short *)((char *)(ts4_word)(((((short)t1) + (((short)t1) << 3)) << 2)) + t2))) << 1));
    t7 = *(unsigned short *)((char *)(ts4_word)((((((short)t1) + (((short)t1) << 3)) << 2) + t2)) + 0);
    t10 = fn_833E3AD0((ts4_word)(*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 584)), (ts4_word)((((((short)t1) + (((short)t1) << 3)) << 2) + t2) + 2), (ts4_word)(((short)t7) << 1));
    t11 = *(unsigned short *)((char *)(ts4_word)((((((short)t1) + (((short)t1) << 3)) << 2) + t2)) + 34);
    *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)((int)((short)t11) * (int)((short)(*(unsigned short *)((char *)(ts4_word)((((((short)t1) + (((short)t1) << 3)) << 2) + t2)) + 0))));
    return t10;
}

/* Loader_DLL.xex 0x831FA300: fn  */
ts4_word ts4l_fn_831FA300(ts4_word a0, ts4_args3 sp1)
{
    ts4_word t1;

    t1 = sp1.w[1];
    return ((int)(a0 << t1) >> 6);
}

/* Loader_DLL.xex 0x831FA318: if_fn  */
ts4_word ts4l_if_fn_831FA318(ts4_word a0, ts4_args3 sp1)
{
    int t1;

    t1 = sp1.w[1];
    if ((int)t1 > 6) {
        return ((int)((1 << (t1 + -7)) + a0) >> (t1 + -6));
    }
    return (a0 << (6 - t1));
}

/* Loader_DLL.xex 0x83203278: fn  */
float ts4l_fn_83203278(float f1)
{
    ts4_word locm10[1];
    ts4_word t1;

    *(float *)((char *)locm10 + 0) = f1;
    t1 = locm10[0];
    locm10[0] = (ts4_word)(t1 & 0x7fffffff);
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x8320E968: get u64@0x8 */
ts4_word ts4l_get_u64_off8_8320E968(ts4_word a0)
{
    ts4_args2 t2;

    t2 = *(ts4_args2 *)((char *)(ts4_word)(a0) + 8);
    return ((t2.w[0] == 0) ? 258 : 0);
}


/* Loader_DLL.xex 0x83218F78: if_atomic interlocked_xchg, u32@0x1c, u32@0x1c, ts4_tailcall_fn_8340A360_8321B730, u32@0x24, ts4_tailcall_fn_8340A360_8321B730 */
void ts4l_if_atomic_interlocked_xchg_83218F78(ts4_word a0)
{
    ts4_word loc50[4];
    int t1;
    ts4_word t3;
    ts4_word t6;
    ts4_word t9;
    ts4_word t10;
    ts4_word t12;

    if ((ts4_word)a0 != 0) {
        t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 64)), (long)0);
        if ((int)t1 == (int)((1279655936) | 20561)) {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
            if ((ts4_word)t3 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t3);
            }
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
            if ((ts4_word)t6 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t6);
            }
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 72);
            loc50[0] = (ts4_word)t9;
            fn_8320DA80((ts4_word)t10, (ts4_word)(a0 + 40), (ts4_word)(ts4_word)&loc50[0]);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
            fn_8320D850((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 72)), (ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
            __emit(0x7C2004AC);
        }
    }
    return;
}

/* Loader_DLL.xex 0x83219638: if_atomic interlocked_xchg, u32@0x14, u32@0x14, ts4_tailcall_fn_8340A360_8321B730, u32@0x20, ts4_tailcall_fn_8340A360_8321B730 */
void ts4l_if_atomic_interlocked_xchg_83219638(ts4_word a0)
{
    ts4_word loc50[4];
    int t1;
    ts4_word t3;
    ts4_word t6;
    ts4_word t9;
    ts4_word t10;
    ts4_word t12;
    ts4_word t15;

    if ((ts4_word)a0 != 0) {
        t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 64)), (long)0);
        if ((int)t1 == (int)((1279655936) | 18516)) {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
            if ((ts4_word)t3 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t3);
            }
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
            if ((ts4_word)t6 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t6);
            }
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 76);
            loc50[0] = (ts4_word)t9;
            fn_8320DA80((ts4_word)t10, (ts4_word)(a0 + 40), (ts4_word)(ts4_word)&loc50[0]);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 72);
            fn_8320D850((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 76)), (ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
            t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
            fn_8320D850((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 76)), (ts4_word)t15, (ts4_word)(ts4_word)&loc50[0]);
            __emit(0x7C2004AC);
        }
    }
    return;
}

/* Loader_DLL.xex 0x83219988: if_get u32@0x38, u32@0x38, u32@0x38, u32@0x0, u32@0x34, u32@0x0 */
ts4_word ts4l_if_get_u32_off38_83219988(ts4_word a0, ts4_word a1)
{
    int t1;
    int t3;

    if ((ts4_word)a0 != 0) {
        t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 56);
        if ((int)t1 == (int)((1281753088) | 21364) && (ts4_word)a1 != 0) {
            t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 56);
            if ((int)t3 == (int)((1281753088) | 21364)) {
                *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 52));
                return 0;
            }
            *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)-1;
            return 0;
        }
        return ((2147942400) | 87);
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x83219BE0: if_atomic interlocked_xchg, u32@0x14, u32@0x14, ts4l_if_get_u32_lbl_8352D220_8340A360, u32@0x1c, ts4l_if_get_u32_lbl_8352D220_8340A360 */
void ts4l_if_atomic_interlocked_xchg_83219BE0(ts4_word a0)
{
    ts4_word loc50[4];
    int t1;
    ts4_word t3;
    ts4_word t6;
    ts4_word t9;
    ts4_word t10;
    ts4_word t12;

    if ((ts4_word)a0 != 0) {
        t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 56)), (long)0);
        if ((int)t1 == (int)((1281753088) | 21364)) {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
            if ((ts4_word)t3 != 0) {
                ts4l_if_get_u32_lbl_8352D220_8340A360((ts4_word)t3);
            }
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
            if ((ts4_word)t6 != 0) {
                ts4l_if_get_u32_lbl_8352D220_8340A360((ts4_word)t6);
            }
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
            loc50[0] = (ts4_word)t9;
            fn_8320DA80((ts4_word)t10, (ts4_word)(a0 + 32), (ts4_word)(ts4_word)&loc50[0]);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
            fn_8320D850((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 64)), (ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
            __emit(0x7C2004AC);
        }
    }
    return;
}

/* Loader_DLL.xex 0x83219C90: if_get u32@0x38, u64@0x8 */
ts4_word ts4l_if_get_u32_off38_83219C90(ts4_word a0)
{
    ts4_args2 t3;

    if ((ts4_word)a0 == 0 || (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 56)) != (int)((1281753088) | 21364)) {
        return 1;
    }
    t3 = *(ts4_args2 *)((char *)(ts4_word)(a0) + 8);
    return ((((t3.w[0] == 0) ? 258 : 0) + -258) == 0);
}

/* Loader_DLL.xex 0x8321A610: if_call_seq u32@0x8, fn_832115A0 */
ts4_word ts4l_if_call_seq_u32_off8_8321A610(ts4_word a0, ts4_word a1)
{
    ts4_word t2;

    if ((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)) == (int)((1281753088) | 20588)) {
        t2 = fn_832115A0((ts4_word)a0, (ts4_word)a1);
        return (((a1 - t2) != 0) ? ((2147483648) | 16389) : 0);
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x8321A7B8: if_call_seq u32@0x8, fn_832133D8, fn_83219FB0 */
ts4_word ts4l_if_call_seq_u32_off8_8321A7B8(ts4_word a0, int a1, ts4_word a2)
{
    ts4_word t2;
    ts4_word t3;

    if ((((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)) == (int)((1281753088) | 20588)) && (ts4_word)a2 != 0) && (ts4_word)(a2 & 0x3) == 0) {
        if ((int)a1 != 0 && (int)a1 != 1) {
            return ((2150694912) | 3);
        }
        t2 = fn_832133D8((ts4_word)a0, (ts4_word)a2, (ts4_word)((a1 + -1) == 0), (ts4_word)0);
        t3 = fn_83219FB0((ts4_word)t2);
        return t3;
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x83227190: if_get u32@0x0, u32@0x8, u32@0x0, u32@0x4, u32@0x8, u32@0x8 */
ts4_word ts4l_if_get_u32_off0_83227190(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t8;
    ts4_word t10;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    if ((ts4_word)t1 != 0) {
        if ((ts4_word)a0 == (ts4_word)t1) {
            t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
            *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(((t2 - a0) != 0) ? t2 : 0);
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
        *(ts4_word *)((char *)(ts4_word)(t8) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8));
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        *(ts4_word *)((char *)(ts4_word)(t10) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)a0;
    return (*(ts4_word *)((char *)(ts4_word)(a1) + 0));
}

/* Loader_DLL.xex 0x8322D920: set u8@0x2, u8@0x3, u8@0x0, u8@0x1 */
ts4_word ts4l_set_u8_off2_8322D920(ts4_word a0, ts4_word a1)
{
    unsigned char t1;
    unsigned char t2;
    unsigned short t3;

    t1 = *(unsigned char *)((char *)&a0 + 2);
    t2 = *(unsigned char *)((char *)&a0 + 3);
    t3 = *(unsigned short *)((char *)&a0 + 0);
    *(unsigned char *)((char *)(ts4_word)(a1) + 2) = (unsigned char)t1;
    *(unsigned char *)((char *)(ts4_word)(a1) + 3) = (unsigned char)t2;
    *(unsigned char *)((char *)(ts4_word)(a1) + 0) = (unsigned char)((int)t3 / (int)100);
    *(unsigned char *)((char *)(ts4_word)(a1) + 1) = (unsigned char)((int)t3 % 100);
    return ((int)t3 / (int)100);
}

/* Loader_DLL.xex 0x8322E338: call_seq fn_8322CD78, u16@0x3e, u16@0x0, u16@0x4c, u16@0x2, u32@0x40 */
ts4_word ts4l_call_seq_fn_8322CD78_8322E338(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t1;

    t1 = fn_8322CD78((ts4_word)a0, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)a2, (ts4_word)1);
    *(unsigned short *)((char *)(ts4_word)(a1) + 0) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 62));
    *(unsigned short *)((char *)(ts4_word)(a1) + 2) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 76));
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 64));
    *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 68));
    *(unsigned short *)((char *)(ts4_word)(a1) + 12) = (unsigned short)(*(ts4_word *)((char *)(ts4_word)(a0) + 72));
    *(unsigned short *)((char *)(ts4_word)(a1) + 14) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 92));
    *(ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 96));
    *(unsigned short *)((char *)(ts4_word)(a1) + 20) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 84));
    *(unsigned short *)((char *)(ts4_word)(a1) + 22) = (unsigned short)(*(unsigned short *)((char *)(ts4_word)(a0) + 86));
    *(ts4_word *)((char *)(ts4_word)(a2) + 16) = (ts4_word)(((*(unsigned short *)((char *)(ts4_word)(a0) + 90))) >> 3);
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 64));
    *(ts4_word *)((char *)(ts4_word)(a2) + 12) = (ts4_word)(*(unsigned short *)((char *)(ts4_word)(a0) + 92));
    ts4l_fill_info_83242E18((ts4_word)a1, (ts4_word)a2);
    fn_833E3AD0((ts4_word)a3, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 616)), (ts4_word)28);
    return t1;
}

/* Loader_DLL.xex 0x83230198: if_get u32@0x0, u32@0xc, vcall, u32@0x0, u32@0xf4, vcall */
ts4_word ts4l_if_get_u32_off0_83230198(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word loc50[2];
    ts4_word t6;
    ts4_word t10;
    ts4_word t15;

    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 12))))((ts4_word)a0);
    if ((ts4_word)a1 != 0) {
        t6 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 244))))((ts4_word)a0);
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)t6;
    }
    if ((ts4_word)a2 != 0) {
        t10 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 248))))((ts4_word)a0);
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t10;
    }
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 20))))((ts4_word)a0);
    if ((ts4_word)a3 != 0) {
        t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t15) + 0))) + 80))))((ts4_word)t15, (ts4_word)(ts4_word)&loc50[0]);
        *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)(*(ts4_u64 *)((char *)loc50 + 0));
    }
    return 0;
}

/* Loader_DLL.xex 0x83230808: fn  */
void ts4l_fn_83230808(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __vaddfp(vv1, vp1);
    *(__vector4 *)((ts4_word)(a0)) = vv2;
    return;
}

/* Loader_DLL.xex 0x83234F20: set u32@0x0, u32@0x4, u32@0x1c */
ts4_word ts4l_set_u32_off0_83234F20(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)0;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    return ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)(t1) + 28))))((ts4_word)t1);
}

/* Loader_DLL.xex 0x83236340: get  */
ts4_word ts4l_get_83236340(ts4_args2 sp0)
{
    ts4_word t1;
    ts4_word t2;

    t1 = sp0.w[0];
    t2 = sp0.w[1];
    return ((ts4_word)((((float)((double)((ts4_s64)t2))) * (*(double *)lbl_8302BC78))) + (t1 / 10000));
}

/* Loader_DLL.xex 0x8323C558: if_get u32@0x13c, u32@0x144, u32@0x14c, u32@0x154, u32@0x148 */
ts4_word ts4l_if_get_u32_off13c_8323C558(ts4_word a0, int a1)
{
    int t1;
    int t2;
    ts4_word t3;
    ts4_word t4;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 316);
    if ((int)t1 != 0 && (int)a1 > 0) {
        return (a1 << 1);
    }
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 324);
    if ((int)t2 == 0) {
        return a1;
    }
    if ((int)a1 <= 0) {
        return a1;
    }
    t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 332);
    t4 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 340);
    return (((int)(((int)t3 * (int)a1) - t4) / (int)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 328))) + 1);
}

/* Loader_DLL.xex 0x83244758: call_seq fn_833E6DA0 */
ts4_word ts4l_call_seq_fn_833E6DA0_83244758(ts4_u64 a0)
{
    double t1;

    t1 = fn_833E6DA0((ts4_word)((ts4_u64)a0 >> 32));
    return ((ts4_word)((((float)t1) * (*(float *)lbl_8302BEB4))) + ((ts4_word)a0 / 10000));
}

/* Loader_DLL.xex 0x83250DF8: if_call_seq fn_83233D10, fn_833E3A30, u32@0x0, u32@0x34, u32@0x30, u32@0x0 */
void ts4l_if_call_seq_fn_83233D10_83250DF8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word loc50[4];
    int t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t9;
    ts4_word t11;
    ts4_word t13;
    ts4_word t15;
    ts4_word t17;
    ts4_word t19;
    ts4_word t21;
    ts4_word t23;
    ts4_word t24;
    ts4_word t25;
    ts4_word t26;
    ts4_word t27;
    ts4_word t28;
    ts4_word t29;
    int t30;
    ts4_word t31;
    ts4_word t32;
    ts4_word t33;

    (void)a1;
    loc50[0] = (ts4_word)0;
    t1 = fn_83233D10((ts4_word)a3, (ts4_word)31, (ts4_word)128, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t1 >= 0) {
        t2 = loc50[0];
        fn_833E3A30((ts4_word)t2, (ts4_word)0, (ts4_word)128);
        t4 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t4) + 0) = (ts4_word)1;
        t5 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t5) + 52) = (ts4_word)a2;
        t6 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t6) + 48) = (ts4_word)a3;
        t7 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t7) + 80) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0));
        t9 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t9) + 84) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
        t11 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t11) + 88) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8));
        t13 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t13) + 92) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 16));
        t15 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t15) + 96) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20));
        t17 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t17) + 100) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24));
        t19 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t19) + 104) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28));
        t21 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t21) + 108) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32));
        t23 = loc50[0];
        t24 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
        *(ts4_word *)((char *)(ts4_word)(t23) + 112) = (ts4_word)t24;
        t25 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
        t26 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t26) + 116) = (ts4_word)t25;
        t27 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t27) + 20) = (ts4_word)0;
        t28 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(t28) + 8) = (ts4_word)0;
        t29 = loc50[0];
        t30 = fn_83233D10((ts4_word)a3, (ts4_word)31, (ts4_word)12, (ts4_word)(t29 + 16), (ts4_word)t26, (ts4_word)t24, (ts4_word)t29, (ts4_word)t28);
        if ((int)t30 >= 0) {
            t31 = loc50[0];
            t32 = *(ts4_word *)((char *)(ts4_word)(t31) + 16);
            *(ts4_word *)((char *)(ts4_word)(t32) + 0) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(t32) + 4) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(t32) + 8) = (ts4_word)0;
            t33 = loc50[0];
            *(ts4_word *)((char *)(ts4_word)(a4) + 44) = (ts4_word)t33;
        }
    }
    return;
}

/* Loader_DLL.xex 0x83254920: get u32@0x58 */
ts4_word ts4l_get_u32_off58_83254920(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    return ((int)((a0 - a1) / (*(ts4_word *)((char *)(ts4_word)(a2) + 88))) / (int)a3);
}

/* Loader_DLL.xex 0x83255C00: if_call_seq u32@0x4, u32@0xa4, u32@0x8, u32@0xa4, u32@0x9c, ts4_tailcall_fn_8340D710_83252298 */
ts4_word ts4l_if_call_seq_u32_off4_83255C00(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, float f1)
{
    ts4_word p9;
    ts4_word t1;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    int t7;
    ts4_word t8;
    ts4_word t10;

    (void)a3;
    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a5) + 4);
    if ((ts4_word)t1 > 32) {
        return ((2147942400) | 87);
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 164) = (ts4_word)t1;
    if ((int)t1 != 6 || (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a5) + 8)) != 63) {
        t3 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 164);
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 156) = (ts4_word)1;
        t4 = ts4_tailcall_fn_8340D710_83252298((ts4_word)((t3 + (t3 << 1)) << 3));
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 160) = (ts4_word)t4;
        if ((ts4_word)t4 == 0) {
            return ((2147942400) | 14);
        }
        t5 = *(volatile ts4_word *)((char *)(ts4_word)(a5) + 8);
        t7 = fn_83273CF8((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 164)), (ts4_word)6, (ts4_word)t5, (ts4_word)63, (ts4_word)t4);
        p9 = (ts4_word)t7;
        if ((int)t7 >= 0) {
            t8 = fn_83255668((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, f1, (ts4_word)a4);
            p9 = (ts4_word)t8;
        }
        return p9;
    }
    t10 = fn_83255668((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, f1, (ts4_word)a4);
    return t10;
}

/* Loader_DLL.xex 0x83261608: if_get u32@0x4, u32@0x40, lbl_83032928 */
float ts4l_if_get_u32_off4_83261608(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p4;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    float t5;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 64);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + (a2 << 2));
    p4 = (ts4_word)(t2 - t3);
    if ((int)(t2 - t3) >= 72) {
        p4 = (ts4_word)71;
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 0);
    return (((*(float *)((char *)(ts4_word)((p4 << 2)) + (ts4_word)lbl_83032928)) / ((float)((double)((ts4_s64)(int)(1 << ((int)p4 >> 2)))))) * t5);
}

/* Loader_DLL.xex 0x83262038: fn  */
ts4_word ts4l_fn_83262038(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    return ((int)(((int)(((a1 - a0) - a3) + a2) > 0) ? (((a1 - a0) - a3) + a2) : 0) >> 3);
}

/* Loader_DLL.xex 0x83263710: if_get u32@0xac, u32@0xac */
void ts4l_if_get_u32_offac_83263710(ts4_word a0, int a1, int a2)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
    if ((int)((ts4_s64)(int)((ts4_s64)((ts4_s64)((ts4_s64)(int)a1) * (ts4_s64)((ts4_s64)(int)t1)) >> 20)) < (int)a2) {
        return;
    }
    if ((int)a1 == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 172) = (ts4_word)(((int)(a2 << 6) / (int)a1) << 14);
    return;
}

/* Loader_DLL.xex 0x83264718: loop_call_seq u32@0x0, fn_832678F8, fn_83259BC8, u32@0x128, u32@0x128, fn_83259BC8 */
ts4_word ts4l_loop_call_seq_u32_off0_83264718(ts4_word a0)
{
    ts4_word lv4;
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word loc50[2];
    ts4_word t1;
    int t2;
    int t3;
    int t8;
    ts4_word t9;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = fn_832678F8((ts4_word)(a0 + 224), (ts4_word)21);
    p13 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t3 = fn_83259BC8((ts4_word)(a0 + 224), (ts4_word)7, (ts4_word)(ts4_word)&loc50[0]);
        p12 = (ts4_word)t3;
        lv4 = (ts4_word)t3;
        while ((int)lv4 >= 0) {
            t8 = loc50[0];
            t9 = *(ts4_word *)((char *)(ts4_word)(t1) + 296);
            if ((int)t8 != 127) {
                *(ts4_word *)((char *)(ts4_word)(t1) + 296) = (ts4_word)(t9 + t8);
                break;
            }
            *(ts4_word *)((char *)(ts4_word)(t1) + 296) = (ts4_word)(t9 + 127);
            t10 = fn_83259BC8((ts4_word)(a0 + 224), (ts4_word)7, (ts4_word)(ts4_word)&loc50[0]);
            p11 = (ts4_word)t10;
            lv4 = p11;
            p12 = (ts4_word)lv4;
        }
        p13 = (ts4_word)p12;
    }
    return p13;
}

/* Loader_DLL.xex 0x83267698: fn  */
ts4_word ts4l_fn_83267698(ts4_word a0)
{
    switch ((ts4_word)(((a0 & 0xffff) + -352))) {
        case 0:
        return 1;
        case 1:
        case 5:
        return 2;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        return 3;
        default:
        return 0;
    }
}

/* Loader_DLL.xex 0x83267718: get u16@0x0, u32@0x8, u16@0x14, u32@0x4, fn_832674B0 */
ts4_word ts4l_get_u16_off0_83267718(ts4_word a0)
{
    ts4_word p2;
    unsigned short t1;
    ts4_word t3;
    unsigned short t4;

    t1 = *(unsigned short *)((char *)(ts4_word)(a0) + 0);
    switch ((ts4_word)((t1 + -352))) {
        case 0:
        p2 = (ts4_word)1;
        break;
        case 1:
        case 5:
        p2 = (ts4_word)2;
        break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        p2 = (ts4_word)3;
        break;
        default:
        p2 = (ts4_word)0;
        break;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    t4 = *(unsigned short *)((char *)(ts4_word)(a0) + 20);
    return fn_832674B0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)(t3 << 3), (ts4_word)p2, (ts4_word)t4);
}

/* Loader_DLL.xex 0x8326C220: fn  */
ts4_word ts4l_fn_8326C220(ts4_word a0, ts4_args3 sp1)
{
    ts4_word t1;

    t1 = sp1.w[1];
    return ((int)(a0 << t1) >> 6);
}

/* Loader_DLL.xex 0x8326C238: if_fn  */
ts4_word ts4l_if_fn_8326C238(ts4_word a0, ts4_args3 sp1)
{
    int t1;

    t1 = sp1.w[1];
    if ((int)t1 > 6) {
        return ((int)((1 << (t1 + -7)) + a0) >> (t1 + -6));
    }
    return (a0 << (6 - t1));
}

/* Loader_DLL.xex 0x83274FE0: if_get u64@0x0, u32@0x8, u64@0x0, u32@0x8, fn_83280850 */
ts4_word ts4l_if_get_u64_off0_83274FE0(ts4_word a0, ts4_word a1)
{
    ts4_u64 t1;
    ts4_word t2;

    t1 = *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 0);
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8);
    *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 0) = (ts4_u64)((ts4_u64)t1 << ((ts4_s64)(ts4_word)a1));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(t2 - a1);
    if ((int)(t2 - a1) >= 0) {
        return a0;
    }
    return fn_83280850((ts4_word)a0);
}

/* Loader_DLL.xex 0x832750F0: if_call_seq u32@0x4ff8, fn_8340BCE8, u64@0x4fe0, u32@0x4ff8, u64@0x4fe0 */
void ts4l_if_call_seq_u32_off4ff8_832750F0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word loc50[4];
    ts4_u64 t3;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    if ((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 20472)) == 0) {
        fn_8340BCE8((ts4_word)(ts4_word)&loc50[0]);
        t3 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448);
        *(ts4_word *)((char *)(ts4_word)(a0) + 20472) = (ts4_word)1;
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448) = (ts4_u64)(t3 - (*(ts4_u64 *)((char *)loc50 + 0)));
    }
    return;
}

/* Loader_DLL.xex 0x83275150: if_call_seq u32@0x4ff8, fn_8340BCE8, u64@0x4fe0, u32@0x4ff8, u64@0x4fe0 */
void ts4l_if_call_seq_u32_off4ff8_83275150(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word loc50[4];
    ts4_u64 t3;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    if ((ts4_word)a0 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 20472)) != 0) {
        fn_8340BCE8((ts4_word)(ts4_word)&loc50[0]);
        t3 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448);
        *(ts4_word *)((char *)(ts4_word)(a0) + 20472) = (ts4_word)0;
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 20448) = (ts4_u64)(t3 + (*(ts4_u64 *)((char *)loc50 + 0)));
    }
    return;
}

/* Loader_DLL.xex 0x832752E0: if_call_seq ts4_tailcall_fn_8340D710_83286398, fn_833E3A30, u32@0x0, ts4l_import_RtlInitializeCriticalSection_83517608 */
void ts4l_if_call_seq_ts4_tailcall_fn_8340D710_83286398_832752E0(ts4_word a0)
{
    ts4_word t1;

    if ((ts4_word)a0 != 0) {
        t1 = ts4_tailcall_fn_8340D710_83286398((ts4_word)28, (ts4_word)0);
        if ((ts4_word)t1 != 0) {
            fn_833E3A30((ts4_word)t1, (ts4_word)0, (ts4_word)28);
        }
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)t1;
        if ((ts4_word)t1 != 0) {
            ts4l_import_RtlInitializeCriticalSection_83517608((ts4_word)t1);
        }
    }
    return;
}

/* Loader_DLL.xex 0x832799D0: get u32@0xf7c, u32@0x0, u32@0x55ac, u32@0x4, u32@0x5568, u32@0x8 */
void ts4l_get_u32_offf7c_832799D0(ts4_word a0, ts4_word a1)
{
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 3964));
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21932));
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21864));
    *(int *)((char *)(ts4_word)(a0) + 12) = (int)((*(double *)((char *)(ts4_word)(a1) + 21560)));
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 3716));
    return;
}


/* Loader_DLL.xex 0x8327FA98: if_get u32@0x8, u32@0x0, u64@0x0 */
ts4_word ts4l_if_get_u32_off8_8327FA98(ts4_word a0, ts4_word a1)
{
    ts4_word p2;
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    p2 = (ts4_word)(t1 & 0x7);
    if ((int)(t1 & 0x7) == 0) {
        p2 = (ts4_word)8;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p2;
    return (((ts4_u64)(*(ts4_u64 *)((char *)(ts4_word)(a0) + 0)) >> ((ts4_s64)(ts4_word)(64 - p2))) & 0xffffffff);
}

/* Loader_DLL.xex 0x83280108: if_call_seq u32@0x2c, ts4_get_u32_off4_832D9150, u32@0x28, u32@0x3cb0, u32@0x20, u32@0xc */
ts4_word ts4l_if_call_seq_u32_off2c_83280108(ts4_word a0)
{
    ts4_word p16;
    ts4_word p17;
    ts4_word loc50[1];
    ts4_word loc58[3];
    ts4_word loc54[1];
    ts4_word t3;
    int t4;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    int t11;
    int t12;
    ts4_word t13;
    ts4_word t15;
    ts4_word t6;
    ts4_word t7;

    ts4_get_u32_off4_832D9150((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 44)), (ts4_word)0, (ts4_word)(ts4_word)&loc58[0], (ts4_word)4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(a0 + 24));
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 15536);
    if ((int)t4 == 7 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 32)) != 0) {
        t8 = loc58[0];
        t9 = *(ts4_word *)((char *)(ts4_word)((a0 + 24)) + 0);
        t10 = loc50[0];
        loc54[0] = (ts4_word)t8;
        t11 = fn_832D89A8((ts4_word)t3, (ts4_word)t8, (ts4_word)t10, (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)t9);
        if ((int)t11 != 0) {
            *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)1;
        }
        t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        p16 = (ts4_word)t11;
        if ((int)t12 != 0) {
            t13 = loc54[0];
            t15 = fn_8327FAC8((ts4_word)a0, (ts4_word)t13, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(*(ts4_word *)((char *)(ts4_word)((a0 + 24)) + 0)));
            p16 = (ts4_word)t15;
        }
        p17 = (ts4_word)p16;
    } else {
        t6 = loc58[0];
        t7 = loc50[0];
        *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)t6;
        *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)((t6 + t7) + -1);
        p17 = (ts4_word)t3;
    }
    return p17;
}

/* Loader_DLL.xex 0x8329FA78: loop_addr lbl_8353AF58, interlocked_xchg, u32@lbl_8353AF58, interlocked_xchg */
void ts4l_loop_addr_lbl_8353AF58_8329FA78(void)
{
    int t1;
    int t2;
    int t3;

    t1 = _InterlockedExchange((volatile long *)(ts4_word)((ts4_word)lbl_8353AF58), (long)1);
    if ((int)t1 == 0) {
        return;
    }
    do {
        do {
            t2 = *(volatile ts4_word *)lbl_8353AF58;
        } while ((int)t2 != 0);
        t3 = _InterlockedExchange((volatile long *)(ts4_word)((ts4_word)lbl_8353AF58), (long)1);
    } while ((int)t3 != 0);
    return;
}

/* Loader_DLL.xex 0x8329FD30: if_get u32@0x6070, u32@0x4818, ts4_if_call_seq_NtSetEvent_8340AED8, u32@0x6070, u32@0x47f0, u32@0x47f4 */
void ts4l_if_get_u32_off6070_8329FD30(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;

    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 24688))) + 18456);
    if ((ts4_word)t2 != 0) {
        ts4_if_call_seq_NtSetEvent_8340AED8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45644))));
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 24688);
        t6 = *(ts4_word *)((char *)(ts4_word)(t5) + 18416);
        ((ts4_word (*)(ts4_word))(t6))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t5) + 18420)));
    }
    return;
}

/* Loader_DLL.xex 0x832A10F0: if_call_seq fn_832FE848, u32@0x0, fn_832FE900 */
ts4_word ts4l_if_call_seq_fn_832FE848_832A10F0(ts4_word a0)
{
    ts4_word p9;
    ts4_word p16;
    ts4_word p17;
    int t1;
    int t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t8;
    int t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t15;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45392));
    p17 = (ts4_word)a0;
    if ((int)t1 == 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44732));
        p9 = (ts4_word)a0;
        if ((int)t3 == -1) {
            t4 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44728));
            t5 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44720));
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44716));
            t8 = fn_832FE848((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44712))), (ts4_word)t6, (ts4_word)t5, (ts4_word)t4);
            p9 = (ts4_word)t8;
        }
        t10 = *(ts4_word *)((char *)(ts4_word)((a0 + ((0) | 44732))) + 0);
        p16 = (ts4_word)p9;
        if ((int)t10 == 1) {
            t11 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44728));
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44720));
            t13 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44716));
            t15 = fn_832FE900((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44712))), (ts4_word)t13, (ts4_word)t12, (ts4_word)t11);
            p16 = (ts4_word)t15;
        }
        p17 = (ts4_word)p16;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 44732)) = (ts4_word)0;
    return p17;
}

/* Loader_DLL.xex 0x832A3A60: if_get u32@0x304, u32@0x310, u32@0xebc, u32@0x47e0, u32@0x47ec */
ts4_word ts4l_if_get_u32_off304_832A3A60(ts4_word a0)
{
    int t1;
    ts4_word t3;
    int t4;
    ts4_word t5;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 772);
    if ((int)t1 == 1) {
        return 1;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)((((*(ts4_word *)((char *)(ts4_word)(a0) + 784)) + 4342) << 2)) + a0);
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + ((0) | 45260));
    if ((int)t4 != 0) {
        return 1;
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(t3) + 3772);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 18400);
    return ((ts4_word)(t6 - (*(ts4_word *)((char *)(ts4_word)(a0) + 18412))) >= (ts4_word)(7 - (t5 != 0)));
}

/* Loader_DLL.xex 0x832A8CB8: loop_get u32@0x3a0, ts4l_import_RtlEnterCriticalSection_835173A8, fn_832A8AB8, u32@0x4, fn_832A0F20, u32@0x3a4 */
ts4_word ts4l_loop_get_u32_off3a0_832A8CB8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word c10;
    ts4_word lv12;
    ts4_word lv13;
    ts4_word p15;
    ts4_word p16;
    ts4_word t1;
    ts4_word t6;
    int t8;
    ts4_word t9;
    ts4_word t14;
    int t17;
    ts4_word t18;
    ts4_word t22;
    ts4_word t27;
    int t31;
    ts4_word t41;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
    if ((ts4_word)t1 != 0) {
        ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)t1);
    }
    fn_832A8AB8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
    t6 = fn_832A0F20((ts4_word)a0, (ts4_word)((((int)(*(ts4_word *)((char *)(ts4_word)(a2) + 4)) * 8216) + a0) + 936));
    if ((ts4_word)t6 == 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 932)) == 0) {
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 18840);
        if ((int)t8 == 0) {
            t9 = *(ts4_word *)((char *)(ts4_word)(a2) + 4);
            c10 = (ts4_word)2;
            *(ts4_word *)((char *)(ts4_word)(((t9 + 228) << 2)) + a0) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(((t9 + 228) << 2)) + a0)) + 1);
            lv12 = (ts4_word)(a0 + 908);
            lv13 = (ts4_word)t8;
            do {
                t14 = *(ts4_word *)((char *)(ts4_word)((lv12 + 4)) + 0);
                p15 = (ts4_word)(lv12 + 4);
                p16 = (ts4_word)(t14 + lv13);
                lv12 = p15;
                lv13 = p16;
            } while (--c10 != 0);
            t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 776);
            if ((int)lv13 == (int)t17) {
                t18 = *(ts4_word *)((char *)(ts4_word)(a0) + 18416);
                ((ts4_word (*)(ts4_word))(t18))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 18420)));
            }
            t22 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
            if ((ts4_word)t22 != 0) {
                ts4l_import_RtlLeaveCriticalSection_835173C8((ts4_word)t22);
            }
            ts4_tailcall_fn_83413818_8340CE50((ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t9 + 230) << 2)) + a0)), (ts4_word)-1);
            t27 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
            if ((ts4_word)t27 != 0) {
                ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)t27);
            }
            *(ts4_word *)((char *)(ts4_word)(((t9 + 228) << 2)) + a0) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(((t9 + 228) << 2)) + a0)) + -1);
            t31 = *(ts4_word *)((char *)(ts4_word)(a0) + 932);
            if ((int)t31 == 0) {
                ts4_if_call_seq_NtClearEvent_8340F0E0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t9 + 230) << 2)) + a0)));
            }
        }
    }
    t41 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
    if ((ts4_word)t41 != 0) {
        ts4l_import_RtlLeaveCriticalSection_835173C8((ts4_word)t41);
    }
    return t6;
}

/* Loader_DLL.xex 0x832A8EC8: if_call_seq u32@0x0, u32@0x0, fn_832A42E0 */
void ts4l_if_call_seq_u32_off0_832A8EC8(ts4_word a0, ts4_word a1)
{
    int t1;
    int t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)((((((a1 + (a1 << 2)) << 3) + a0) + 65536) + -20548)) + 0);
    if ((int)t1 == 1) {
        *(ts4_word *)((char *)(ts4_word)((((((a1 + (a1 << 2)) << 3) + a0) + 65536) + -20548)) + 0) = (ts4_word)0;
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + ((0) | 45392));
        if ((int)t2 == 0) {
            t3 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44984));
            t4 = *(ts4_word *)((char *)(ts4_word)((((a1 + 1124) + ((a1 + 1124) << 2)) << 3)) + a0);
            t5 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44980));
            t6 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44976));
            t7 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44956));
            t8 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44972));
            t9 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44968));
            t10 = *(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44964));
            fn_832A42E0((ts4_word)(*(ts4_word *)((char *)(ts4_word)((((a1 + (a1 << 2)) << 3) + a0)) + ((0) | 44952))), (ts4_word)t7, (ts4_word)t4, (ts4_word)t10, (ts4_word)t9, (ts4_word)t8, (ts4_word)t6, (ts4_word)t5, (ts4_word)t3);
        }
    }
    return;
}

/* Loader_DLL.xex 0x832FE9B0: if_call_seq u32@0x3a10, u32@0x3a0c, u32@0x3a0c, u32@0xd8, u32@0xd0, u32@0xed4 */
void ts4l_if_call_seq_u32_off3a10_832FE9B0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    int t1;
    int t13;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 14864);
    if ((int)t1 == 0) {
        t13 = *(ts4_word *)((char *)(ts4_word)(a0) + 14860);
        if ((int)t13 == 1) {
            t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 216);
            t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 208);
            t16 = *(ts4_word *)((char *)(ts4_word)(a0) + 3796);
            t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 3792);
            fn_832FE848((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 3788)), (ts4_word)t17, (ts4_word)t16, (ts4_word)((int)t14 * (int)t15));
            *(ts4_word *)((char *)(ts4_word)(a0) + 14864) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 14860));
        }
    } else {
        if ((int)t1 == 1 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 14860)) == 0) {
            t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 216);
            t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 208);
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 3796);
            t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 3792);
            fn_832FE900((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 3788)), (ts4_word)t7, (ts4_word)t6, (ts4_word)((int)t4 * (int)t5));
            *(ts4_word *)((char *)(ts4_word)(a0) + 14864) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 14860));
        }
    }
    return;
}


/* Loader_DLL.xex 0x83353CD0: get u32@0x47fc */
ts4_word ts4l_get_u32_off47fc_83353CD0(ts4_word a0)
{
    return ((((int)((int)(*(ts4_word *)((char *)(ts4_word)(a0) + 18428)) % 4) * 52) + a0) + 18216);
}

/* Loader_DLL.xex 0x83354508: call_seq ts4l_loop_call_seq_u32_offdb0_83353D00, fn_833543D8, u32@0x0, u32@0xdb8, u32@0x8, u32@0x4 */
ts4_word ts4l_call_seq_ts4l_loop_call_seq_u32_offdb0_83353D00_83354508(ts4_word a0)
{
    ts4_word t1;
    ts4_word t3;
    ts4_word t4;

    t1 = ts4l_loop_call_seq_u32_offdb0_83353D00((ts4_word)a0);
    *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)4;
    *(ts4_word *)((char *)(ts4_word)(t1) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 3512));
    *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)(ts4_word)fn_833543D8;
    __emit(0x7C2004AC);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 3504);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 3512);
    *(ts4_word *)((char *)(ts4_word)(a0) + 3504) = (ts4_word)(t3 + 1);
    *(ts4_word *)((char *)(ts4_word)(a0) + 3512) = (ts4_word)(t4 + 1);
    return t1;
}

/* Loader_DLL.xex 0x8335D0F0: if_call_seq u32@0x3c, u32@0x0, ts4_tailcall_fn_8340D830_832863B0, u32@0x3c, u32@0x0 */
void ts4l_if_call_seq_u32_off3c_8335D0F0(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
    if ((ts4_word)t1 != 0) {
        ts4_tailcall_fn_8340D830_832863B0((ts4_word)t1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)1;
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)1;
    return;
}

/* Loader_DLL.xex 0x83488CC0: addr lbl_83544F18, interlocked_dec */
void ts4l_addr_lbl_83544F18_83488CC0(void)
{
    _InterlockedDecrement((volatile long *)(ts4_word)((ts4_word)lbl_83544F18));
    return;
}

/* Loader_DLL.xex 0x83488CE8: addr lbl_83544F18, interlocked_inc */
void ts4l_addr_lbl_83544F18_83488CE8(void)
{
    _InterlockedIncrement((volatile long *)(ts4_word)((ts4_word)lbl_83544F18));
    return;
}

/* Loader_DLL.xex 0x83489980: if_get u32@0x14, interlocked_inc, u32@0x14, ts4_tailcall_fn_83413818_8340CE50, u32@0x14, ts4l_if_get_u32_lbl_8352D220_8340A360 */
void ts4l_if_get_u32_off14_83489980(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)t1 != 0) {
        _InterlockedIncrement((volatile long *)(ts4_word)((a0 + 24)));
        __emit(0x7C2004AC);
        ts4_tailcall_fn_83413818_8340CE50((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)), (ts4_word)-1);
        ts4l_if_get_u32_lbl_8352D220_8340A360((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)));
        *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
    }
    return;
}

/* Loader_DLL.xex 0x8348AE18: if_call_seq ts4l_import_XGetVideoMode_83516988, lbl_83084840 */
float ts4l_if_call_seq_ts4l_import_XGetVideoMode_83516988_8348AE18(void)
{
    ts4_word loc50[14];
    int t2;

    ts4l_import_XGetVideoMode_83516988((ts4_word)(ts4_word)&loc50[0]);
    t2 = loc50[3];
    if ((int)t2 != 0) {
        return (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 96));
    }
    return (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 100));
}

/* Loader_DLL.xex 0x8348D020: get u32@lbl_83544EB8, u32@0x970, u32@0x2af8, vcall, interlocked_inc */
ts4_word ts4l_get_u32_lbl_83544EB8_8348D020(ts4_word a0)
{
    ts4_word t4;

    t4 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_83544EB8)) + 2416))) + 11000))))((ts4_word)-1);
    _InterlockedIncrement((volatile long *)(ts4_word)((a0 + 2428)));
    __emit(0x7C2004AC);
    return t4;
}

/* Loader_DLL.xex 0x83491588: if_call_seq lbl_83085D18, ts4l_va_format_830A3620, fn_8348F4C8, fn_8340BD40, ts4l_overlapped_status_8340D680, u8@0x164 */
ts4_word ts4l_if_call_seq_lbl_83085D18_83491588(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p9;
    ts4_word loc50[10];
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;

    ts4l_va_format_830A3620((ts4_word)(a0 + 336), (ts4_word)(ts4_word)lbl_83085D18, (ts4_word)a1);
    t2 = fn_8348F4C8((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a2);
    if ((ts4_word)(t2 & 0xff) == 0) {
        p9 = (ts4_word)0;
    } else {
        t3 = fn_8340BD40((ts4_word)(ts4_word)&loc50[0], (ts4_word)0, (ts4_word)0);
        t4 = ts4l_overlapped_status_8340D680((ts4_word)(ts4_word)&loc50[0]);
        if ((ts4_word)t3 == 0 && (ts4_word)t4 == 0) {
            t5 = fn_83491290((ts4_word)a0);
            if ((ts4_word)(t5 & 0xff) == 0) {
                *(ts4_word *)((char *)(ts4_word)(a0) + 352) = (ts4_word)0;
            }
        } else {
            *(unsigned char *)((char *)(ts4_word)(a0) + 356) = (unsigned char)1;
            *(ts4_word *)((char *)(ts4_word)(a0) + 352) = (ts4_word)0;
        }
        p9 = (ts4_word)1;
    }
    return p9;
}

/* Loader_DLL.xex 0x83492520: if_get u32@lbl_83544ECC, u32@0x4, ts4l_if_get_u32__imp_KeCertMonitorData_830AAC58, u8@0x8c, u32@lbl_83544EB8, u32@0x970 */
ts4_word ts4l_if_get_u32_lbl_83544ECC_83492520(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t1;
    ts4_word t4;
    ts4_word t8;
    ts4_word t9;
    ts4_word t12;
    int t14;
    ts4_word t20;

    t1 = *(ts4_word *)lbl_83544ECC;
    ts4l_if_get_u32__imp_KeCertMonitorData_830AAC58((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 4)));
    *(unsigned char *)((char *)(ts4_word)(t1) + 140) = (unsigned char)1;
    t4 = *(ts4_word *)lbl_83544EB8;
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t4) + 2416))) + 11000))))((ts4_word)-1);
    t8 = _InterlockedIncrement((volatile long *)(ts4_word)((t4 + 2428)));
    __emit(0x7C2004AC);
    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    t12 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t9) + 0))) + 24))))((ts4_word)t9, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)t8, (ts4_word)(t4 + 2428));
    t14 = _InterlockedDecrement((volatile long *)(ts4_word)(((*(ts4_word *)lbl_83544EB8) + 2428)));
    if ((int)t14 == 0) {
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)lbl_83544EB8)) + 2416))) + 11000))))((ts4_word)0);
    }
    t20 = *(ts4_word *)lbl_83544ECC;
    ts4l_if_get_u32__imp_KeCertMonitorData_830AACF0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t20) + 4)));
    *(unsigned char *)((char *)(ts4_word)(t20) + 140) = (unsigned char)0;
    return t12;
}

/* Loader_DLL.xex 0x834AD570: call_seq u32@0xb94, u32@0x82c, u32@0xf8, u32@0xb64, u32@0xb70, u32@0x830 */
ts4_word ts4l_call_seq_u32_offb94_834AD570(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 2964);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 2092);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 248);
    *(ts4_word *)((char *)(ts4_word)(a0) + 2916) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t1 + 735) << 2)) + a0));
    *(ts4_word *)((char *)(ts4_word)(a0) + 2928) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t1 + 738) << 2)) + a0));
    *(ts4_word *)((char *)(ts4_word)(a0) + 2096) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t2 + 263) << 3)) + a0));
    *(ts4_word *)((char *)(ts4_word)(a0) + 2100) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t2 << 3) + a0)) + 2108));
    *(ts4_word *)((char *)(ts4_word)(a0) + 460) = (ts4_word)1;
    ts4l_if_set_u32_off9b0_83304470((ts4_word)a0, (ts4_word)t3);
    fn_832FA4B0((ts4_word)a0);
    t10 = fn_832D4088((ts4_word)a0, (ts4_word)a1);
    return t10;
}

/* Loader_DLL.xex 0x834DA968: call_seq fn_834D82C8, fn_834D8D08 */
ts4_word ts4l_call_seq_fn_834D82C8_834DA968(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv2;
    ts4_word loc50[192];
    ts4_word t3;

    fn_834D82C8((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3));
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1104));
    t3 = fn_834D8D08((ts4_word)(ts4_word)&loc50[0], (ts4_word)a2, (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3), vv2);
    return t3;
}

/* Loader_DLL.xex 0x834DB1A0: call_seq fn_834D82C8, fn_834D8FA8 */
ts4_word ts4l_call_seq_fn_834D82C8_834DB1A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv2;
    ts4_word loc50[192];
    ts4_word t3;

    fn_834D82C8((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3));
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1104));
    t3 = fn_834D8FA8((ts4_word)(ts4_word)&loc50[0], (ts4_word)a2, (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3), vv2);
    return t3;
}

/* Loader_DLL.xex 0x834E0F10: call_seq fn_834D82C8, fn_834DFFE8 */
ts4_word ts4l_call_seq_fn_834D82C8_834E0F10(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv2;
    ts4_word loc50[194];
    ts4_word t3;

    fn_834D82C8((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3));
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1104));
    t3 = fn_834DFFE8((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3), vv2);
    return t3;
}

/* Loader_DLL.xex 0x834E1740: call_seq fn_834D82C8, fn_834E0218 */
ts4_word ts4l_call_seq_fn_834D82C8_834E1740(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv2;
    ts4_word loc50[194];
    ts4_word t3;

    fn_834D82C8((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3));
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1104));
    t3 = fn_834E0218((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3), vv2);
    return t3;
}

/* Loader_DLL.xex 0x834E1F70: call_seq fn_834D82C8, fn_834E04A8 */
ts4_word ts4l_call_seq_fn_834D82C8_834E1F70(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv2;
    ts4_word loc50[194];
    ts4_word t3;

    fn_834D82C8((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3));
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1104));
    t3 = fn_834E04A8((ts4_word)(ts4_word)&loc50[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)((a4 + 1) << 3), (ts4_word)((a4 + 1) << 3), vv2);
    return t3;
}

/* Loader_DLL.xex 0x83508818: get u8@0x23, vcall */
void ts4l_get_u8_off23_83508818(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    unsigned char t1;

    __dcbt((int)(128), (void *)(a3));
    __dcbt((int)((a5 + 128)), (void *)(a3));
    __dcbt((int)(((a5 + 64) << 1)), (void *)(a3));
    __dcbt((int)(((a5 + (a5 << 1)) + 128)), (void *)(a3));
    __dcbt((int)(((a5 + 32) << 2)), (void *)(a3));
    __dcbt((int)(((a5 + (a5 << 2)) + 128)), (void *)(a3));
    __dcbt((int)((((a5 + (a5 << 1)) << 1) + 128)), (void *)(a3));
    __dcbt((int)((((a5 << 3) - a5) + 128)), (void *)(a3));
    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 35);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((((((a1 & 0x3) << 2) + (a2 & 0x3)) + 257) << 2)) + a0))))((ts4_word)a3, (ts4_word)a5, (ts4_word)a4, (ts4_word)a6, (ts4_word)(a1 & 0x3), (ts4_word)(a2 & 0x3), (ts4_word)t1, (ts4_word)1, (ts4_word)0);
    return;
}
