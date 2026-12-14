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
#ifdef _MSC_VER
typedef char *ts4_va_list;
#define TS4_VA_START(ap, v) __va_start(&ap, v)
#else
#include <stdarg.h>
typedef va_list ts4_va_list;
#define TS4_VA_START(ap, v) va_start(ap, v)
#endif
#include "../xbox360/ts4_vector.h"
extern ts4_u64 __mftb(void);
double sqrt(double);
void __dcbt(int offset, void *base);
/* Explicit PowerPC synchronization barriers on Xbox MSVC. */
void __emit(unsigned int opcode);
extern long _InterlockedDecrement(volatile long *value);
extern long _InterlockedExchange(volatile long *value, long v);
extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement, _InterlockedExchange, _InterlockedIncrement, __dcbt, __emit, __mftb, sqrt)
#endif

extern char __imp_KeCertMonitorData[];
extern char __imp_KeDebugMonitorData[];
extern char lbl_830009E0[];
extern char lbl_830009E4[];
extern char lbl_830009E8[];
extern char lbl_830009F8[];
extern char lbl_83000A20[];
extern char lbl_830010B0[];
extern char lbl_830010C8[];
extern char lbl_83005ECC[];
extern char lbl_830081E0[];
extern char lbl_830088B4[];
extern char lbl_83019690[];
extern char lbl_83025C68[];
extern char lbl_8303AE10[];
extern char lbl_83084840[];
extern char lbl_830860D0[];
extern char lbl_830860E0[];
extern char lbl_830860F0[];
extern char lbl_83086220[];
extern char lbl_83086A40[];
extern char lbl_83086AD8[];
extern char lbl_83088FB0[];
extern char lbl_83088FD0[];
extern char lbl_83527D98[];
extern char lbl_8352C070[];
extern char lbl_8352F7A8[];
extern char lbl_8352F7B0[];
extern char lbl_8352F7D8[];
extern char lbl_83530F18[];
extern char lbl_83530F1C[];
extern char lbl_8353107C[];
extern char lbl_83531690[];
extern char lbl_8353AE50[];
extern char lbl_8353AF34[];
extern char lbl_83544969[];
extern char lbl_83544FC8[];
ts4_word fn_830A45E0();
ts4_word fn_830ADE48();
ts4_word ts4l_if_atomic_interlocked_dec_830AF1B8();
ts4_word fn_830BB150();
ts4_word fn_830C7758();
ts4_word fn_830CB240();
ts4_word fn_830CCCF0();
ts4_word fn_830CCE60();
ts4_word fn_830CCF68();
ts4_word fn_830D8CA8();
ts4_word fn_830D9018();
ts4_word fn_830D9428();
ts4_word fn_830EC6B0(ts4_word, float);
ts4_word fn_830ECA10(ts4_word, float);
ts4_word fn_830FFB68();
ts4_word fn_830FFBE8();
ts4_word fn_83109390();
ts4_word fn_8310A7F0(ts4_word, float, float, ts4_word);
ts4_word fn_8310D5D0();
ts4_word fn_83111448();
ts4_word fn_83115008();
ts4_word fn_8311C438();
ts4_word fn_8311DBA0();
ts4_word fn_8311E908();
ts4_word ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870();
ts4_word fn_83126218(ts4_word, float, float);
ts4_word fn_8312E150(ts4_word, ts4_word, float, float);
ts4_word fn_8312E6E0();
ts4_word fn_831330F0();
ts4_word fn_8313F278();
ts4_word ts4l_if_atomic_interlocked_dec_831413A0();
ts4_word fn_83143A28();
ts4_word fn_83144868();
ts4_word ts4l_if_atomic_interlocked_dec_83144C50();
ts4_word fn_8314D6E8(ts4_word, float);
ts4_word fn_83152010();
ts4_word fn_83156690();
ts4_word fn_83156F48(ts4_word, float, ts4_word, ts4_word, ts4_word);
ts4_word fn_831592B8();
ts4_word fn_831769E0();
ts4_word fn_83188640();
ts4_word fn_831BA0B0();
ts4_word fn_831BA9E8();
ts4_word fn_831BAA70();
ts4_word fn_831BADA0();
ts4_word fn_831F4D48();
ts4_word fn_831F5800();
ts4_word fn_8322D9A0();
ts4_word fn_832E6B28();
ts4_word fn_8332BAE0();
ts4_word fn_8332BE28();
ts4_word fn_83352FA0();
double fn_833E10B0(float, float);
double fn_833E30E8(float);
ts4_word fn_833E3A30();
ts4_word fn_833E3AD0();
ts4_word fn_833E4108();
double fn_833E5F30(float);
ts4_word fn_8340BCE8();
ts4_word fn_8340D710();
ts4_word fn_8340D860();
ts4_word fn_83413AE8();
ts4_word ts4_call_seq_fn_830FF250_83120EC8();
ts4_word ts4_fn_832014F8();
ts4_word ts4_fn_83201508();
ts4_word ts4_fn_83201518();
ts4_word ts4_get_u32_off34_8311B0B8();
ts4_word ts4_get_u32_off3ea0_8316F8F0();
ts4_word ts4_if_get_u32_lbl_8352C070_833E4608();
ts4_word ts4_if_get_u32_off3c_8328B5B8();
ts4_word ts4_set_83120DD0(ts4_word, float);
ts4_word ts4_set_u32_off0_831655F8();
ts4_word ts4_tailcall_fn_83161800_83163178();
double ts4_tailcall_fn_833E3298_833E3458(float);
ts4_word ts4_tailcall_fn_833E74C0_833E1758();
ts4_word ts4_tailcall_fn_8340D710_83120518();
ts4_word ts4_tailcall_fn_8340D830_831BB278();
ts4_word ts4_tailcall_fn_8340D830_832863B0();
ts4_word ts4_tailcall_fn_83415B08_8340CE90();
ts4_word ts4l_addref_830AF140();
ts4_word ts4l_call_seq_fn_83124050_83124EC0();
ts4_word ts4l_call_seq_fn_83140430_831406E0();
ts4_word ts4l_chunk_table_free_8316ECE0();
ts4_word ts4l_float_value_init_83140578(ts4_word, float);
ts4_word ts4l_forward_varargs_833E4550(ts4_word, ts4_word, ...);
ts4_word ts4l_gres_release_830AE870();
ts4_word ts4l_hr_normalize_83189000();
ts4_word ts4l_if_call_seq_KeGetCurrentProcessType_830BBB98();
ts4_word ts4l_if_call_seq_fn_8311E3B8_831291F8();
ts4_word ts4l_if_call_seq_fn_83149FD8_83150B48();
ts4_word ts4l_if_call_seq_fn_8319E2A8_8319EA78();
ts4_word ts4l_if_call_seq_fn_8319E2A8_8319EB78();
ts4_word ts4l_if_call_seq_lbl_835303E0_831095C0();
ts4_word ts4l_if_call_seq_lbl_8353107C_831467B0();
ts4_word ts4l_if_call_seq_lbl_835312F8_83156E10();
ts4_word ts4l_if_call_seq_u16_off0_831A2D90();
ts4_word ts4l_if_call_seq_u32_off0_831124C0();
ts4_word ts4l_if_call_seq_u32_off0_83112538();
ts4_word ts4l_if_call_seq_u32_off0_83112628();
ts4_word ts4l_if_call_seq_u32_off0_8311BB58();
ts4_word ts4l_if_call_seq_u32_off0_83201D50();
ts4_word ts4l_if_get_u32_off0_831F44D0();
ts4_word ts4l_if_get_u32_off0_831F4520();
ts4_word ts4l_if_tail_fn_83413AE8_8340D830();
ts4_word ts4l_import_DbgPrint_83517648();
ts4_word ts4l_import_KeBugCheck_83517688();
ts4_word ts4l_import_KeGetCurrentProcessType_835173B8();
ts4_word ts4l_import_RtlEnterCriticalSection_835173A8();
ts4_word ts4l_import_RtlLeaveCriticalSection_835173C8();
ts4_word ts4l_import_XamUserCheckPrivilege_83516E78();
ts4_word ts4l_import_sprintf_83517628();
ts4_word ts4l_import_vsprintf_83517958();
ts4_word ts4l_interlocked_831411B0();
ts4_word ts4l_loop_get_u32_off8_8320C2A8();
ts4_word ts4l_msg_ctor_40_831147E8();
ts4_word ts4l_msg_ctor_5_83123220();
ts4_word ts4l_msg_ctor_83114570();
ts4_word ts4l_msg_ctor_831232B8();
ts4_word ts4l_msg_ctor_8321B990();
ts4_word ts4l_msg_write_8321B9C8(ts4_word, ts4_word, float);
ts4_word ts4l_notify_8314E490();
ts4_word ts4l_pool1_clear_831889C8();
ts4_word ts4l_pool_free_831883E0();
ts4_word ts4l_pool_release_8319D868();
ts4_word ts4l_pool_release_831F45E8();
ts4_word ts4l_pool_unmark_8328A398();
ts4_word ts4l_signal_events_8329FF70();

/* Loader_DLL.xex 0x830A37A0: if_set u32@0x0, u32@0x4, u32@0x8, u32@0x4, u32@0x0, fn_830A45E0 */
void ts4l_if_set_u32_off0_830A37A0(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    if ((ts4_word)a0 == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    fn_830A45E0((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 0)), (ts4_word)t1);
    return;
}

/* Loader_DLL.xex 0x830A7958: get u32@0x0, interlocked_inc, u32@0x0, u32@0x0 */
void ts4l_get_u32_off0_830A7958(ts4_word a0, ts4_word a1)
{
    _InterlockedIncrement((volatile long *)(ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 0)) + 60)));
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0));
    return;
}

/* Loader_DLL.xex 0x830A9EC0: if_atomic interlocked_dec, u32@0xc, u32@0xc, ts4l_if_call_seq_KeGetCurrentProcessType_830BBB98, u32@0x4, ts4l_if_tail_fn_83413AE8_8340D830 */
ts4_word ts4l_if_atomic_interlocked_dec_830A9EC0(ts4_word a0)
{
    ts4_word p9;
    int t1;
    ts4_word t3;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)(a0));
    p9 = (ts4_word)t1;
    if ((int)t1 == 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        if ((ts4_word)t3 != 0) {
            ts4l_if_call_seq_KeGetCurrentProcessType_830BBB98((ts4_word)t3);
        }
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)(2977955840));
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)a0, (ts4_word)(612368384));
        p9 = (ts4_word)0;
    }
    return p9;
}

/* Loader_DLL.xex 0x830A9F40: get u32@0x0, interlocked_inc, u32@0x0, u32@0x0 */
void ts4l_get_u32_off0_830A9F40(ts4_word a0, ts4_word a1)
{
    _InterlockedIncrement((volatile long *)(ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a0) + 0)) + 60)));
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0));
    return;
}

/* Loader_DLL.xex 0x830AAAE8: if_atomic interlocked_dec, u8@0x2ac0, u8@0x2ac0, fn_8340D860, fn_830CB240, u32@-0x4 */
ts4_word ts4l_if_atomic_interlocked_dec_830AAAE8(ts4_word a0)
{
    int t1;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 60)));
    if ((int)t1 == 0) {
        *(unsigned char *)((char *)(ts4_word)(a0) + 10944) = (unsigned char)((*(unsigned char *)((char *)(ts4_word)(a0) + 10944)) | 16);
        fn_8340D860();
        fn_830CB240((ts4_word)a0);
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + -4)), (ts4_word)(612368384));
    }
    return t1;
}

/* Loader_DLL.xex 0x830ABF80: if_addr lbl_83086A40 */
ts4_word ts4l_if_addr_lbl_83086A40_830ABF80(int a0)
{
    if ((int)a0 == (int)((673710080) | 323) || (int)a0 == (int)((673710080) | 67)) {
        return 15;
    }
    return (*(unsigned char *)((char *)(ts4_word)(((a0 & 0x3f) << 1)) + ((ts4_word)lbl_83086A40 + 1)));
}


/* Loader_DLL.xex 0x830AF1B8: if_atomic interlocked_dec, u32@0x0, u32@0x0, u32@0x18, ts4l_if_atomic_interlocked_dec_830AF1B8, ts4l_gres_release_830AE870 */
ts4_word ts4l_if_atomic_interlocked_dec_830AF1B8(ts4_word a0)
{
    ts4_word p9;
    ts4_word t1;
    ts4_word t3;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 4)));
    p9 = (ts4_word)t1;
    if ((ts4_word)t1 == 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_word)(t3 & 0xf) == 4) {
            if ((int)(t3 & 0x40000000) != 0) {
                ((ts4_word (*)())ts4l_if_atomic_interlocked_dec_830AF1B8)((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24)));
            }
        }
        ts4l_gres_release_830AE870((ts4_word)a0);
        p9 = (ts4_word)0;
    }
    return p9;
}

/* Loader_DLL.xex 0x830B13C8: get lbl_83084840 */
ts4_word ts4l_get_lbl_83084840_830B13C8(ts4_word a0)
{
    float t1;
    float t2;

    t1 = *(float *)((char *)(ts4_word)(a0) + 10500);
    t2 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 372);
    return (ts4_word)(((t1 * t2) + (*(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 36))));
}

/* Loader_DLL.xex 0x830B1B68: get  */
ts4_word ts4l_get_830B1B68(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 10836));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B1D28: get  */
ts4_word ts4l_get_830B1D28(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 12068));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B1D80: get  */
ts4_word ts4l_get_830B1D80(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 12072));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B1DD8: get  */
ts4_word ts4l_get_830B1DD8(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 12076));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B25B8: get  */
ts4_word ts4l_get_830B25B8(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 10624));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B25F0: get  */
ts4_word ts4l_get_830B25F0(ts4_word a0)
{
    ts4_word locm10[1];
    ts4_word t2;

    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a0) + 10620));
    t2 = locm10[0];
    return t2;
}

/* Loader_DLL.xex 0x830B34F0: get  */
void ts4l_get_830B34F0(ts4_word a0, ts4_word a1)
{
    *(ts4_word *)(ts4_word)(a1) = (ts4_word)((*(float *)((char *)(ts4_word)(a0) + 12824)));
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)((*(float *)((char *)(ts4_word)(a0) + 12828)));
    *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)((*(float *)((char *)(ts4_word)(a0) + 12832)));
    *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)((*(float *)((char *)(ts4_word)(a0) + 12836)));
    *(float *)((char *)(ts4_word)(a1) + 16) = (*(float *)((char *)(ts4_word)(a0) + 12840));
    *(float *)((char *)(ts4_word)(a1) + 20) = (*(float *)((char *)(ts4_word)(a0) + 12844));
    return;
}

/* Loader_DLL.xex 0x830B4A60: fn  */
__vector4 ts4l_fn_830B4A60(void)
{
    __vector4 vv1;

    vv1 = __vspltisw(0);
    return vv1;
}

/* Loader_DLL.xex 0x830B4A68: fn  */
__vector4 ts4l_fn_830B4A68(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vspltw(vp1, 0);
    return vv1;
}

/* Loader_DLL.xex 0x830B4A70: fn  */
__vector4 ts4l_fn_830B4A70(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vspltw(vp1, 1);
    return vv1;
}

/* Loader_DLL.xex 0x830B4A78: fn  */
__vector4 ts4l_fn_830B4A78(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vspltw(vp1, 2);
    return vv1;
}

/* Loader_DLL.xex 0x830B4A80: fn  */
__vector4 ts4l_fn_830B4A80(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vspltw(vp1, 3);
    return vv1;
}

/* Loader_DLL.xex 0x830B4A88: fn  */
__vector4 ts4l_fn_830B4A88(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vsubfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830B61D8: fn  */
void ts4l_fn_830B61D8(ts4_word a0, __vector4 vp1)
{
    __stvlx(vp1, (void *)(a0), 0);
    __stvrx(vp1, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830B6208: fn  */
__vector4 ts4l_fn_830B6208(float f1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = __lvlx((void *)((ts4_word)&f1), 0);
    vv2 = __vspltw(vv1, 0);
    return vv2;
}

/* Loader_DLL.xex 0x830B6280: set  */
__vector4 ts4l_set_830B6280(ts4_word a0, ts4_word a1, __vector4 vp1)
{
    __vector4 vv1;
    ts4_word locm10[4];

    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vp1;
    *(ts4_word *)((char *)(ts4_word)((a1 << 2)) + (ts4_word)&locm10[0]) = (ts4_word)a0;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    return vv1;
}

/* Loader_DLL.xex 0x830B62A0: fn  */
__vector4 ts4l_fn_830B62A0(__vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;

    vv1 = __vsel(vp1, vp2, vp3);
    return vv1;
}

/* Loader_DLL.xex 0x830B62A8: fn  */
__vector4 ts4l_fn_830B62A8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vcmpgtfp(vp2, vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830B62B0: fn  */
__vector4 ts4l_fn_830B62B0(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vrfin(vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830B62B8: fn  */
__vector4 ts4l_fn_830B62B8(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vrfiz(vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830B62C0: fn  */
__vector4 ts4l_fn_830B62C0(__vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = __vmaxfp(vp2, vp1);
    vv2 = __vminfp(vp3, vv1);
    return vv2;
}

/* Loader_DLL.xex 0x830B62D8: fn  */
__vector4 ts4l_fn_830B62D8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmulfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830B62E0: fn  */
__vector4 ts4l_fn_830B62E0(__vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;

    vv1 = __vmaddfp(vp1, vp2, vp3);
    return vv1;
}

/* Loader_DLL.xex 0x830B62E8: fn  */
__vector4 ts4l_fn_830B62E8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmulfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830B83B0: fn  */
__vector4 ts4l_fn_830B83B0(float f1, float f2, float f3, float f4)
{
    __vector4 vv1;
    ts4_word locm10[4];

    *(float *)((char *)locm10 + 0) = f1;
    *(float *)((char *)locm10 + 4) = f2;
    *(float *)((char *)locm10 + 8) = f3;
    *(float *)((char *)locm10 + 12) = f4;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    return vv1;
}

/* Loader_DLL.xex 0x830B8400: fn  */
ts4_word ts4l_fn_830B8400(void)
{
    ts4_u64 t1;

    t1 = __mftb();
    return (t1 & 0xffffffff);
}

/* Loader_DLL.xex 0x830B9960: if_fn  */
ts4_word ts4l_if_fn_830B9960(ts4_word a0)
{
    if ((ts4_word)a0 < (ts4_word)(536870912)) {
        return (a0 - 1073741824);
    }
    return (a0 - 1090519040);
}

/* Loader_DLL.xex 0x830B9BE8: if_get u32@0x4, u32@0xc, u32@0x0, u32@0xc, u32@0x0, u32@0x10 */
void ts4l_if_get_u32_off4_830B9BE8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;
    ts4_word t2;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)((((((t2) >> 20) + 512) & 0x1000) + (t2 & 0x1fffffff)) - 1073741824);
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 12))) + 0) = (ts4_word)(3221225472);
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    return;
}

/* Loader_DLL.xex 0x830BBA38: if_call_seq u32@0x3b24, u32@0x30, fn_830BB150, u32@0x2a90, u32@0x2a9c, u32@0x0 */
ts4_word ts4l_if_call_seq_u32_off3b24_830BBA38(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 15140);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
    if ((ts4_word)t2 != (ts4_word)(t1 + -4)) {
        fn_830BB150((ts4_word)a0);
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 10896);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 10908);
    return (!((ts4_word)(t6 - (*(ts4_word *)((char *)(ts4_word)(t5) + 0))) <= 2));
}

/* Loader_DLL.xex 0x830BC3E8: if_get u32@0x0 */
ts4_word ts4l_if_get_u32_off0_830BC3E8(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_word)t1 == 0) {
        return 0;
    }
    return ((((((t1) >> 20) + 512) & 0x1000) + (t1 & 0x1fffffff)) - 1073741824);
}

/* Loader_DLL.xex 0x830C4D80: loop_get u32@0x50, u32@0x70, u32@0x6c, u32@0x4, u32@0x0, u32@0x0 */
ts4_word ts4l_loop_get_u32_off50_830C4D80(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word lv6;
    ts4_word p15;
    int t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t7;
    ts4_word t8;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 80);
    if ((int)t1 < 0) {
        return 0;
    }
    if ((ts4_word)a2 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 112);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 108);
        lv6 = (ts4_word)t3;
        while ((ts4_word)lv6 < (ts4_word)((t2 << 3) + t3)) {
            t7 = *(ts4_word *)((char *)(ts4_word)(lv6) + 4);
            if ((ts4_word)((1 << ((t7 >> 12) & 0xf)) & 24702) != 0) {
                if ((int)(t7 & 0x800) == 0) {
                    t8 = *(ts4_word *)((char *)(ts4_word)(lv6) + 0);
                    if ((ts4_word)(t8 & 0xfff) <= (ts4_word)a1 && (ts4_word)a1 < (ts4_word)(((t8 >> 12) & 0x7) + (t8 & 0xfff))) {
                        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)((((1 << ((a1 - (t8 & 0xfff)) << 1)) & ((t8) >> 16)) & 0xfff) != 0);
                        break;
                    }
                }
            }
            p15 = (ts4_word)(lv6 + 8);
            lv6 = p15;
        }
    }
    return ((*(ts4_word *)((char *)(ts4_word)(a0) + 96)) + ((int)a1 * 12));
}

/* Loader_DLL.xex 0x830C5068: if_get u32@0x0, u32@0x0 */
void ts4l_if_get_u32_off0_830C5068(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word t1;

    (void)a2;
    (void)a3;
    if ((int)(a0 & 0xff) != 0) {
        return;
    }
    if ((int)(a1 & 0xff) != 0) {
        return;
    }
    t1 = *(ts4_word *)((char *)(ts4_word)(a4) + 0);
    if ((int)(t1 & 0x8000) == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)((t1 & 0xffffffc0) | ((*(ts4_word *)((char *)(ts4_word)(((t1 & 0x3f) << 2)) + a5)) & 0x3f));
    return;
}

/* Loader_DLL.xex 0x830C7830: if_atomic interlocked_dec, fn_830C7758, ts4l_if_tail_fn_83413AE8_8340D830 */
ts4_word ts4l_if_atomic_interlocked_dec_830C7830(ts4_word a0)
{
    int t1;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 19888)));
    if ((int)t1 == 0) {
        fn_830C7758((ts4_word)a0);
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)a0, (ts4_word)(612368384));
    }
    return t1;
}

/* Loader_DLL.xex 0x830CAE80: call_seq u32@0x3c, u64@-0x8e0, u64@0x2a80, fn_8340D860, u32@0x2a88, ts4l_import_KeGetCurrentProcessType_835173B8 */
ts4_word ts4l_call_seq_u32_off3c_830CAE80(ts4_word a0)
{
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;

    *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)1;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 10880) = (ts4_u64)(*(ts4_u64 *)((char *)(ts4_word)((2203254784)) + -2272));
    t2 = fn_8340D860();
    *(ts4_word *)((char *)(ts4_word)(a0) + 10888) = (ts4_word)t2;
    t3 = ts4l_import_KeGetCurrentProcessType_835173B8((ts4_word)t2);
    *(ts4_word *)((char *)(ts4_word)(a0) + 10892) = (ts4_word)((t3 + -2) == 0);
    t4 = fn_8340D710((ts4_word)4800, (ts4_word)(3045064704));
    *(ts4_word *)((char *)(ts4_word)(a0) + 16944) = (ts4_word)t4;
    return (t4 != 0);
}

/* Loader_DLL.xex 0x830CD660: if_get u32@0x0, u32@0x0 */
ts4_word ts4l_if_get_u32_off0_830CD660(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    if ((ts4_word)t1 < (ts4_word)t2) {
        return -1;
    }
    return ((ts4_word)t2 < (ts4_word)t1);
}

/* Loader_DLL.xex 0x830D09A0: if_call_seq u32@0x78, u32@0x74, u32@0x90, u32@0x74, u32@0x70, u32@0x90 */
void ts4l_if_call_seq_u32_off78_830D09A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t9;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 120);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 116);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 144);
    *(ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)(t2 + a0);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 112);
    *(ts4_word *)((char *)(ts4_word)(a0) + 144) = (ts4_word)(t3 + a0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)(t4 + a0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)(((((((a2) >> 20) + 512) & 0x1000) + (a2 & 0x1fffffff)) + t1) - 1073741824);
    t5 = *(ts4_word *)((char *)(ts4_word)((t4 + a0)) + 4);
    if ((ts4_word)t5 == 0) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)0;
    }
    fn_830CCE60((ts4_word)a0, (ts4_word)a2, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 152)));
    fn_830CCCF0((ts4_word)a0, (ts4_word)a2, (ts4_word)(((((((a2) >> 20) + 512) & 0x1000) + (a2 & 0x1fffffff)) + t1) - 1073741824));
    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 108);
    *(ts4_word *)((char *)(ts4_word)(a0) + 152) = (ts4_word)a2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 148) = (ts4_word)a3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 156) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)((((1 << 2) | (1 >> 30)) & 0xf) | (((((a1 << 14) | (a1 >> 18)) & 0x4000) | (t9 & 0xffffbfff)) & 0xfffffff0));
    return;
}

/* Loader_DLL.xex 0x830D2D00: if_call_seq lbl_83086AD8, fn_833E10B0 */
float ts4l_if_call_seq_lbl_83086AD8_830D2D00(float f1, float f2, int a2)
{
    float pf2;
    double t3;

    pf2 = f2;
    if ((int)a2 == 0) {
        pf2 = ((*(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 20)) / f2);
    }
    t3 = fn_833E10B0(f1, pf2);
    return ((float)t3);
}

/* Loader_DLL.xex 0x830D34A8: if_get u32@0x28, ts4l_import_KeBugCheck_83517688 */
void ts4l_if_get_u32_off28_830D34A8(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    if ((ts4_word)a0 != 0) {
        return;
    }
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 40);
    if ((int)(t1 & 0x10) == 0) {
        return;
    }
    ts4l_import_KeBugCheck_83517688((ts4_word)245);
    return;
}

/* Loader_DLL.xex 0x830D34C8: if_get u32@0x368, ts4l_import_KeBugCheck_83517688 */
void ts4l_if_get_u32_off368_830D34C8(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    if ((ts4_word)a0 != 0) {
        return;
    }
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 872);
    if ((int)(t1 & 0x10) == 0) {
        return;
    }
    ts4l_import_KeBugCheck_83517688((ts4_word)245);
    return;
}

/* Loader_DLL.xex 0x830D35A0: loop_addr lbl_83544FC8, interlocked_inc */
ts4_word ts4l_loop_addr_lbl_83544FC8_830D35A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word lv2;
    ts4_word p4;
    ts4_word p5;
    ts4_word t3;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    lv2 = (ts4_word)a0;
    do {
        t3 = _InterlockedIncrement((volatile long *)(ts4_word)((ts4_word)lbl_83544FC8));
        p4 = (ts4_word)(t3 + 1);
        p5 = (ts4_word)t3;
        lv2 = p5;
    } while ((ts4_word)p4 < 2);
    return lv2;
}

/* Loader_DLL.xex 0x830D5D70: fn  */
__vector4 ts4l_fn_830D5D70(__vector4 vp1)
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

    vv1 = __vspltisw(1);
    vv2 = __vrsqrtefp(vp1);
    vv3 = __vcfsx(vv1, 1);
    vv4 = __vmulfp(vv2, vv2);
    vv5 = __vcmpeqfp(vv2, vv2);
    vv6 = __vmulfp(vp1, vv3);
    vv7 = __vnmsubfp(vv6, vv4, vv3);
    vv8 = __vmaddfp(vv2, vv7, vv2);
    vv9 = __vcmpeqfp(vv7, vv7);
    vv10 = __vmulfp(vp1, vv8);
    vv11 = __vxor(vv9, vv5);
    vv12 = __vsel(vv10, vp1, vv11);
    return vv12;
}

/* Loader_DLL.xex 0x830D6348: addr lbl_83086AD8 */
float ts4l_addr_lbl_83086AD8_830D6348(float f1)
{
    __vector4 vv1;
    __vector4 vv2;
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
    ts4_word locm10[4];
    float t3;

    vv1 = __vspltisw(1);
    *(float *)((char *)locm10 + 0) = f1;
    vv2 = __vcfsx(vv1, 1);
    t3 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 16);
    *(float *)((char *)locm10 + 4) = t3;
    *(float *)((char *)locm10 + 8) = t3;
    *(float *)((char *)locm10 + 12) = t3;
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv5 = __vrsqrtefp(vv4);
    vv6 = __vmulfp(vv4, vv2);
    vv7 = __vmulfp(vv5, vv5);
    vv8 = __vcmpeqfp(vv5, vv5);
    vv9 = __vnmsubfp(vv6, vv7, vv2);
    vv10 = __vmaddfp(vv5, vv9, vv5);
    vv11 = __vcmpeqfp(vv9, vv9);
    vv12 = __vmulfp(vv4, vv10);
    vv13 = __vxor(vv11, vv8);
    vv14 = __vsel(vv12, vv4, vv13);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv14;
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x830D7E80: fn  */
void ts4l_fn_830D7E80(ts4_word a0, __vector4 vp1)
{
    __stvlx(vp1, (void *)(a0), 0);
    __stvrx(vp1, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830D9CF0: if_addr lbl_83544969, u8@0x2, u8@0x5e7c, u8@-0x1, u8@-0x1, u8@0x0 */
ts4_word ts4l_if_addr_lbl_83544969_830D9CF0(ts4_word a0, ts4_word a1)
{
    ts4_word p8;
    ts4_word p10;
    ts4_word p22;
    ts4_word p25;
    ts4_word p26;
    ts4_word p27;
    ts4_word p28;
    ts4_word loc50[66];
    unsigned char t1;
    unsigned char t2;
    ts4_word t11;
    ts4_word t12;
    ts4_word t14;
    ts4_word t23;
    ts4_word t24;
    ts4_word t19;
    ts4_word t21;
    unsigned char t4;
    ts4_word t9;
    unsigned char t6;
    ts4_word t7;

    t1 = *(unsigned char *)((char *)(ts4_word)((ts4_word)lbl_83544969) + 2);
    p28 = (ts4_word)a0;
    if ((ts4_word)t1 != 0) {
        t2 = *(unsigned char *)((char *)(ts4_word)(a0) + 24188);
        if ((int)(t2 & 0x10) == 0) {
            t11 = fn_830D8CA8((ts4_word)a0, (ts4_word)a1);
            t12 = ts4l_import_sprintf_83517628((ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)lbl_83088FD0, (ts4_word)(ts4_word)lbl_83088FB0, (ts4_word)((t11 == 0) ? ((2147483648) | 16389) : 0));
            t14 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)__imp_KeCertMonitorData)) + 0);
            if ((ts4_word)t14 != 0) {
                t23 = *(ts4_word *)((char *)(ts4_word)(t14) + 0);
                p25 = (ts4_word)t12;
                if ((ts4_word)t23 != 0) {
                    t24 = ((ts4_word (*)(ts4_word, ts4_word))(t23))((ts4_word)27, (ts4_word)(ts4_word)&loc50[0]);
                    p25 = (ts4_word)t24;
                }
                p26 = (ts4_word)p25;
            } else {
                t19 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)__imp_KeDebugMonitorData)) + 0);
                p22 = (ts4_word)t12;
                if ((ts4_word)t19 != 0) {
                    t21 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t19) + 24))))((ts4_word)27, (ts4_word)(ts4_word)&loc50[0]);
                    p22 = (ts4_word)t21;
                }
                p26 = (ts4_word)p22;
            }
            p27 = (ts4_word)p26;
        } else {
            t4 = *(unsigned char *)((char *)(ts4_word)((ts4_word)lbl_83544969) + -1);
            if ((ts4_word)t4 != 0) {
                t9 = fn_830D9018((ts4_word)a0);
                p10 = (ts4_word)t9;
            } else {
                t6 = *(unsigned char *)((char *)(ts4_word)((ts4_word)lbl_83544969) + 0);
                p8 = (ts4_word)a0;
                if ((ts4_word)t6 != 0) {
                    t7 = fn_830D9428((ts4_word)a0, (ts4_word)a1);
                    p8 = (ts4_word)t7;
                }
                p10 = (ts4_word)p8;
            }
            p27 = (ts4_word)p10;
        }
        p28 = (ts4_word)p27;
    }
    return p28;
}

/* Loader_DLL.xex 0x830E07E8: loop_call_seq u32@0x0, ts4_tailcall_fn_83415B08_8340CE90 */
void ts4l_loop_call_seq_u32_off0_830E07E8(ts4_word a0, ts4_word a1, ts4_word a2, int a3)
{
    ts4_word t2;

    do {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_word)(t2 & a1) > (ts4_word)(a1 & a2)) {
            if (((int)a3 == 4 || (int)a3 == 5) || (int)a3 == 6) {
                return;
            }
        }
        if ((ts4_word)(t2 & a1) == (ts4_word)(a1 & a2)) {
            if (((int)a3 == 5 || (int)a3 == 2) || (int)a3 == 3) {
                return;
            }
        }
        if ((ts4_word)(t2 & a1) < (ts4_word)(a1 & a2)) {
            if (((int)a3 == 2 || (int)a3 == 1) || (int)a3 == 4) {
                return;
            }
        }
        ts4_tailcall_fn_83415B08_8340CE90((ts4_word)1);
    } while (1);
}

/* Loader_DLL.xex 0x830E3398: fn  */
__vector4 ts4l_fn_830E3398(void)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = __vspltisw(0);
    vv2 = __vupkd3d(vv1, 0);
    return vv2;
}

/* Loader_DLL.xex 0x830E33C8: fn  */
__vector4 ts4l_fn_830E33C8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vcmpgefp(vp2, vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830E33E0: fn  */
__vector4 ts4l_fn_830E33E0(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vaddfp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830E33E8: fn  */
__vector4 ts4l_fn_830E33E8(__vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;

    vv1 = __vnmsubfp(vp1, vp2, vp3);
    return vv1;
}

/* Loader_DLL.xex 0x830E33F0: fn  */
__vector4 ts4l_fn_830E33F0(__vector4 vp1)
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

    vv1 = __vspltisw(0);
    vv2 = __vrefp(vp1);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __vspltw(vv3, 3);
    vv5 = __vnmsubfp(vp1, vv2, vv4);
    vv6 = __vmaddfp(vv2, vv5, vv2);
    vv7 = __vnmsubfp(vp1, vv6, vv4);
    vv8 = __vcmpeqfp(vv6, vv6);
    vv9 = __vmaddfp(vv6, vv7, vv6);
    vv10 = __vsel(vv2, vv9, vv8);
    return vv10;
}

/* Loader_DLL.xex 0x830E3420: fn  */
__vector4 ts4l_fn_830E3420(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;

    vv1 = __vspltisw(1);
    vv2 = __vrsqrtefp(vp1);
    vv3 = __vcfsx(vv1, 1);
    vv4 = __vmulfp(vv2, vv2);
    vv5 = __vmulfp(vp1, vv3);
    vv6 = __vnmsubfp(vv5, vv4, vv3);
    vv7 = __vmaddfp(vv2, vv6, vv2);
    return vv7;
}

/* Loader_DLL.xex 0x830E3440: addr lbl_83086220, lbl_830860E0, lbl_830860D0, lbl_830860F0 */
__vector4 ts4l_addr_lbl_83086220_830E3440(__vector4 vp1)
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
    __vector4 vv15;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv18;
    __vector4 vv19;
    __vector4 vv20;
    __vector4 vv21;
    __vector4 vv22;
    __vector4 vv23;
    __vector4 vv24;
    __vector4 vv25;
    __vector4 vv26;
    __vector4 vv27;
    __vector4 vv28;
    __vector4 vv29;
    __vector4 vv30;
    __vector4 vv31;
    __vector4 vv32;
    __vector4 vv33;
    __vector4 vv34;
    __vector4 vv35;
    __vector4 vv36;
    __vector4 vv37;
    __vector4 vv38;
    __vector4 vv39;
    __vector4 vv40;
    __vector4 vv41;
    __vector4 vv42;
    __vector4 vv43;

    vv1 = *(__vector4 *)((ts4_word)((ts4_word)lbl_83086220));
    vv2 = __vspltw(vv1, 3);
    vv3 = __vspltw(vv1, 1);
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830860E0));
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830860D0));
    vv6 = __vspltw(vv4, 0);
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830860F0));
    vv8 = __vmulfp(vp1, vv2);
    vv9 = __vspltw(vv4, 1);
    vv10 = __vspltw(vv4, 2);
    vv11 = __vspltw(vv4, 3);
    vv12 = __vspltw(vv5, 1);
    vv13 = __vspltw(vv5, 2);
    vv14 = __vspltw(vv5, 3);
    vv15 = __vspltw(vv7, 0);
    vv16 = __vspltw(vv7, 1);
    vv17 = __vspltw(vv7, 2);
    vv18 = __vspltw(vv7, 3);
    vv19 = __vrfin(vv8);
    vv20 = __vnmsubfp(vv3, vv19, vp1);
    vv21 = __vmulfp(vv20, vv20);
    vv22 = __vmulfp(vv21, vv20);
    vv23 = __vmulfp(vv22, vv21);
    vv24 = __vmaddfp(vv12, vv22, vv20);
    vv25 = __vmulfp(vv23, vv21);
    vv26 = __vmaddfp(vv13, vv23, vv24);
    vv27 = __vmulfp(vv25, vv21);
    vv28 = __vmaddfp(vv14, vv25, vv26);
    vv29 = __vmulfp(vv27, vv21);
    vv30 = __vmaddfp(vv6, vv27, vv28);
    vv31 = __vmulfp(vv29, vv21);
    vv32 = __vmaddfp(vv9, vv29, vv30);
    vv33 = __vmulfp(vv31, vv21);
    vv34 = __vmaddfp(vv10, vv31, vv32);
    vv35 = __vmulfp(vv33, vv21);
    vv36 = __vmaddfp(vv11, vv33, vv34);
    vv37 = __vmulfp(vv35, vv21);
    vv38 = __vmaddfp(vv15, vv35, vv36);
    vv39 = __vmulfp(vv37, vv21);
    vv40 = __vmaddfp(vv16, vv37, vv38);
    vv41 = __vmulfp(vv39, vv21);
    vv42 = __vmaddfp(vv17, vv39, vv40);
    vv43 = __vmaddfp(vv18, vv41, vv42);
    return vv43;
}

/* Loader_DLL.xex 0x830E3D58: fn  */
__vector4 ts4l_fn_830E3D58(float f1, float f2, __vector4 vp1, __vector4 vp2, __vector4 vp3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    ts4_word locm20[4];
    ts4_word locm10[4];

    *(float *)((char *)locm20 + 12) = f2;
    *(float *)((char *)locm20 + 8) = f2;
    vv1 = __vsubfp(vp2, vp1);
    *(float *)((char *)locm20 + 4) = f2;
    *(float *)((char *)locm20 + 0) = f2;
    vv2 = __vsubfp(vp3, vp1);
    *(float *)((char *)locm10 + 12) = f1;
    vv3 = *(__vector4 *)((ts4_word)((ts4_word)&locm20[0]));
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv5 = __vmaddfp(vv1, vv4, vp1);
    vv6 = __vmaddfp(vv2, vv3, vv5);
    return vv6;
}

/* Loader_DLL.xex 0x830E40B8: fn  */
__vector4 ts4l_fn_830E40B8(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmsum3fp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830E40C0: fn  */
__vector4 ts4l_fn_830E40C0(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vmsum3fp(vp1, vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830E40C8: fn  */
__vector4 ts4l_fn_830E40C8(__vector4 vp1)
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

    vv1 = __vmsum3fp(vp1, vp1);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(0);
    vv4 = __vcfsx(vv2, 1);
    vv5 = __vrsqrtefp(vv1);
    vv6 = __vmulfp(vv1, vv4);
    vv7 = __vcmpeqfp(vv1, vv3);
    vv8 = __vmulfp(vv5, vv5);
    vv9 = __vnmsubfp(vv6, vv8, vv4);
    vv10 = __vmaddfp(vv5, vv9, vv5);
    vv11 = __vmulfp(vv1, vv10);
    vv12 = __vsel(vv11, vv1, vv7);
    return vv12;
}

/* Loader_DLL.xex 0x830E4B00: fn  */
__vector4 ts4l_fn_830E4B00(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;

    vv1 = __vmsum4fp(vp1, vp2);
    return vv1;
}

/* Loader_DLL.xex 0x830E4B08: fn  */
__vector4 ts4l_fn_830E4B08(__vector4 vp1, __vector4 vp2, __vector4 vp3)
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
    __vector4 vv15;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv18;
    __vector4 vv19;
    __vector4 vv20;
    __vector4 vv21;
    __vector4 vv22;
    __vector4 vv23;
    __vector4 vv24;

    vv1 = __vpermwi(vp3, 237);
    vv2 = __vpermwi(vp2, 182);
    vv3 = __vpermwi(vp3, 204);
    vv4 = __vpermwi(vp3, 182);
    vv5 = __vpermwi(vp2, 237);
    vv6 = __vmulfp(vv2, vv1);
    vv7 = __vpermwi(vp2, 114);
    vv8 = __vpermwi(vp1, 64);
    vv9 = __vpermwi(vp3, 114);
    vv10 = __vpermwi(vp2, 204);
    vv11 = __vmulfp(vv7, vv3);
    vv12 = __vpermwi(vp3, 132);
    vv13 = __vpermwi(vp2, 97);
    vv14 = __vpermwi(vp1, 165);
    vv15 = __vpermwi(vp3, 97);
    vv16 = __vpermwi(vp2, 132);
    vv17 = __vmulfp(vv13, vv12);
    vv18 = __vpermwi(vp1, 254);
    vv19 = __vnmsubfp(vv5, vv4, vv6);
    vv20 = __vnmsubfp(vv10, vv9, vv11);
    vv21 = __vnmsubfp(vv16, vv15, vv17);
    vv22 = __vmulfp(vv8, vv19);
    vv23 = __vnmsubfp(vv14, vv20, vv22);
    vv24 = __vmaddfp(vv18, vv21, vv23);
    return vv24;
}

/* Loader_DLL.xex 0x830E4B70: fn  */
__vector4 ts4l_fn_830E4B70(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vmsum4fp(vp1, vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830E51F0: fn  */
void ts4l_fn_830E51F0(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;

    vv1 = __vspltisw(0);
    vv2 = __vupkd3d(vv1, 1);
    vv3 = __vpermwi(vv2, 234);
    vv4 = __vpermwi(vv2, 186);
    vv5 = __vpermwi(vv2, 174);
    vv6 = __vpermwi(vv2, 171);
    *(__vector4 *)((ts4_word)(a0)) = vv3;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv4;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv5;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv6;
    return;
}

/* Loader_DLL.xex 0x830E5228: get  */
void ts4l_get_830E5228(ts4_word a0, float f1, float f2, float f3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    ts4_word locm10[4];

    vv1 = __vspltisw(0);
    *(float *)((char *)locm10 + 0) = f1;
    *(float *)((char *)locm10 + 4) = f2;
    *(float *)((char *)locm10 + 8) = f3;
    vv2 = __vupkd3d(vv1, 1);
    *(float *)((char *)locm10 + 12) = (*(float *)lbl_830009E0);
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv4;
    vv5 = __vpermwi(vv2, 174);
    vv6 = __vpermwi(vv2, 186);
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv5;
    vv7 = __vpermwi(vv2, 234);
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv6;
    *(__vector4 *)((ts4_word)(a0)) = vv7;
    return;
}

/* Loader_DLL.xex 0x830E5280: fn  */
void ts4l_fn_830E5280(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;

    vv1 = __vspltisw(0);
    vv2 = __vupkd3d(vv1, 1);
    vv3 = __vpermwi(vv2, 234);
    vv4 = __vpermwi(vv2, 186);
    vv5 = __vpermwi(vv2, 174);
    vv6 = __vrlimi(vv2, vp1, 14, 0);
    *(__vector4 *)((ts4_word)(a0)) = vv3;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv4;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv5;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv6;
    return;
}

/* Loader_DLL.xex 0x830E5420: fn  */
void ts4l_fn_830E5420(ts4_word a0, __vector4 vp1)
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
    __vector4 vv15;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv18;
    __vector4 vv19;
    __vector4 vv20;
    __vector4 vv21;
    __vector4 vv22;
    __vector4 vv23;
    __vector4 vv24;
    __vector4 vv25;
    __vector4 vv26;
    __vector4 vv27;
    __vector4 vv28;

    vv1 = __vmsum3fp(vp1, vp1);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(-2);
    vv4 = __vspltisw(0);
    vv5 = __vcfsx(vv2, 1);
    vv6 = __vcfsx(vv3, 0);
    vv7 = __vupkd3d(vv4, 1);
    vv8 = __vrlimi(vv4, vp1, 14, 0);
    vv9 = __vpermwi(vv7, 234);
    vv10 = __vpermwi(vv7, 186);
    vv11 = __vpermwi(vv7, 174);
    vv12 = __vpermwi(vv7, 171);
    vv13 = __vrsqrtefp(vv1);
    vv14 = __vmulfp(vv1, vv5);
    vv15 = __vmulfp(vv8, vv6);
    vv16 = __vmulfp(vv13, vv13);
    vv17 = __vnmsubfp(vv14, vv16, vv5);
    vv18 = __vmaddfp(vv13, vv17, vv13);
    vv19 = __vmulfp(vp1, vv18);
    vv20 = __vmulfp(vv15, vv18);
    vv21 = __vspltw(vv19, 0);
    vv22 = __vspltw(vv19, 1);
    vv23 = __vspltw(vv19, 2);
    vv24 = __vspltw(vv19, 3);
    vv25 = __vmaddfp(vv21, vv20, vv9);
    vv26 = __vmaddfp(vv22, vv20, vv10);
    vv27 = __vmaddfp(vv23, vv20, vv11);
    vv28 = __vmaddfp(vv24, vv20, vv12);
    *(__vector4 *)((ts4_word)(a0)) = vv25;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv26;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv27;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv28;
    return;
}

/* Loader_DLL.xex 0x830E5B28: fn  */
void ts4l_fn_830E5B28(ts4_word a0, ts4_word a1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a0)) = vv1;
    vv2 = *(__vector4 *)((ts4_word)(a1 + 16));
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv2;
    vv3 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)(a1 + 48));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv4;
    return;
}

/* Loader_DLL.xex 0x830E5BB0: fn  */
__vector4 ts4l_fn_830E5BB0(__vector4 vp1)
{
    __vector4 vv1;

    vv1 = __vmsum4fp(vp1, vp1);
    return vv1;
}

/* Loader_DLL.xex 0x830E7DC0: fn  */
__vector4 ts4l_fn_830E7DC0(void)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __vspltisw(0);
    vv2 = __vupkd3d(vv1, 1);
    vv3 = __vpermwi(vv2, 171);
    return vv3;
}

/* Loader_DLL.xex 0x830E8408: fn  */
__vector4 ts4l_fn_830E8408(float f1, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    ts4_word locm10[4];

    vv1 = __vspltisw(1);
    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    vv2 = __vcfsx(vv1, 1);
    *(float *)((char *)locm10 + 0) = f1;
    vv3 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv4 = __vsubfp(vp1, vv2);
    vv5 = __vmaddfp(vv4, vv3, vv2);
    vv6 = __vrlimi(vv5, vp1, 1, 0);
    return vv6;
}

/* Loader_DLL.xex 0x830EA468: if_call_seq ts4_tailcall_fn_833E3298_833E3458 */
double ts4l_if_call_seq_ts4_tailcall_fn_833E3298_833E3458_830EA468(ts4_word a0, ts4_word a1, ts4_word a2, double f1, float f13)
{
    double pf7;
    double t5;

    (void)f13;
    if ((ts4_word)a1 != 0) {
        *(float *)((char *)(ts4_word)(a1) + 0) = (*(float *)((char *)(ts4_word)(a0) + 0));
        *(float *)((char *)(ts4_word)(a1) + 4) = (*(float *)((char *)(ts4_word)(a0) + 4));
        *(float *)((char *)(ts4_word)(a1) + 8) = (*(float *)((char *)(ts4_word)(a0) + 8));
    }
    pf7 = f1;
    if ((ts4_word)a2 != 0) {
        t5 = ts4_tailcall_fn_833E3298_833E3458((*(float *)((char *)(ts4_word)(a0) + 12)));
        *(float *)((char *)(ts4_word)(a2) + 0) = (((float)t5) * (*(float *)lbl_830009E4));
        pf7 = t5;
    }
    return pf7;
}

/* Loader_DLL.xex 0x830FC2F0: call_seq ts4l_import_XamUserCheckPrivilege_83516E78 */
ts4_word ts4l_call_seq_ts4l_import_XamUserCheckPrivilege_83516E78_830FC2F0(ts4_word a0)
{
    ts4_word loc50[2];
    ts4_word t2;

    loc50[0] = (ts4_word)0;
    ts4l_import_XamUserCheckPrivilege_83516E78((ts4_word)a0, (ts4_word)221, (ts4_word)(ts4_word)&loc50[0]);
    t2 = loc50[0];
    return ((t2 == 0) ? ((2147942400) | 5) : 0);
}

/* Loader_DLL.xex 0x830FDE08: if_get u32@0x0, u32@0x4, u32@0x84, u32@0x84 */
ts4_word ts4l_if_get_u32_off0_830FDE08(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t2;

    (void)a0;
    if ((ts4_word)a1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a2) + 0)) == 3) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a2) + 4);
        *(ts4_word *)((char *)(ts4_word)(a1) + 132) = (ts4_word)(((t2 << 2) & 0xffffffc0) | ((*(ts4_word *)((char *)(ts4_word)(a1) + 132)) & 0xffffff3f));
        return 0;
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x830FED08: call_seq ts4_tailcall_fn_8340D710_83120518, u32@0x0 */
ts4_word ts4l_call_seq_ts4_tailcall_fn_8340D710_83120518_830FED08(ts4_word a0)
{
    ts4_word t1;

    t1 = ts4_tailcall_fn_8340D710_83120518((ts4_word)4096);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)t1;
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x831016F8: get u32@0x0 */
float ts4l_get_u32_off0_831016F8(ts4_word a0)
{
    ts4_word locm10[1];

    locm10[0] = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0));
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x83101800: if_call_seq u32@0x10, fn_830FFBE8, u32@0x14, fn_83156F48, u32@0x10, u32@0x10 */
ts4_word ts4l_if_call_seq_u32_off10_83101800(ts4_word a0, ts4_word a1)
{
    ts4_word p11;
    ts4_word p13;
    ts4_word p14;
    ts4_word loc50[2];
    ts4_word t1;
    ts4_word t3;
    int t5;
    ts4_word t7;
    ts4_word t10;
    ts4_word t12;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    if ((ts4_word)t1 != 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
        t5 = fn_83156F48((ts4_word)a1, (*(float *)((char *)(ts4_word)(a0) + 8)), (ts4_word)t3, (ts4_word)0, (ts4_word)(ts4_word)&loc50[0]);
        p11 = (ts4_word)t5;
        if ((int)t5 >= 0) {
            t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
            if ((ts4_word)t7 != 0) {
                fn_83156690((ts4_word)t7);
            }
            t10 = loc50[0];
            *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)t10;
            p11 = (ts4_word)0;
        }
        p13 = (ts4_word)p11;
        if ((int)p11 >= 0) {
            t12 = fn_830FFBE8((ts4_word)(a0 + 12), (ts4_word)a1);
            p13 = (ts4_word)t12;
        }
        p14 = (ts4_word)p13;
    } else {
        t2 = fn_830FFBE8((ts4_word)(a0 + 12), (ts4_word)a1);
        p14 = (ts4_word)t2;
    }
    return p14;
}

/* Loader_DLL.xex 0x83101B30: if_get u32@0x4, u32@0x4, u32@0x8, u32@0x10, u32@0x10, u32@0x84 */
ts4_word ts4l_if_get_u32_off4_83101B30(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word t2;
    ts4_word t3;
    float t4;
    float t5;
    ts4_word t7;
    ts4_word t10;

    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    if ((ts4_word)a1 == 0) {
        return ((2147942400) | 87);
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    if ((ts4_word)a0 >= (ts4_word)t2) {
        return ((2150629376) | 12);
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t4 = *(float *)((char *)(ts4_word)(a2) + 4);
    t5 = *(float *)((char *)(ts4_word)((t3 + (a0 << 3))) + 4);
    if (!(t5 == t4)) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
        if ((ts4_word)t7 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t7) + 132) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 132)) | 1);
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
        *(float *)((char *)(ts4_word)((t10 + (a0 << 3))) + 4) = (*(float *)((char *)(ts4_word)(a2) + 4));
    }
    return 0;
}

/* Loader_DLL.xex 0x831048F0: if_call_seq lbl_830010B0, ts4l_forward_varargs_833E4550, ts4l_float_value_init_83140578 */
ts4_word ts4l_if_call_seq_lbl_830010B0_831048F0(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word loc50[4];
    int t1;

    t1 = ts4l_forward_varargs_833E4550((ts4_word)a0, (ts4_word)(ts4_word)lbl_830010B0, (ts4_word)(ts4_word)&loc50[0]);
    if ((int)t1 < 1) {
        p4 = (ts4_word)((2150629376) | 3);
    } else {
        ts4l_float_value_init_83140578((ts4_word)a1, (*(float *)((char *)loc50 + 0)));
        p4 = (ts4_word)0;
    }
    return p4;
}

/* Loader_DLL.xex 0x831049C0: if_call_seq lbl_830010C8, u32@lbl_8352C070, ts4l_forward_varargs_833E4550, ts4l_call_seq_fn_83140430_831406E0, ts4_if_get_u32_lbl_8352C070_833E4608, ts4_if_get_u32_lbl_8352C070_833E4608 */
ts4_word ts4l_if_call_seq_lbl_830010C8_831049C0(ts4_word a0, ts4_word a1)
{
    ts4_word p8;
    ts4_word loc58[2];
    ts4_word loc54[1];
    ts4_word loc50[1];
    int t2;
    ts4_word t6;
    ts4_word t4;

    loc58[1] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    t2 = ts4l_forward_varargs_833E4550((ts4_word)a0, (ts4_word)(ts4_word)lbl_830010C8, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc58[0]);
    if ((int)t2 < 3) {
        t6 = loc58[1];
        ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t6);
        p8 = (ts4_word)((2150629376) | 3);
    } else {
        ts4l_call_seq_fn_83140430_831406E0((ts4_word)a1, (ts4_word)(ts4_word)&loc50[0]);
        t4 = loc58[1];
        ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t4);
        p8 = (ts4_word)0;
    }
    return p8;
}

/* Loader_DLL.xex 0x8310A990: if_call_seq ts4_call_seq_fn_830FF250_83120EC8, u32@0x0, fn_8310A7F0, fn_83126218 */
ts4_word ts4l_if_call_seq_ts4_call_seq_fn_830FF250_83120EC8_8310A990(ts4_word a0, ts4_word a1, ts4_word a2)
{
    float pf5;
    ts4_word p10;
    ts4_word t1;
    float t3;
    float t4;

    (void)a0;
    t1 = ts4_call_seq_fn_830FF250_83120EC8((ts4_word)a1);
    if ((int)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a2) + 0)) == 4) {
        t3 = *(float *)((char *)(ts4_word)(a2) + 4);
        t4 = *(float *)lbl_830009F8;
        pf5 = t3;
        if (t3 < t4) {
            pf5 = t4;
        }
        fn_8310A7F0((ts4_word)t1, pf5, (*(float *)((char *)(ts4_word)(t1) + 16)), (ts4_word)1);
        *(float *)((char *)(ts4_word)(t1) + 12) = pf5;
        fn_83126218((ts4_word)t1, pf5, (*(float *)((char *)(ts4_word)(t1) + 16)));
        p10 = (ts4_word)0;
    } else {
        p10 = (ts4_word)((2147942400) | 87);
    }
    return p10;
}

/* Loader_DLL.xex 0x8310AA38: if_call_seq ts4_call_seq_fn_830FF250_83120EC8, u32@0x0, fn_8310A7F0, fn_83126218 */
ts4_word ts4l_if_call_seq_ts4_call_seq_fn_830FF250_83120EC8_8310AA38(ts4_word a0, ts4_word a1, ts4_word a2)
{
    float pf5;
    ts4_word p10;
    ts4_word t1;
    float t3;
    float t4;

    (void)a0;
    t1 = ts4_call_seq_fn_830FF250_83120EC8((ts4_word)a1);
    if ((int)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a2) + 0)) == 4) {
        t3 = *(float *)((char *)(ts4_word)(a2) + 4);
        t4 = *(float *)lbl_830009F8;
        pf5 = t3;
        if (t3 < t4) {
            pf5 = t4;
        }
        fn_8310A7F0((ts4_word)t1, (*(float *)((char *)(ts4_word)(t1) + 12)), pf5, (ts4_word)2);
        *(float *)((char *)(ts4_word)(t1) + 16) = pf5;
        fn_83126218((ts4_word)t1, (*(float *)((char *)(ts4_word)(t1) + 12)), pf5);
        p10 = (ts4_word)0;
    } else {
        p10 = (ts4_word)((2147942400) | 87);
    }
    return p10;
}

/* Loader_DLL.xex 0x8310F158: if_call_seq ts4_tailcall_fn_8340D710_83120518, ts4l_if_call_seq_lbl_835303E0_831095C0, u32@0x4, u32@0x4, u32@0x0, u32@0x0 */
ts4_word ts4l_if_call_seq_ts4_tailcall_fn_8340D710_83120518_8310F158(ts4_word a0, ts4_word a1)
{
    ts4_word p4;
    ts4_word p6;
    ts4_word t1;
    ts4_word t2;

    t1 = ts4_tailcall_fn_8340D710_83120518((ts4_word)8);
    if ((int)t1 != 0) {
        t2 = ts4l_if_call_seq_lbl_835303E0_831095C0();
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 4));
        p4 = (ts4_word)t1;
    } else {
        p4 = (ts4_word)0;
    }
    if ((ts4_word)p4 == 0) {
        p6 = (ts4_word)((2147942400) | 14);
    } else {
        *(ts4_word *)((char *)(ts4_word)(p4) + 0) = (ts4_word)a0;
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p4;
        p6 = (ts4_word)0;
    }
    return p6;
}

/* Loader_DLL.xex 0x831115D0: if_get u32@lbl_83527D98, lbl_83530F18, lbl_83530F18, lbl_83530F1C */
ts4_word ts4l_if_get_u32_lbl_83527D98_831115D0(ts4_word a0)
{
    int t1;

    t1 = *(ts4_word *)lbl_83527D98;
    if ((int)t1 == 0) {
        if ((ts4_word)(a0 & 0xff) != 255) {
            return (((a0 & 0xff) << 2) + (ts4_word)lbl_83530F1C);
        }
        return (ts4_word)lbl_83530F18;
    }
    return (ts4_word)lbl_83530F18;
}

/* Loader_DLL.xex 0x83111D60: if_call_seq u32@lbl_8352F7D8, fn_83111448, u32@0x14, u32@0x14, u32@0x18, u32@0x10 */
ts4_word ts4l_if_call_seq_u32_lbl_8352F7D8_83111D60(ts4_word a0)
{
    ts4_word p11;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;
    float t6;

    t2 = fn_83111448((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7D8));
    p11 = (ts4_word)t2;
    if ((ts4_word)t2 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(t2) + 20);
        if ((ts4_word)t4 == 0) {
            t5 = *(ts4_word *)((char *)(ts4_word)(t2) + 24);
            t6 = *(float *)((char *)(ts4_word)(t2) + 12);
            fn_83156F48((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 16)), t6, (ts4_word)t5, (ts4_word)0, (ts4_word)(t2 + 20));
        }
        p11 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((t2 + 20)) + 0));
    }
    return p11;
}

/* Loader_DLL.xex 0x83112A38: if_call_seq u32@lbl_8352F7A8, fn_83111448, ts4_set_83120DD0 */
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_83112A38(ts4_word a0, float f1)
{
    ts4_word p4;
    ts4_word t2;
    ts4_word t3;

    t2 = fn_83111448((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
    if ((ts4_word)t2 == 0) {
        p4 = (ts4_word)((2150629376) | 22);
    } else {
        t3 = ts4_set_83120DD0((ts4_word)t2, f1);
        p4 = (ts4_word)t3;
    }
    return p4;
}

/* Loader_DLL.xex 0x83112DA8: loop_call_seq fn_830FFB68, u32@0x0, ts4l_if_call_seq_u32_off0_831124C0, u32@0x0 */
ts4_word ts4l_loop_call_seq_fn_830FFB68_83112DA8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p6;
    ts4_word loc50[4];
    ts4_word t1;
    int t3;
    ts4_word t5;

    t1 = fn_830FFB68((ts4_word)a0);
    loc50[0] = (ts4_word)0;
    if ((ts4_word)a2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    }
    lv2 = (ts4_word)a1;
    do {
        t3 = ts4l_if_call_seq_u32_off0_831124C0((ts4_word)lv2, (ts4_word)(ts4_word)&loc50[0]);
        if ((int)t3 < 0) {
            break;
        }
        t5 = loc50[0];
        if ((ts4_word)t1 == (ts4_word)t5) {
            if ((ts4_word)a2 != 0) {
                *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)lv2;
            }
            return 1;
        }
        p6 = (ts4_word)t5;
        lv2 = p6;
    } while ((ts4_word)p6 != 0);
    return 0;
}

/* Loader_DLL.xex 0x831135A0: if_call_seq u32@lbl_8352F7B0, fn_83111448, fn_8312E150 */
ts4_word ts4l_if_call_seq_u32_lbl_8352F7B0_831135A0(ts4_word a0, ts4_word a1)
{
    ts4_word p6;
    ts4_word t2;
    float t3;

    t2 = fn_83111448((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7B0));
    if ((int)t2 == 0) {
        p6 = (ts4_word)((2150629376) | 22);
    } else {
        t3 = *(float *)((char *)(ts4_word)(t2) + 192);
        fn_8312E150((ts4_word)(t2 + 20), (ts4_word)a1, (*(float *)((char *)(ts4_word)(t2) + 188)), t3);
        p6 = (ts4_word)0;
    }
    return p6;
}

/* Loader_DLL.xex 0x83115078: if_call_seq ts4l_msg_ctor_83114570, fn_83109390 */
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_83114570_83115078(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p7;
    ts4_word p8;
    ts4_word loc50[4];
    ts4_word loc60[8];
    int t2;
    int t4;
    float t5;
    float t6;

    ts4l_msg_ctor_83114570((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0]);
    t2 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&loc60[0]);
    p8 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t4 = loc60[2];
        if ((int)t4 == 0) {
            p7 = (ts4_word)((2150629376) | 17);
        } else {
            t5 = *(float *)((char *)loc50 + 0);
            t6 = *(float *)((char *)loc50 + 4);
            *(float *)((char *)(ts4_word)(a1) + 0) = t5;
            *(float *)((char *)(ts4_word)(a2) + 0) = t6;
            p7 = (ts4_word)0;
        }
        p8 = (ts4_word)p7;
    }
    return p8;
}

/* Loader_DLL.xex 0x83115610: if_get u32@lbl_83527D98, lbl_83530F18, lbl_83530F18, lbl_83530F1C, u32@0x0 */
ts4_word ts4l_if_get_u32_lbl_83527D98_83115610(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word p3;
    ts4_word p5;
    int t1;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)lbl_83527D98;
    if ((int)t1 == 0) {
        if ((ts4_word)(a0 & 0xff) != 255) {
            p3 = (ts4_word)(((a0 & 0xff) << 2) + (ts4_word)lbl_83530F1C);
        } else {
            p3 = (ts4_word)(ts4_word)lbl_83530F18;
        }
        p5 = (ts4_word)p3;
    } else {
        p5 = (ts4_word)(ts4_word)lbl_83530F18;
    }
    return ((*(ts4_word *)((char *)(ts4_word)(p5) + 0)) != 0);
}

/* Loader_DLL.xex 0x83116168: if_get u32@lbl_83527D98, lbl_83530F18, lbl_83530F18, lbl_83530F1C, u32@0x0 */
ts4_word ts4l_if_get_u32_lbl_83527D98_83116168(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word p3;
    ts4_word p5;
    int t1;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)lbl_83527D98;
    if ((int)t1 == 0) {
        if ((ts4_word)(a0 & 0xff) != 255) {
            p3 = (ts4_word)(((a0 & 0xff) << 2) + (ts4_word)lbl_83530F1C);
        } else {
            p3 = (ts4_word)(ts4_word)lbl_83530F18;
        }
        p5 = (ts4_word)p3;
    } else {
        p5 = (ts4_word)(ts4_word)lbl_83530F18;
    }
    return ((*(ts4_word *)((char *)(ts4_word)(p5) + 0)) != 0);
}

/* Loader_DLL.xex 0x831166F8: loop_call_seq u32@lbl_8352F7A8, fn_83111448, u32@0x1c, u32@0x0, fn_83115008, u32@0x0 */
ts4_word ts4l_loop_call_seq_u32_lbl_8352F7A8_831166F8(ts4_word a0, ts4_word a1)
{
    ts4_word lv4;
    ts4_word p10;
    ts4_word p13;
    ts4_word p14;
    ts4_word t2;
    int t6;
    ts4_word t8;
    int t11;
    ts4_word t12;

    t2 = fn_83111448((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
    if ((ts4_word)t2 != 0) {
        lv4 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 28));
        while ((ts4_word)lv4 != 0) {
            t6 = fn_83115008((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv4) + 0)), (ts4_word)a1);
            if ((int)t6 != 0) {
                t8 = fn_830FFB68((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv4) + 0)));
                return t8;
            }
            p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv4) + 36));
            lv4 = p10;
        }
        t11 = fn_83115008((ts4_word)a0, (ts4_word)a1);
        if ((int)t11 != 0) {
            t12 = fn_830FFB68((ts4_word)a0);
            p13 = (ts4_word)t12;
        } else {
            p13 = (ts4_word)0;
        }
        p14 = (ts4_word)p13;
    } else {
        p14 = (ts4_word)0;
    }
    return p14;
}

/* Loader_DLL.xex 0x83116780: if_call_seq u32@lbl_8352F7A8, fn_83111448, fn_8310A7F0 */
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_83116780(ts4_word a0, float f1, float f2)
{
    ts4_word p4;
    ts4_word t2;

    t2 = fn_83111448((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
    if ((ts4_word)t2 == 0) {
        p4 = (ts4_word)((2150629376) | 22);
    } else {
        fn_8310A7F0((ts4_word)t2, f1, f2, (ts4_word)3);
        p4 = (ts4_word)0;
    }
    return p4;
}

/* Loader_DLL.xex 0x83116860: if_call_seq ts4l_msg_ctor_40_831147E8, fn_8310D5D0, ts4l_notify_8314E490, ts4l_if_call_seq_lbl_835312F8_83156E10 */
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_40_831147E8_83116860(ts4_word a0, ts4_word a1)
{
    ts4_word loc50[4];
    ts4_word loc60[6];

    if ((ts4_word)a1 != 0) {
        if ((ts4_word)a0 != 0) {
            ts4l_msg_ctor_40_831147E8((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)a1);
            fn_8310D5D0((ts4_word)a0, (ts4_word)(ts4_word)&loc60[0]);
        }
        if ((ts4_word)(a1 & 0x1) == 1) {
            ts4l_notify_8314E490((ts4_word)0);
        }
        if ((ts4_word)(a1 & 0x4) == 4) {
            ts4l_if_call_seq_lbl_835312F8_83156E10();
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x8311B2C8: fn  */
__vector4 ts4l_fn_8311B2C8(float f1)
{
    __vector4 vv1;
    ts4_word locm10[4];

    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    return vv1;
}

/* Loader_DLL.xex 0x8311B2E8: fn  */
__vector4 ts4l_fn_8311B2E8(float f1, __vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    ts4_word locm10[4];

    vv1 = __vsubfp(vp2, vp1);
    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv2 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv3 = __vmaddfp(vv1, vv2, vp1);
    return vv3;
}



/* Loader_DLL.xex 0x8311E6A0: if_get ts4l_if_atomic_interlocked_dec_83144C50, u32@0x0, u32@0x4, vcall */
void ts4l_if_get_fn_83144C50_8311E6A0(ts4_word a0)
{

    if ((ts4_word)a0 != 0) {
        ts4l_if_atomic_interlocked_dec_83144C50((ts4_word)a0, (ts4_word)1);
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 4))))((ts4_word)a0);
    }
    return;
}

/* Loader_DLL.xex 0x8311EE78: call_seq fn_8311E908 */
ts4_word ts4l_call_seq_fn_8311E908_8311EE78(ts4_word a0, ts4_word a1, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a1);
    t1 = fn_8311E908((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)ap);
    return t1;
}


/* Loader_DLL.xex 0x83120FA8: loop_call_seq u32@0x0, u32@0x2c, u32@0x4, u32@0x4, fn_833E4108, u32@0x0 */
ts4_word ts4l_loop_call_seq_u32_off0_83120FA8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p10;
    ts4_word t4;
    int t5;
    ts4_word t7;

    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    lv2 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 44));
    while ((ts4_word)lv2 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(lv2) + 4);
        if ((ts4_word)t4 != 0) {
            t5 = fn_833E4108((ts4_word)a1, (ts4_word)t4);
            if ((int)t5 == 0) {
                t7 = fn_830FFB68((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 0)));
                *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t7;
                return 0;
            }
        }
        p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 32));
        lv2 = p10;
    }
    return ((2150629376) | 23);
}

/* Loader_DLL.xex 0x83121018: loop_call_seq u32@0x0, u32@0x18, u32@0x4, u32@0x4, fn_833E4108, u32@0x0 */
ts4_word ts4l_loop_call_seq_u32_off0_83121018(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p10;
    ts4_word t4;
    int t5;
    ts4_word t7;

    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    lv2 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24));
    while ((ts4_word)lv2 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(lv2) + 4);
        if ((ts4_word)t4 != 0) {
            t5 = fn_833E4108((ts4_word)a1, (ts4_word)t4);
            if ((int)t5 == 0) {
                t7 = fn_830FFB68((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 0)));
                *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t7;
                return 0;
            }
        }
        p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 32));
        lv2 = p10;
    }
    return ((2150629376) | 23);
}

/* Loader_DLL.xex 0x83121C50: if_get  */
ts4_word ts4l_if_get_83121C50(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    if ((ts4_word)a1 != 0) {
        *(float *)((char *)(ts4_word)(a1) + 0) = (*(float *)((char *)(ts4_word)(a0) + 60));
        *(float *)((char *)(ts4_word)(a1) + 4) = (*(float *)((char *)(ts4_word)(a0) + 64));
    }
    if ((ts4_word)a2 != 0) {
        *(float *)((char *)(ts4_word)(a2) + 0) = (*(float *)((char *)(ts4_word)(a0) + 80));
        *(float *)((char *)(ts4_word)(a2) + 4) = (*(float *)((char *)(ts4_word)(a0) + 76));
    }
    if ((ts4_word)a3 != 0) {
        *(float *)((char *)(ts4_word)(a3) + 0) = (*(float *)((char *)(ts4_word)(a0) + 88));
        *(float *)((char *)(ts4_word)(a3) + 4) = (*(float *)((char *)(ts4_word)(a0) + 84));
    }
    return 0;
}

/* Loader_DLL.xex 0x831227D0: get u32@0xc, u32@0x4, u32@0x0 */
ts4_word ts4l_get_u32_offc_831227D0(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    return (((int)((int)(t1 + a1) % (int)t2) * 20) + (*(ts4_word *)((char *)(ts4_word)(a0) + 0)));
}

/* Loader_DLL.xex 0x831242B8: if_call_seq ts4l_msg_ctor_831232B8, fn_83109390 */
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_831232B8_831242B8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p7;
    ts4_word p8;
    ts4_word loc50[4];
    ts4_word loc60[8];
    int t2;
    int t4;
    float t5;
    float t6;

    ts4l_msg_ctor_831232B8((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0]);
    t2 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&loc60[0]);
    p8 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t4 = loc60[2];
        if ((int)t4 == 0) {
            p7 = (ts4_word)((2150629376) | 17);
        } else {
            t5 = *(float *)((char *)loc50 + 0);
            t6 = *(float *)((char *)loc50 + 4);
            *(float *)((char *)(ts4_word)(a1) + 0) = t5;
            *(float *)((char *)(ts4_word)(a2) + 0) = t6;
            p7 = (ts4_word)0;
        }
        p8 = (ts4_word)p7;
    }
    return p8;
}

/* Loader_DLL.xex 0x83125648: if_get u32@0x14, u32@0x14 */
ts4_word ts4l_if_get_u32_off14_83125648(ts4_word a0, float f1, float f2)
{
    int t1;
    float t2;
    float t3;
    float t4;
    float t5;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    if ((int)t1 == 0) {
        *(float *)((char *)(ts4_word)(a0) + 12) = f1;
        *(float *)((char *)(ts4_word)(a0) + 4) = f1;
        *(float *)((char *)(ts4_word)(a0) + 8) = f2;
        *(float *)((char *)(ts4_word)(a0) + 16) = f2;
    } else {
        t2 = *(float *)((char *)(ts4_word)(a0) + 4);
        if (f1 < t2) {
            *(float *)((char *)(ts4_word)(a0) + 4) = f1;
        }
        t3 = *(float *)((char *)(ts4_word)(a0) + 12);
        if (f1 > t3) {
            *(float *)((char *)(ts4_word)(a0) + 12) = f1;
        }
        t4 = *(float *)((char *)(ts4_word)(a0) + 8);
        if (f2 < t4) {
            *(float *)((char *)(ts4_word)(a0) + 8) = f2;
        }
        t5 = *(float *)((char *)(ts4_word)(a0) + 16);
        if (f2 > t5) {
            *(float *)((char *)(ts4_word)(a0) + 16) = f2;
        }
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(t1 + 1);
    return 0;
}

/* Loader_DLL.xex 0x831256C0: set u32@0xc8, u32@0xc8 */
void ts4l_set_u32_offc8_831256C0(ts4_word a0, ts4_args2 sp1)
{
    float t1;

    t1 = *(float *)((char *)&sp1 + 4);
    *(volatile float *)((char *)(ts4_word)(a0) + 188) = (*(float *)((char *)&sp1 + 0));
    *(volatile float *)((char *)(ts4_word)(a0) + 192) = t1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 200) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 200)) | 4);
    return;
}


/* Loader_DLL.xex 0x83127910: if_call_seq u32@0xc, u32@0xc, ts4_get_u32_off34_8311B0B8, fn_8311C438, ts4l_if_call_seq_u32_off0_8311BB58 */
void ts4l_if_call_seq_u32_offc_83127910(ts4_word a0)
{
    ts4_word p5;
    int t2;
    ts4_word t3;

    if ((ts4_word)a0 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        p5 = (ts4_word)t2;
        if ((int)t2 < 0) {
            t3 = ts4_get_u32_off34_8311B0B8((ts4_word)a0, (ts4_word)t2);
            p5 = (ts4_word)t3;
        }
        fn_8311C438((ts4_word)a0, (ts4_word)p5);
        ts4l_if_call_seq_u32_off0_8311BB58((ts4_word)a0, (ts4_word)15);
    }
    return;
}

/* Loader_DLL.xex 0x8312AAB0: if_call_seq u32@0x8, u32@0x18, u32@0x10, ts4l_call_seq_fn_83124050_83124EC0, u32@0xc, u32@0x18 */
ts4_word ts4l_if_call_seq_u32_off8_8312AAB0(ts4_word a0)
{
    ts4_word p10;
    ts4_word t1;
    ts4_word t2;
    ts4_word t6;
    ts4_word t7;
    ts4_word t9;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((ts4_word)t1 != 0) {
        t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
        ts4l_call_seq_fn_83124050_83124EC0((ts4_word)t1, (ts4_word)((int)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 16)) < (int)t2));
    }
    t6 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12);
    p10 = (ts4_word)t6;
    if ((ts4_word)t6 != 0) {
        t7 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
        t9 = ts4l_call_seq_fn_83124050_83124EC0((ts4_word)t6, (ts4_word)((int)t7 < (int)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 20))));
        p10 = (ts4_word)t9;
    }
    return p10;
}


/* Loader_DLL.xex 0x8312D3B8: if_get u32@0x4, u32@0x8, u32@0xc, u32@0x0, u32@0x0, u32@0x0 */
ts4_word ts4l_if_get_u32_off4_8312D3B8(ts4_word a0, ts4_word a1)
{
    int t1;
    int t2;
    ts4_word t3;
    ts4_word t4;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)t2 != (int)t1 && (int)t1 != 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        *(ts4_word *)((char *)(ts4_word)((((int)((int)(t3 + t2) % (int)t1) * 20) + t4)) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 0));
        *(float *)((char *)(ts4_word)((((int)((int)(t3 + t2) % (int)t1) * 20) + t4)) + 4) = (*(float *)((char *)(ts4_word)(a1) + 4));
        *(float *)((char *)(ts4_word)((((int)((int)(t3 + t2) % (int)t1) * 20) + t4)) + 8) = (*(float *)((char *)(ts4_word)(a1) + 8));
        *(ts4_word *)((char *)(ts4_word)((((int)((int)(t3 + t2) % (int)t1) * 20) + t4)) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 12));
        *(ts4_word *)((char *)(ts4_word)((((int)((int)(t3 + t2) % (int)t1) * 20) + t4)) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 16));
        *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 8)) + 1);
        return 0;
    }
    return ((2147942400) | 122);
}

/* Loader_DLL.xex 0x83134598: call_seq fn_831330F0 */
ts4_word ts4l_call_seq_fn_831330F0_83134598(ts4_word a0, float f1, float f2)
{
    ts4_word loc50[2];
    ts4_word t1;

    *(float *)((char *)loc50 + 0) = f1;
    *(float *)((char *)loc50 + 4) = f2;
    t1 = fn_831330F0((ts4_word)(a0 + 4), (ts4_word)(ts4_word)&loc50[0]);
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x83134990: if_call_seq u32@0xc8, u32@0xc4, u32@0xc4, ts4l_if_call_seq_fn_83149FD8_83150B48, u32@0x0, u32@0xc8 */
ts4_word ts4l_if_call_seq_u32_offc8_83134990(ts4_word a0, ts4_word a1)
{
    ts4_word p26;
    ts4_word t1;
    ts4_word t3;
    ts4_word t7;
    float t10;
    float t11;
    float t12;
    float t15;
    ts4_word t19;
    ts4_word t21;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 200);
    if ((ts4_word)(t1 & 0x1) != 1) {
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 196));
        p26 = (ts4_word)0;
    } else {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 196);
        if ((ts4_word)t3 != 0) {
            ts4l_if_call_seq_fn_83149FD8_83150B48((ts4_word)t3);
            *(ts4_word *)((char *)(ts4_word)((a0 + 196)) + 0) = (ts4_word)0;
        }
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 200);
        if ((ts4_word)(t7 & 0x4) != 4) {
            fn_8312E6E0((ts4_word)a0);
        }
        t10 = *(float *)((char *)(ts4_word)(a0) + 188);
        t11 = *(float *)lbl_830009F8;
        t12 = *(float *)lbl_830009E0;
        if (!(t10 == t11)) {
            *(float *)((char *)(ts4_word)(a0) + 204) = ((*(float *)((char *)(ts4_word)(a0) + 180)) / t10);
        } else {
            *(float *)((char *)(ts4_word)(a0) + 204) = t12;
        }
        t15 = *(float *)((char *)(ts4_word)(a0) + 192);
        if (!(t15 == t11)) {
            *(float *)((char *)(ts4_word)(a0) + 208) = ((*(float *)((char *)(ts4_word)(a0) + 184)) / t15);
        } else {
            *(float *)((char *)(ts4_word)(a0) + 208) = t12;
        }
        t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        t21 = fn_83152010((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)t19, (ts4_word)(a0 + 204), (ts4_word)(a0 + 196));
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)((a0 + 196)) + 0));
        *(ts4_word *)((char *)(ts4_word)(a0) + 200) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 200)) & 0xfffffffe);
        p26 = (ts4_word)t21;
    }
    return p26;
}

/* Loader_DLL.xex 0x8313F590: call_seq fn_8313F278, ts4l_if_call_seq_fn_8311E3B8_831291F8 */
ts4_word ts4l_call_seq_fn_8313F278_8313F590(ts4_word a0, ts4_word a1)
{
    ts4_word loc50[2];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;

    loc50[0] = (ts4_word)0;
    t1 = fn_8313F278((ts4_word)a0);
    t2 = ts4l_if_call_seq_fn_8311E3B8_831291F8((ts4_word)(ts4_word)&loc50[0], (ts4_word)((t1 == 0) ? a0 : 0), (ts4_word)a1);
    t3 = loc50[0];
    return ((((t2) >> 31) + -1) & t3);
}

/* Loader_DLL.xex 0x83143B40: if_get u32@0x0, fn_8311DBA0, u32@0x8, u32@0x0, u32@0x58, vcall */
ts4_word ts4l_if_get_u32_off0_83143B40(ts4_word a0)
{
    ts4_word p11;
    ts4_word t3;
    ts4_word t7;
    ts4_word t10;
    ts4_word t12;
    ts4_word t15;

    fn_8311DBA0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)((2864381952) | 52445));
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    p11 = (ts4_word)t3;
    if ((ts4_word)t3 != 0) {
        ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t3) + 0))) + 88))))((ts4_word)t3);
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        t10 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 0))) + 72))))((ts4_word)t7);
        *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
        p11 = (ts4_word)t10;
    }
    t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    if ((ts4_word)t12 != 0) {
        _InterlockedDecrement((volatile long *)(ts4_word)((t12 + 8)));
        *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    }
    t15 = fn_83143A28((ts4_word)p11);
    return t15;
}

/* Loader_DLL.xex 0x83144BE8: if_get u32@0x18, u32@0x1c, u32@0x8, ts4l_if_call_seq_lbl_8353107C_831467B0, interlocked_inc */
void ts4l_if_get_u32_off18_83144BE8(ts4_word a0)
{
    int t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    if ((int)t1 == 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 28)) == 0) {
        ts4l_if_call_seq_lbl_8353107C_831467B0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)));
    }
    _InterlockedIncrement((volatile long *)(ts4_word)((a0 + 24)));
    return;
}

/* Loader_DLL.xex 0x8314A840: if_atomic interlocked_dec, u32@0x0, u32@0x0, vcall */
ts4_word ts4l_if_atomic_interlocked_dec_8314A840(ts4_word a0)
{
    int t1;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 4)));
    if ((int)t1 == 0 && (ts4_word)a0 != 0) {
        ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 0))))((ts4_word)a0, (ts4_word)1);
    }
    return t1;
}

/* Loader_DLL.xex 0x8314AAB8: if_get u32@0x9c, u32@0x0, u32@0xac, vcall */
ts4_word ts4l_if_get_u32_off9c_8314AAB8(ts4_word a0, ts4_word a1)
{
    int t17;

    *(volatile float *)((char *)(ts4_word)(a0) + 8) = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(volatile float *)((char *)(ts4_word)(a0) + 12) = (*(float *)((char *)(ts4_word)(a1) + 4));
    *(volatile float *)((char *)(ts4_word)(a0) + 16) = (*(float *)((char *)(ts4_word)(a1) + 8));
    *(volatile float *)((char *)(ts4_word)(a0) + 20) = (*(float *)((char *)(ts4_word)(a1) + 12));
    *(volatile float *)((char *)(ts4_word)(a0) + 24) = (*(float *)((char *)(ts4_word)(a1) + 16));
    *(volatile float *)((char *)(ts4_word)(a0) + 28) = (*(float *)((char *)(ts4_word)(a1) + 20));
    *(volatile float *)((char *)(ts4_word)(a0) + 32) = (*(float *)((char *)(ts4_word)(a1) + 24));
    *(volatile float *)((char *)(ts4_word)(a0) + 36) = (*(float *)((char *)(ts4_word)(a1) + 28));
    *(volatile float *)((char *)(ts4_word)(a0) + 40) = (*(float *)((char *)(ts4_word)(a1) + 32));
    *(volatile float *)((char *)(ts4_word)(a0) + 44) = (*(float *)((char *)(ts4_word)(a1) + 36));
    *(volatile float *)((char *)(ts4_word)(a0) + 48) = (*(float *)((char *)(ts4_word)(a1) + 40));
    *(volatile float *)((char *)(ts4_word)(a0) + 52) = (*(float *)((char *)(ts4_word)(a1) + 44));
    *(volatile float *)((char *)(ts4_word)(a0) + 56) = (*(float *)((char *)(ts4_word)(a1) + 48));
    *(volatile float *)((char *)(ts4_word)(a0) + 60) = (*(float *)((char *)(ts4_word)(a1) + 52));
    *(volatile float *)((char *)(ts4_word)(a0) + 64) = (*(float *)((char *)(ts4_word)(a1) + 56));
    *(volatile float *)((char *)(ts4_word)(a0) + 68) = (*(float *)((char *)(ts4_word)(a1) + 60));
    t17 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 156);
    if ((int)t17 > 0) {
        ((ts4_word (*)(ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 0))) + 172))))((ts4_word)a0);
    }
    return 0;
}

/* Loader_DLL.xex 0x8314AC08: if_get u32@0x9c, u32@0x0, u32@0xac, vcall */
ts4_word ts4l_if_get_u32_off9c_8314AC08(ts4_word a0, ts4_word a1)
{
    int t17;

    *(volatile float *)((char *)(ts4_word)(a0) + 72) = (*(float *)((char *)(ts4_word)(a1) + 0));
    *(volatile float *)((char *)(ts4_word)(a0) + 76) = (*(float *)((char *)(ts4_word)(a1) + 4));
    *(volatile float *)((char *)(ts4_word)(a0) + 80) = (*(float *)((char *)(ts4_word)(a1) + 8));
    *(volatile float *)((char *)(ts4_word)(a0) + 84) = (*(float *)((char *)(ts4_word)(a1) + 12));
    *(volatile float *)((char *)(ts4_word)(a0) + 88) = (*(float *)((char *)(ts4_word)(a1) + 16));
    *(volatile float *)((char *)(ts4_word)(a0) + 92) = (*(float *)((char *)(ts4_word)(a1) + 20));
    *(volatile float *)((char *)(ts4_word)(a0) + 96) = (*(float *)((char *)(ts4_word)(a1) + 24));
    *(volatile float *)((char *)(ts4_word)(a0) + 100) = (*(float *)((char *)(ts4_word)(a1) + 28));
    *(volatile float *)((char *)(ts4_word)(a0) + 104) = (*(float *)((char *)(ts4_word)(a1) + 32));
    *(volatile float *)((char *)(ts4_word)(a0) + 108) = (*(float *)((char *)(ts4_word)(a1) + 36));
    *(volatile float *)((char *)(ts4_word)(a0) + 112) = (*(float *)((char *)(ts4_word)(a1) + 40));
    *(volatile float *)((char *)(ts4_word)(a0) + 116) = (*(float *)((char *)(ts4_word)(a1) + 44));
    *(volatile float *)((char *)(ts4_word)(a0) + 120) = (*(float *)((char *)(ts4_word)(a1) + 48));
    *(volatile float *)((char *)(ts4_word)(a0) + 124) = (*(float *)((char *)(ts4_word)(a1) + 52));
    *(volatile float *)((char *)(ts4_word)(a0) + 128) = (*(float *)((char *)(ts4_word)(a1) + 56));
    *(volatile float *)((char *)(ts4_word)(a0) + 132) = (*(float *)((char *)(ts4_word)(a1) + 60));
    t17 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 156);
    if ((int)t17 > 0) {
        ((ts4_word (*)(ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 0))) + 172))))((ts4_word)a0);
    }
    return 0;
}

/* Loader_DLL.xex 0x8314BA18: get u32@0x14c, u32@0x148, u32@0x0, u32@0x18, u32@0x30, vcall */
ts4_word ts4l_get_u32_off14c_8314BA18(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t7;
    ts4_word t11;
    ts4_word t15;
    ts4_word t19;
    ts4_word t22;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 328);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 0);
    t4 = *(ts4_word *)((char *)(ts4_word)(t2) + 24);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t3) + 48))))((ts4_word)t1, (ts4_word)52, (ts4_word)((t4 != 0) ? 37 : 0));
    t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 0))) + 48))))((ts4_word)t7, (ts4_word)56, (ts4_word)0);
    t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t11) + 0))) + 48))))((ts4_word)t11, (ts4_word)60, (ts4_word)1);
    t15 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t15) + 0))) + 48))))((ts4_word)t15, (ts4_word)44, (ts4_word)3);
    t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 332);
    t22 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t19) + 0))) + 48))))((ts4_word)t19, (ts4_word)304, (ts4_word)1);
    return t22;
}

/* Loader_DLL.xex 0x8314D950: if_get u32@0x8, u32@0x1c, u32@0x38, u32@0x0, u32@0x18, u32@0x14 */
ts4_word ts4l_if_get_u32_off8_8314D950(ts4_word a0, ts4_word a1, float f1, int a3)
{
    ts4_word p6;
    ts4_word p15;
    ts4_word p21;
    ts4_word p22;
    ts4_word p23;
    float t1;
    float t3;
    int t12;
    ts4_word t16;
    ts4_word t17;
    ts4_word t18;
    ts4_word t20;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t11;

    t1 = *(float *)lbl_830009E0;
    if (!(f1 < t1) && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)) >= 2) {
        t3 = *(float *)((char *)(ts4_word)(a0) + 32);
        if (!(f1 == t3)) {
            t12 = fn_8314D6E8((ts4_word)a0, f1);
            p21 = (ts4_word)t12;
            if ((int)t12 >= 0) {
                *(float *)((char *)(ts4_word)(a0) + 32) = f1;
                p15 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28));
                if ((int)a3 == 0) {
                    p15 = (ts4_word)(((int)(*(ts4_word *)((char *)(ts4_word)(a0) + 56)) * 5) + -8);
                }
                t16 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
                t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
                t18 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
                t20 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t16) + 208))))((ts4_word)a1, (ts4_word)1, (ts4_word)p15, (ts4_word)t18, (ts4_word)t17, (ts4_word)0, (ts4_word)0);
                p21 = (ts4_word)t20;
            }
            p22 = (ts4_word)p21;
        } else {
            p6 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 28));
            if ((int)a3 == 0) {
                p6 = (ts4_word)(((int)(*(ts4_word *)((char *)(ts4_word)(a0) + 56)) * 5) + -8);
            }
            t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
            t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
            t11 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t7) + 208))))((ts4_word)a1, (ts4_word)1, (ts4_word)p6, (ts4_word)t9, (ts4_word)t8, (ts4_word)0, (ts4_word)0);
            p22 = (ts4_word)t11;
        }
        p23 = (ts4_word)p22;
    } else {
        p23 = (ts4_word)0;
    }
    return p23;
}

/* Loader_DLL.xex 0x83153350: call_seq fn_833E30E8 */
ts4_word ts4l_call_seq_fn_833E30E8_83153350(ts4_word a0)
{
    double t2;

    t2 = fn_833E30E8((*(float *)((char *)(ts4_word)(a0) + 52)));
    return (ts4_word)(((float)t2));
}

/* Loader_DLL.xex 0x831591A0: fn  */
float ts4l_fn_831591A0(float f1)
{
    return ((float)sqrt((double)f1));
}

/* Loader_DLL.xex 0x831591A8: fn  */
float ts4l_fn_831591A8(float f1)
{
    return ((float)sqrt((double)f1));
}

/* Loader_DLL.xex 0x8315A8C0: call_seq fn_833E5F30 */
float ts4l_call_seq_fn_833E5F30_8315A8C0(float f1, float f2, float f3)
{
    float t1;
    float t2;
    double t3;

    t1 = *(float *)lbl_830009E4;
    t2 = (f3 * f3);
    t3 = fn_833E5F30((-(((f1 * f1) + (f2 * f2)) / ((f3 * f3) * t1))));
    return (((float)t3) / ((float)sqrt((double)(t2 * (*(float *)lbl_83000A20)))));
}

/* Loader_DLL.xex 0x8315B5B8: loop_call_seq fn_831592B8, u32@0x0, u32@0x0, u32@0x0, u32@0x4, ts4l_addref_830AF140 */
ts4_word ts4l_loop_call_seq_fn_831592B8_8315B5B8(ts4_word a0, ts4_word a1)
{
    ts4_word lv3;
    ts4_word p11;
    ts4_word t1;
    ts4_word t5;
    ts4_word t8;
    ts4_word t9;

    t1 = fn_831592B8((ts4_word)a0, (ts4_word)a1);
    lv3 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0));
    while ((ts4_word)lv3 != 0) {
        t5 = *(ts4_word *)((char *)(ts4_word)(lv3) + 0);
        if ((ts4_word)t1 == (ts4_word)t5) {
            ts4l_addref_830AF140((ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv3) + 4)));
            t8 = *(ts4_word *)((char *)(ts4_word)(lv3) + 8);
            t9 = *(ts4_word *)((char *)(ts4_word)(lv3) + 4);
            *(ts4_word *)((char *)(ts4_word)(lv3) + 8) = (ts4_word)(t8 + 1);
            return t9;
        }
        p11 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv3) + 12));
        lv3 = p11;
    }
    return 0;
}

/* Loader_DLL.xex 0x8315D9F8: fn  */
void ts4l_fn_8315D9F8(ts4_word a0, float f1, float f2, float f3)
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

    vv1 = __vspltisw(0);
    vv2 = __lvlx((void *)((ts4_word)&f2), 0);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __lvlx((void *)((ts4_word)&f1), 0);
    vv5 = __vrlimi(vv4, vv1, 7, 0);
    vv6 = __lvlx((void *)((ts4_word)&f3), 0);
    vv7 = __vrlimi(vv1, vv2, 4, 3);
    vv8 = __vpermwi(vv3, 171);
    vv9 = __vrlimi(vv1, vv6, 2, 2);
    __stvlx(vv5, (void *)(a0), 0);
    __stvrx(vv5, (void *)(a0), 16);
    __stvlx(vv7, (void *)(a0), 16);
    __stvrx(vv7, (void *)(a0), 32);
    __stvlx(vv9, (void *)(a0), 32);
    __stvrx(vv9, (void *)(a0), 48);
    __stvlx(vv8, (void *)(a0), 48);
    __stvrx(vv8, (void *)(a0), 64);
    return;
}

/* Loader_DLL.xex 0x8315DA70: get  */
void ts4l_get_8315DA70(ts4_word a0, float f1, float f2, float f3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    ts4_word locm10[4];

    vv1 = __vspltisw(0);
    *(float *)((char *)locm10 + 0) = f1;
    *(float *)((char *)locm10 + 4) = f2;
    *(float *)((char *)locm10 + 8) = f3;
    vv2 = __vupkd3d(vv1, 1);
    *(float *)((char *)locm10 + 12) = (*(float *)lbl_830009E0);
    vv4 = __vpermwi(vv2, 234);
    vv5 = __vpermwi(vv2, 186);
    vv6 = __vpermwi(vv2, 174);
    __stvlx(vv4, (void *)(a0), 0);
    __stvrx(vv4, (void *)(a0), 16);
    __stvlx(vv5, (void *)(a0), 16);
    __stvrx(vv5, (void *)(a0), 32);
    __stvlx(vv6, (void *)(a0), 32);
    __stvrx(vv6, (void *)(a0), 48);
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    __stvlx(vv7, (void *)(a0), 48);
    __stvrx(vv7, (void *)(a0), 64);
    return;
}

/* Loader_DLL.xex 0x8315E018: call_seq fn_830ECA10 */
ts4_word ts4l_call_seq_fn_830ECA10_8315E018(ts4_word a0, float f1)
{
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    ts4_word loc50[16];
    ts4_word t1;

    t1 = fn_830ECA10((ts4_word)(ts4_word)&loc50[0], f1);
    vv2 = *(__vector4 *)((ts4_word)(t1));
    vv3 = *(__vector4 *)((ts4_word)(t1 + 16));
    vv4 = *(__vector4 *)((ts4_word)(t1 + 32));
    vv5 = *(__vector4 *)((ts4_word)(t1 + 48));
    __stvlx(vv2, (void *)(a0), 0);
    __stvrx(vv2, (void *)(a0), 16);
    __stvlx(vv3, (void *)(a0), 16);
    __stvrx(vv3, (void *)(a0), 32);
    __stvlx(vv4, (void *)(a0), 32);
    __stvrx(vv4, (void *)(a0), 48);
    __stvlx(vv5, (void *)(a0), 48);
    __stvrx(vv5, (void *)(a0), 64);
    return a0;
}

/* Loader_DLL.xex 0x8315E090: call_seq fn_830EC6B0 */
ts4_word ts4l_call_seq_fn_830EC6B0_8315E090(ts4_word a0, float f1)
{
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    ts4_word loc50[16];
    ts4_word t1;

    t1 = fn_830EC6B0((ts4_word)(ts4_word)&loc50[0], f1);
    vv2 = *(__vector4 *)((ts4_word)(t1));
    vv3 = *(__vector4 *)((ts4_word)(t1 + 16));
    vv4 = *(__vector4 *)((ts4_word)(t1 + 32));
    vv5 = *(__vector4 *)((ts4_word)(t1 + 48));
    __stvlx(vv2, (void *)(a0), 0);
    __stvrx(vv2, (void *)(a0), 16);
    __stvlx(vv3, (void *)(a0), 16);
    __stvrx(vv3, (void *)(a0), 32);
    __stvlx(vv4, (void *)(a0), 32);
    __stvrx(vv4, (void *)(a0), 48);
    __stvlx(vv5, (void *)(a0), 48);
    __stvrx(vv5, (void *)(a0), 64);
    return a0;
}

/* Loader_DLL.xex 0x8315E8A0: call_seq fn_830ADE48, u32@0x0 */
ts4_word ts4l_call_seq_fn_830ADE48_8315E8A0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;

    (void)a0;
    t1 = fn_830ADE48((ts4_word)a1, (ts4_word)a2, (ts4_word)1, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6, (ts4_word)3);
    *(ts4_word *)((char *)(ts4_word)(a7) + 0) = (ts4_word)t1;
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x8315F8F8: if_call_seq u8@0x4, ts4_tailcall_fn_83161800_83163178, u8@0x4 */
ts4_word ts4l_if_call_seq_u8_off4_8315F8F8(ts4_word a0, float f1)
{
    ts4_word p4;
    unsigned char t1;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t1 != 0) {
        p4 = (ts4_word)((2147483648) | 65535);
    } else {
        ts4_tailcall_fn_83161800_83163178();
        *(float *)((char *)(ts4_word)(a0) + 8) = f1;
        *(unsigned char *)((char *)(ts4_word)(a0) + 4) = (unsigned char)1;
        p4 = (ts4_word)0;
    }
    return p4;
}

/* Loader_DLL.xex 0x831619C0: call_seq u32@0x0, u32@0x4, u32@0x8, u32@0x8, u32@0xc, s16@0x294 */
ts4_word ts4l_call_seq_u32_off0_831619C0(ts4_word a0, float f1, ts4_word a2, ts4_word a3)
{
    short t3;
    float t4;
    short t5;

    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)a0;
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 4) = (ts4_word)1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 8)) + 1);
    *(volatile float *)((char *)(ts4_word)(a2) + 16) = (*(float *)lbl_830009E8);
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 12) = (ts4_word)a3;
    *(volatile float *)((char *)(ts4_word)(a2) + 8) = f1;
    t3 = *(volatile short *)((char *)(ts4_word)(a0) + 660);
    t4 = *(float *)lbl_83005ECC;
    *(volatile float *)((char *)(ts4_word)(a2) + 20) = (((float)((double)((ts4_s64)t3))) * t4);
    t5 = *(volatile short *)((char *)(ts4_word)(a0) + 660);
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 28) = (ts4_word)0;
    *(volatile unsigned short *)((char *)(ts4_word)(a2) + 76) = (unsigned short)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 68) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 72) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a2) + 88) = (ts4_word)0;
    *(volatile float *)((char *)(ts4_word)(a2) + 24) = (((float)((double)((ts4_s64)t5))) * t4);
    *(volatile unsigned short *)((char *)(ts4_word)(a2) + 78) = (unsigned short)0;
    *(volatile unsigned short *)((char *)(ts4_word)(a2) + 80) = (unsigned short)0;
    *(volatile unsigned short *)((char *)(ts4_word)(a2) + 82) = (unsigned short)0;
    *(volatile unsigned short *)((char *)(ts4_word)(a2) + 84) = (unsigned short)0;
    ts4_set_u32_off0_831655F8((ts4_word)1, (ts4_word)(a2 + 92));
    return 0;
}

/* Loader_DLL.xex 0x831623D0: if_get u32@0x0, s16@0x294, s16@0x29a */
ts4_word ts4l_if_get_u32_off0_831623D0(ts4_word a0, ts4_word a1)
{
    ts4_word t1;
    float t2;
    short t3;

    if ((ts4_word)a0 == 0) {
        return ((2147483648) | 6);
    }
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    t2 = *(float *)((char *)(ts4_word)(a0) + 8);
    t3 = *(short *)((char *)(ts4_word)(t1) + 660);
    *(float *)((char *)(ts4_word)(a1) + 0) = ((((float)((double)((ts4_s64)(*(short *)((char *)(ts4_word)(t1) + 666))))) * t2) / ((float)((double)((ts4_s64)t3))));
    return 0;
}

/* Loader_DLL.xex 0x83169BA0: get u32@0x10, u32@0x4, u32@0x0, u32@0x4, u32@0x14, u32@0x4 */
ts4_word ts4l_get_u32_off10_83169BA0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(((int)t2 * (int)t3) + (*(ts4_word *)((char *)(ts4_word)(t1) + 4)));
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)((int)(*(ts4_word *)((char *)(ts4_word)(a1) + 4)) % 8);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)((a2 & 0xffff) + (*(ts4_word *)((char *)(ts4_word)(a1) + 0)));
    return 0;
}

/* Loader_DLL.xex 0x8316F0A8: if_atomic interlocked_dec, lbl_83531690, ts4l_import_RtlEnterCriticalSection_835173A8, ts4l_chunk_table_free_8316ECE0, ts4l_import_RtlLeaveCriticalSection_835173C8 */
void ts4l_if_atomic_interlocked_dec_8316F0A8(ts4_word a0)
{
    ts4_word t1;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 12)));
    if ((ts4_word)t1 == 0) {
        ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)((ts4_word)lbl_83531690 + 84));
        ts4l_chunk_table_free_8316ECE0((ts4_word)a0, (ts4_word)0);
        ts4l_import_RtlLeaveCriticalSection_835173C8((ts4_word)((ts4_word)lbl_83531690 + 84));
    }
    return;
}

/* Loader_DLL.xex 0x83177810: if_get u32@0x34, u32@0x2c, u32@0x8, vcall, fn_831769E0, u32@0xb4 */
ts4_word ts4l_if_get_u32_off34_83177810(ts4_word a0, ts4_word a1)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word loc50[6];
    ts4_word t1;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    unsigned short t17;
    ts4_word t18;
    ts4_word t19;
    ts4_word t22;
    ts4_word t25;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 44))) + 8))))((ts4_word)(t1 + 44));
    fn_831769E0((ts4_word)a0);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 180);
    if ((ts4_word)t6 != 0) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t7 != 0) {
            p9 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
        } else {
            p9 = (ts4_word)0;
        }
        p10 = (ts4_word)p9;
    } else {
        p10 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p10;
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
    t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 144);
    ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t12) + 0))) + 56))))((ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 8)) / (ts4_u64)(*(ts4_word *)((char *)(ts4_word)(a0) + 204)));
    t17 = *(unsigned short *)((char *)(ts4_word)(a0) + 216);
    if ((ts4_word)t17 == 2) {
        t18 = *(ts4_word *)((char *)(ts4_word)(a0) + 204);
        t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_s64)((ts4_s64)(ts4_word)(((t18 << 1) / t19) + -12)) * (ts4_s64)(*(ts4_u64 *)((char *)(ts4_word)(a1) + 8)));
    }
    t22 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    t25 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t22) + 44))) + 20))))((ts4_word)(t22 + 44));
    return t25;
}

/* Loader_DLL.xex 0x831779D8: fn  */
void ts4l_fn_831779D8(ts4_word a0, ts4_word a1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a1 + 16));
    vv3 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(a0)) = vv1;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv2;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv3;
    return;
}

/* Loader_DLL.xex 0x831794A0: if_get u32@0x34, u32@0x2c, u32@0x8, vcall, fn_831769E0, u32@0xb4 */
ts4_word ts4l_if_get_u32_off34_831794A0(ts4_word a0, ts4_word a1)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word t1;
    ts4_word t6;
    ts4_word t7;
    ts4_u64 t12;
    ts4_word t14;
    ts4_word t17;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 44))) + 8))))((ts4_word)(t1 + 44));
    fn_831769E0((ts4_word)a0);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 180);
    if ((ts4_word)t6 != 0) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t7 != 0) {
            p9 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
        } else {
            p9 = (ts4_word)0;
        }
        p10 = (ts4_word)p9;
    } else {
        p10 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p10;
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
    t12 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 496);
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)((ts4_u64)t12 / (ts4_u64)((*(ts4_word *)((char *)(ts4_word)(a0) + 64)) << 1));
    t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    t17 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t14) + 44))) + 20))))((ts4_word)(t14 + 44));
    return t17;
}

/* Loader_DLL.xex 0x83182CA8: get u32@0x18 */
void ts4l_get_u32_off18_83182CA8(ts4_word a0, ts4_word a1)
{
    ts4_word locm10[1];
    float t1;
    ts4_word t3;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    *(float *)((char *)locm10 + 0) = ((*(float *)((char *)(ts4_word)(a0) + 56)) * t1);
    t3 = locm10[0];
    *(float *)((char *)(ts4_word)(a0) + 68) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)t3;
    return;
}

/* Loader_DLL.xex 0x83183F90: if_get u32@0x44, interlocked_xchg, u32@0x44, u32@0x0, u32@0x44, u32@0x0 */
void ts4l_if_get_u32_off44_83183F90(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word locm10[1];
    ts4_word t1;
    ts4_word t2;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    ts4_word t14;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
    if ((ts4_word)t1 == 0) {
        t2 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 64)), (long)-1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)t2;
    }
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
    t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
    *(ts4_word *)((char *)(ts4_word)(t7) + 0) = (ts4_word)t6;
    *(ts4_word *)((char *)(ts4_word)(t7) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4));
    *(ts4_word *)((char *)(ts4_word)(t7) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 8));
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 0));
    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a1) + 4));
    t12 = locm10[0];
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)t12;
    *(float *)((char *)locm10 + 0) = (*(float *)((char *)(ts4_word)(a1) + 8));
    t14 = locm10[0];
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)t14;
    return;
}

/* Loader_DLL.xex 0x83186628: get u16@0x28, u32@0x34 */
ts4_word ts4l_get_u16_off28_83186628(ts4_word a0)
{
    unsigned short t1;

    t1 = *(unsigned short *)((char *)(ts4_word)(a0) + 40);
    return ((*(ts4_word *)((char *)(ts4_word)(a0) + 52)) / t1);
}

/* Loader_DLL.xex 0x83187770: if_get u32@0xac, interlocked_xchg, u32@0xac, u32@0xac, fn_833E3AD0, fn_833E3AD0 */
ts4_word ts4l_if_get_u32_offac_83187770(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t8;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
    if ((ts4_word)t1 == 0) {
        t2 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 168)), (long)-1);
        *(ts4_word *)((char *)(ts4_word)(a0) + 172) = (ts4_word)t2;
    }
    fn_833E3AD0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 172)), (ts4_word)a1, (ts4_word)52);
    t8 = fn_833E3AD0((ts4_word)(a0 + 116), (ts4_word)a1, (ts4_word)52);
    return t8;
}

/* Loader_DLL.xex 0x831888B0: loop_get u32@0x34, u32@0x2c, u32@0x2c, u32@0x4, u32@0x0, u32@0x0 */
ts4_word ts4l_loop_get_u32_off34_831888B0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word c4;
    ts4_word lv5;
    ts4_word p7;
    ts4_word p8;
    ts4_word p10;
    ts4_word t1;
    ts4_word t3;
    ts4_word t11;
    ts4_word t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    if ((ts4_word)a1 < (ts4_word)t1) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        p8 = (ts4_word)t3;
        if ((ts4_word)a1 != 0) {
            c4 = (ts4_word)a1;
            lv5 = (ts4_word)t3;
            do {
                p7 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv5) + 4));
                lv5 = p7;
            } while (--c4 != 0);
            p8 = (ts4_word)lv5;
        }
        p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(p8) + 0));
    } else {
        p10 = (ts4_word)0;
    }
    t11 = *(ts4_word *)((char *)(ts4_word)(p10) + 0);
    t14 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t11) + 0))) + 24))))((ts4_word)t11, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t14;
    return t14;
}

/* Loader_DLL.xex 0x83188928: loop_get u32@0x34, u32@0x2c, u32@0x2c, u32@0x4, u32@0x0, u32@0x0 */
ts4_word ts4l_loop_get_u32_off34_83188928(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    ts4_word c4;
    ts4_word lv5;
    ts4_word p7;
    ts4_word p8;
    ts4_word p10;
    ts4_word t1;
    ts4_word t3;
    ts4_word t11;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    if ((ts4_word)a1 < (ts4_word)t1) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        p8 = (ts4_word)t3;
        if ((ts4_word)a1 != 0) {
            c4 = (ts4_word)a1;
            lv5 = (ts4_word)t3;
            do {
                p7 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv5) + 4));
                lv5 = p7;
            } while (--c4 != 0);
            p8 = (ts4_word)lv5;
        }
        p10 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(p8) + 0));
    } else {
        p10 = (ts4_word)0;
    }
    t11 = *(ts4_word *)((char *)(ts4_word)(p10) + 0);
    return ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t11) + 0))) + 8))))((ts4_word)t11, (ts4_word)0, (ts4_word)a4, (ts4_word)a2, (ts4_word)a3, (ts4_word)a5, (ts4_word)a6, (ts4_word)a2);
}

/* Loader_DLL.xex 0x83188AD8: if_get u32@0x0, interlocked_dec, u32@0x0 */
void ts4l_if_get_u32_off0_83188AD8(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_word)t1 == 0) {
        return;
    }
    _InterlockedDecrement((volatile long *)(ts4_word)(t1));
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    return;
}

/* Loader_DLL.xex 0x83188B68: loop_get fn_83188640, u32@0x8, u32@0x10, u32@0x0, u32@0x30, ts4_get_u32_off3ea0_8316F8F0 */
ts4_word ts4l_loop_get_fn_83188640_83188B68(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word t2;
    ts4_word t9;
    ts4_word t12;
    ts4_word t4;
    ts4_word t5;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    do {
        t2 = fn_83188640((ts4_word)(a0 + 20));
        if ((int)t2 == 0) {
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
            if ((ts4_word)t9 != 0) {
                _InterlockedDecrement((volatile long *)(ts4_word)(t9));
                *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
            }
            t12 = ts4l_pool1_clear_831889C8((ts4_word)(a0 + 20));
            return t12;
        }
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
        t5 = *(ts4_word *)((char *)(ts4_word)(t2) + 0);
        ts4_get_u32_off3ea0_8316F8F0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t4) + 48)), (ts4_word)t5);
        ts4l_pool_free_831883E0((ts4_word)t2);
    } while (1);
}

/* Loader_DLL.xex 0x83189098: get u32@0x8, u32@0x4, u32@0x14, fn_833E3AD0 */
void ts4l_get_u32_off8_83189098(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t1;
    ts4_word t2;

    (void)a1;
    (void)a2;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    fn_833E3AD0((ts4_word)a3, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 20)), (ts4_word)(((int)t1 * (int)t2) << 2));
    return;
}

/* Loader_DLL.xex 0x83189970: get u32@0x30, u32@0xb0, u32@0x0, u32@0x28, vcall, ts4l_hr_normalize_83189000 */
ts4_word ts4l_get_u32_off30_83189970(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    ts4_word loc60[2];
    ts4_word t2;
    ts4_word t5;
    ts4_word t7;

    t2 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 48))) + 176);
    t5 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t2) + 0))) + 40))))((ts4_word)t2, (ts4_word)a1, (ts4_word)a2, (ts4_word)1, (ts4_word)(ts4_word)&a3, (ts4_word)1, (ts4_word)(ts4_word)&a4, (ts4_word)((322371584) | 61441), (ts4_word)a5);
    loc60[0] = (ts4_word)t5;
    ts4l_hr_normalize_83189000((ts4_word)(ts4_word)&loc60[0]);
    t7 = loc60[0];
    return t7;
}

/* Loader_DLL.xex 0x8319D610: fn  */
ts4_u64 ts4l_fn_8319D610(void)
{
    ts4_u64 t1;

    t1 = __mftb();
    return t1;
}

/* Loader_DLL.xex 0x8319E3C8: if_atomic interlocked_dec, u8@0x0, ts4l_pool_release_8319D868 */
ts4_word ts4l_if_atomic_interlocked_dec_8319E3C8(ts4_word a0)
{
    ts4_word t1;

    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 16)));
    if ((ts4_word)t1 != 0) {
        return a0;
    }
    *(unsigned char *)((char *)(ts4_word)(a0) + 0) = (unsigned char)15;
    return ts4l_pool_release_8319D868((ts4_word)a0);
}

/* Loader_DLL.xex 0x8319ED80: loop_call_seq u32@0x150, u32@0x0, u32@0x4, ts4l_if_call_seq_fn_8319E2A8_8319EB78, ts4l_if_call_seq_fn_8319E2A8_8319EA78 */
ts4_word ts4l_loop_call_seq_u32_off150_8319ED80(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word lv2;
    ts4_word p5;
    ts4_word p8;
    ts4_word t7;
    ts4_word t6;

    if ((ts4_word)a1 == 0) {
        t7 = ts4l_if_call_seq_fn_8319E2A8_8319EA78((ts4_word)(a0 + 132), (ts4_word)a2);
        p8 = (ts4_word)t7;
    } else {
        lv2 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 336));
        while ((ts4_word)lv2 != 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 0)) != (ts4_word)a1) {
            p5 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv2) + 4));
            lv2 = p5;
        }
        t6 = ts4l_if_call_seq_fn_8319E2A8_8319EB78((ts4_word)(a0 + 132), (ts4_word)lv2, (ts4_word)a2);
        p8 = (ts4_word)t6;
    }
    return ((p8 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x831A3180: if_call_seq ts4l_if_call_seq_u16_off0_831A2D90, u16@0xe, ts4l_if_call_seq_u16_off0_831A2D90, u16@0xe, fn_833E3A30 */
ts4_word ts4l_if_call_seq_ts4l_if_call_seq_u16_off0_831A2D90_831A3180(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p6;
    ts4_word p9;
    ts4_word t1;
    ts4_word t3;
    ts4_word t10;

    t1 = ts4l_if_call_seq_u16_off0_831A2D90((ts4_word)a2);
    if ((ts4_word)(t1 & 0xffff) != 1) {
        t3 = ts4l_if_call_seq_u16_off0_831A2D90((ts4_word)a2);
        if ((ts4_word)(t3 & 0xffff) != 3) {
            p6 = (ts4_word)0;
        } else {
            p6 = (ts4_word)((((*(unsigned short *)((char *)(ts4_word)(a2) + 14)) + -8) == 0) ? 128 : 0);
        }
        p9 = (ts4_word)p6;
    } else {
        p9 = (ts4_word)((((*(unsigned short *)((char *)(ts4_word)(a2) + 14)) + -8) == 0) ? 128 : 0);
    }
    t10 = fn_833E3A30((ts4_word)a0, (ts4_word)p9, (ts4_word)a1);
    return t10;
}

/* Loader_DLL.xex 0x831A3648: if_get u32@0x3c, u32@0x2c, u32@0x38, u32@0x2c, u32@0x28 */
void ts4l_if_get_u32_off3c_831A3648(ts4_word a0)
{
    int t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
    if ((int)t1 == 0) {
        return;
    }
    __emit(0x7C2004AC);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)t2;
    return;
}

/* Loader_DLL.xex 0x831B43E0: call_seq fn_833E3A30, u32@0x804, u32@0x800, u32@0x808, u32@0x80c */
ts4_word ts4l_call_seq_fn_833E3A30_831B43E0(ts4_word a0, ts4_word a1, float f1, ts4_word a3, float f2, ts4_word a5, float f3)
{
    float t2;

    fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)2048);
    *(float *)((char *)(ts4_word)(a0) + 2064) = f1;
    *(float *)((char *)(ts4_word)(a0) + 2068) = f2;
    *(float *)((char *)(ts4_word)(a0) + 2072) = f3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2052) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2048) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2056) = (ts4_word)a3;
    t2 = *(float *)lbl_830009F8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2060) = (ts4_word)a5;
    *(float *)((char *)(ts4_word)(a0) + 2076) = t2;
    *(float *)((char *)(ts4_word)(a0) + 2080) = t2;
    *(float *)((char *)(ts4_word)(a0) + 2084) = t2;
    return a0;
}

/* Loader_DLL.xex 0x831B49F0: call_seq fn_833E3A30, u32@0x404, u32@0x400, u32@0x408, u32@0x40c */
ts4_word ts4l_call_seq_fn_833E3A30_831B49F0(ts4_word a0, ts4_word a1, float f1)
{
    float t2;

    fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)1024);
    *(float *)((char *)(ts4_word)(a0) + 1040) = f1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 1028) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 1024) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 1032) = (ts4_word)a1;
    t2 = *(float *)lbl_830009F8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 1036) = (ts4_word)a1;
    *(float *)((char *)(ts4_word)(a0) + 1044) = t2;
    *(float *)((char *)(ts4_word)(a0) + 1048) = t2;
    return a0;
}

/* Loader_DLL.xex 0x831B4A68: call_seq fn_833E3A30, u32@0x804, u32@0x800, u32@0x808, u32@0x80c */
ts4_word ts4l_call_seq_fn_833E3A30_831B4A68(ts4_word a0, ts4_word a1, float f1)
{
    float t2;

    fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)2048);
    *(float *)((char *)(ts4_word)(a0) + 2064) = f1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2052) = (ts4_word)(a1 << 1);
    *(ts4_word *)((char *)(ts4_word)(a0) + 2048) = (ts4_word)0;
    t2 = *(float *)lbl_830009F8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2056) = (ts4_word)(a1 << 1);
    *(float *)((char *)(ts4_word)(a0) + 2068) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 2060) = (ts4_word)(a1 << 1);
    *(float *)((char *)(ts4_word)(a0) + 2072) = t2;
    *(float *)((char *)(ts4_word)(a0) + 2076) = t2;
    return a0;
}

/* Loader_DLL.xex 0x831BA020: call_seq fn_833E3A30, u32@0x2004, u32@0x2000, u32@0x2008, u32@0x200c */
ts4_word ts4l_call_seq_fn_833E3A30_831BA020(ts4_word a0, ts4_word a1, float f1, ts4_word a3, float f2, ts4_word a5, float f3)
{
    float t2;

    fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)8192);
    *(float *)((char *)(ts4_word)(a0) + 8208) = f1;
    *(float *)((char *)(ts4_word)(a0) + 8212) = f2;
    *(float *)((char *)(ts4_word)(a0) + 8216) = f3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8196) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8192) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8200) = (ts4_word)a3;
    t2 = *(float *)lbl_830009F8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8204) = (ts4_word)a5;
    *(float *)((char *)(ts4_word)(a0) + 8220) = t2;
    *(float *)((char *)(ts4_word)(a0) + 8224) = t2;
    *(float *)((char *)(ts4_word)(a0) + 8228) = t2;
    return a0;
}

/* Loader_DLL.xex 0x831BAEB8: if_tail fn_831BADA0, fn_831BA9E8, fn_831BAA70, fn_831BA0B0 */
void ts4l_if_tail_fn_831BADA0_831BAEB8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    if ((ts4_word)a2 == 1) {
        if ((ts4_word)a0 == 0) {
            return;
        }
        fn_831BA0B0((ts4_word)a0);
        return;
    }
    if ((ts4_word)a2 == 2) {
        if ((ts4_word)a0 == 0) {
            return;
        }
        fn_831BAA70((ts4_word)a0);
        return;
    }
    if ((ts4_word)a1 == 1) {
        if ((ts4_word)a0 == 0) {
            return;
        }
        fn_831BA9E8((ts4_word)a0);
        return;
    }
    if ((ts4_word)a0 == 0) {
        return;
    }
    fn_831BADA0((ts4_word)a0);
    return;
}

/* Loader_DLL.xex 0x831C9B68: fn  */
float ts4l_fn_831C9B68(float f1, float f2)
{
    return ((float)sqrt((double)(f1 / f2)));
}

/* Loader_DLL.xex 0x831CE240: if_call_seq u32@0x0, ts4l_if_tail_fn_83413AE8_8340D830, u32@0x4, ts4l_if_tail_fn_83413AE8_8340D830, u32@0x50, u32@0x0 */
void ts4l_if_call_seq_u32_off0_831CE240(ts4_word a0)
{
    ts4_word t5;
    ts4_word t10;

    if ((ts4_word)a0 != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)((613154816) | 32768));
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)((613154816) | 32768));
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 80);
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
        if ((ts4_word)t5 != 0) {
            ts4l_if_call_seq_u32_off0_83201D50((ts4_word)t5);
        }
        ts4_fn_83201518((ts4_word)a0);
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)a0, (ts4_word)((613154816) | 32768));
        t10 = ts4_fn_832014F8((ts4_word)(ts4_word)lbl_83019690);
        ts4_fn_83201508((ts4_word)t10);
    }
    return;
}

/* Loader_DLL.xex 0x831CFA08: if_call_seq u32@0x0, u32@0x0, ts4_tailcall_fn_8340D830_831BB278, u32@0x0, u32@0x4, ts4_tailcall_fn_8340D830_831BB278 */
void ts4l_if_call_seq_u32_off0_831CFA08(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t8;
    ts4_word t11;
    ts4_word t14;

    if ((ts4_word)a0 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_word)t2 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
        }
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
        if ((ts4_word)t5 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t5);
            *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        if ((ts4_word)t8 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t8);
            *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
        }
        t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 160);
        if ((ts4_word)t11 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t11);
            *(ts4_word *)((char *)(ts4_word)(a0) + 160) = (ts4_word)0;
        }
        t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 164);
        if ((ts4_word)t14 != 0) {
            ts4_tailcall_fn_8340D830_831BB278((ts4_word)t14);
            *(ts4_word *)((char *)(ts4_word)(a0) + 164) = (ts4_word)0;
        }
    }
    return;
}

/* Loader_DLL.xex 0x831F2F80: addr lbl_8353AE50, interlocked_inc */
ts4_word ts4l_addr_lbl_8353AE50_831F2F80(void)
{
    ts4_word t1;

    t1 = _InterlockedIncrement((volatile long *)(ts4_word)((ts4_word)lbl_8353AE50));
    return t1;
}

/* Loader_DLL.xex 0x831F4A10: if_get u32@0x0, lbl_830081E0, u32@0x0, vcall, u32@0x0, lbl_830088B4 */
ts4_word ts4l_if_get_u32_off0_831F4A10(ts4_word a0, ts4_word a1)
{
    ts4_word p7;
    int t3;
    ts4_word t6;

    t3 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 0))) + 0))))((ts4_word)a1, (ts4_word)(ts4_word)lbl_830081E0, (ts4_word)(a0 + 252));
    p7 = (ts4_word)t3;
    if ((int)t3 >= 0) {
        t6 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a1) + 0))) + 0))))((ts4_word)a1, (ts4_word)(ts4_word)lbl_830088B4, (ts4_word)(a0 + 256));
        p7 = (ts4_word)(((((2147483648) | 16386) - t6) != 0) ? t6 : 0);
    }
    return p7;
}

/* Loader_DLL.xex 0x831F4B98: if_atomic interlocked_xchg, u32@0xb8, u32@0x0, u32@0x4, u32@0x4, u32@0x0 */
void ts4l_if_atomic_interlocked_xchg_831F4B98(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;

    t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 240)), (long)0);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
    if ((ts4_word)t2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t2) + 4));
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 188);
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)(t5 - (*(ts4_word *)((char *)(ts4_word)(t4) + 0)));
    } else {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(t1) + 4) = (ts4_word)0;
    }
    *(ts4_u64 *)((char *)(ts4_word)(t1) + 8) = (ts4_u64)(*(ts4_u64 *)((char *)(ts4_word)(a0) + 200));
    __emit(0x7C2004AC);
    *(ts4_word *)((char *)(ts4_word)((a0 + 240)) + 0) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 248) = (ts4_word)1;
    return;
}

/* Loader_DLL.xex 0x831F59A0: loop_get u32@0xb8, lbl_83025C68, u32@0x0, u32@0x24, u32@0x24, ts4l_pool_release_831F45E8 */
ts4_word ts4l_loop_get_u32_offb8_831F59A0(ts4_word a0)
{
    ts4_word t1;
    int t3;
    ts4_word t7;
    ts4_word t13;
    ts4_word t20;
    ts4_word t24;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_83025C68;
    if ((ts4_word)t1 != 0) {
        t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 36);
        if ((int)t3 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)0;
        } else {
            ts4l_pool_release_831F45E8((ts4_word)t1);
        }
    }
    do {
        t7 = fn_831F4D48((ts4_word)(a0 + 132));
        if ((ts4_word)t7 == 0) {
            t13 = *(ts4_word *)((char *)(ts4_word)(a0) + 252);
            if ((ts4_word)t13 != 0) {
                ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t13) + 0))) + 36))))((ts4_word)t13);
            }
            ts4l_if_get_u32_off0_831F44D0((ts4_word)(a0 + 252));
            ts4l_if_get_u32_off0_831F4520((ts4_word)(a0 + 256));
            t20 = *(ts4_word *)((char *)(ts4_word)(a0) + 120);
            if ((ts4_word)t20 != 0) {
                ts4l_pool_release_831F45E8((ts4_word)t20);
                *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
            }
            *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
            fn_831F5800((ts4_word)(a0 + 132));
            t24 = ts4l_loop_get_u32_off8_8320C2A8((ts4_word)a0);
            return t24;
        }
        t10 = *(ts4_word *)((char *)(ts4_word)(t7) + 36);
        if ((int)t10 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t7) + 36) = (ts4_word)0;
        } else {
            ts4l_pool_release_831F45E8((ts4_word)t7);
        }
    } while (1);
}

/* Loader_DLL.xex 0x8321BAD8: if_call_seq ts4l_msg_ctor_8321B990, fn_83109390 */
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_8321B990_8321BAD8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p7;
    ts4_word p8;
    ts4_word loc50[4];
    ts4_word loc60[8];
    int t2;
    int t4;
    float t5;
    float t6;

    ts4l_msg_ctor_8321B990((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0]);
    t2 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&loc60[0]);
    p8 = (ts4_word)t2;
    if ((int)t2 >= 0) {
        t4 = loc60[2];
        if ((int)t4 == 0) {
            p7 = (ts4_word)((2150629376) | 17);
        } else {
            t5 = *(float *)((char *)loc50 + 0);
            t6 = *(float *)((char *)loc50 + 4);
            *(float *)((char *)(ts4_word)(a1) + 0) = t5;
            *(float *)((char *)(ts4_word)(a2) + 0) = t6;
            p7 = (ts4_word)0;
        }
        p8 = (ts4_word)p7;
    }
    return p8;
}

/* Loader_DLL.xex 0x8321BBA8: if_call_seq u32@0x0, ts4l_msg_write_8321B9C8, fn_830FFB68, fn_83109390 */
ts4_word ts4l_if_call_seq_u32_off0_8321BBA8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p6;
    ts4_word loc50[4];
    ts4_word loc60[8];
    int t1;
    ts4_word t4;
    ts4_word t5;

    (void)a0;
    t1 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
    if ((int)t1 != 4) {
        p6 = (ts4_word)((2147942400) | 87);
    } else {
        ts4l_msg_write_8321B9C8((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0], (*(float *)((char *)(ts4_word)(a2) + 4)));
        t4 = fn_830FFB68((ts4_word)a1);
        t5 = fn_83109390((ts4_word)t4, (ts4_word)(ts4_word)&loc60[0]);
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* Loader_DLL.xex 0x83220AD8: if_atomic interlocked_dec, u32@0x30, u32@0x34 */
ts4_word ts4l_if_atomic_interlocked_dec_83220AD8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t2;

    _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 640)));
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
    if ((ts4_word)t2 == 0) {
        return a0;
    }
    return ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t2))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 52)), (ts4_word)a1, (ts4_word)a2);
}

/* Loader_DLL.xex 0x83220B18: if_atomic interlocked_dec, u32@0x30, u32@0x34 */
ts4_word ts4l_if_atomic_interlocked_dec_83220B18(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word t2;

    _InterlockedDecrement((volatile long *)(ts4_word)((a1 + 640)));
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 48);
    if ((ts4_word)t2 == 0) {
        return a0;
    }
    return ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))(t2))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 52)), (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
}

/* Loader_DLL.xex 0x83221608: if_atomic interlocked_dec, u32@0x110, u32@0x11c */
ts4_word ts4l_if_atomic_interlocked_dec_83221608(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word t2;

    _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 368)));
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 272);
    if ((ts4_word)t2 == 0) {
        return a0;
    }
    return ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t2))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 284)), (ts4_word)a1, (ts4_word)a2);
}

/* Loader_DLL.xex 0x83222E78: call_seq ts4l_import_DbgPrint_83517648 */
ts4_word ts4l_call_seq_ts4l_import_DbgPrint_83517648_83222E78(ts4_word a0, ...)
{
    ts4_va_list ap;
    ts4_word t1;

    TS4_VA_START(ap, a0);
    t1 = ts4l_import_DbgPrint_83517648((ts4_word)a0, (ts4_word)(ts4_word)&ap);
    return t1;
}

/* Loader_DLL.xex 0x83225900: get u32@0x34, u32@0x30 */
ts4_word ts4l_get_u32_off34_83225900(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    return ((ts4_word)t1 >= (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 48)));
}

/* Loader_DLL.xex 0x8322E408: call_seq fn_8322D9A0 */
ts4_word ts4l_call_seq_fn_8322D9A0_8322E408(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word loc50[2];
    ts4_word t1;

    loc50[0] = (ts4_word)0;
    t1 = fn_8322D9A0((ts4_word)a0, (ts4_word)(ts4_word)&a1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a2, (ts4_word)0, (ts4_word)0);
    return t1;
}

/* Loader_DLL.xex 0x8322EDA0: if_get u32@0x38, u32@0x34, u32@0x38, interlocked_dec, u32@0x38, interlocked_dec */
void ts4l_if_get_u32_off38_8322EDA0(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)(t1 + 1);
    if ((ts4_word)(t1 + 1) >= (ts4_word)t2) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)0;
        _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 68)));
        return;
    }
    _InterlockedDecrement((volatile long *)(ts4_word)((a0 + 68)));
    return;
}

/* Loader_DLL.xex 0x83264708: fn  */
float ts4l_fn_83264708(float f1, float f2)
{
    return ((float)sqrt((double)(f1 / f2)));
}

/* Loader_DLL.xex 0x83268DE0: if_get u32@lbl_8353AF34, u32@lbl_8353AF34, u32@0x0, u32@0x18 */
void ts4l_if_get_u32_lbl_8353AF34_83268DE0(ts4_word a0)
{
    ts4_word t2;

    if ((ts4_word)a0 == 0) {
        return;
    }
    t2 = *(volatile ts4_word *)lbl_8353AF34;
    if ((ts4_word)t2 == 0) {
        return;
    }
    ((void (*)(ts4_word, ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t2) + 0))) + 24))))((ts4_word)t2, (ts4_word)a0);
    return;
}

/* Loader_DLL.xex 0x83278B98: if_get u32@0x2e0, u32@0x10, u32@0x2e0, u32@0x10, u32@0x3c04, u32@0x3c48 */
ts4_word ts4l_if_get_u32_off2e0_83278B98(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p19;
    ts4_word p20;
    ts4_word p21;
    ts4_word p22;
    ts4_word p28;
    ts4_word p29;
    ts4_word p30;
    ts4_word p31;
    ts4_word t3;
    int t4;
    int t7;
    int t23;
    ts4_word t26;
    ts4_word t27;
    ts4_word t24;
    ts4_word t25;
    int t10;
    ts4_u64 t14;
    ts4_word t17;
    ts4_word t18;
    ts4_word t15;
    ts4_word t16;
    ts4_word t12;
    ts4_word t13;

    if ((ts4_word)a0 == 0) {
        return -3;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 736);
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 16);
    if (((int)t4 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(t3) + 15364)) == 0) && (int)(*(ts4_word *)((char *)(ts4_word)(t3) + 15432)) == 0) {
        return -4;
    }
    t7 = *(ts4_word *)((char *)(ts4_word)(t3) + 15536);
    if ((int)t7 < 7) {
        t23 = *(ts4_word *)((char *)(ts4_word)(t3) + 14888);
        if ((int)t23 != 0) {
            t26 = *(ts4_word *)((char *)(ts4_word)(t3) + 14912);
            t27 = *(ts4_word *)((char *)(ts4_word)(t3) + 14916);
            p28 = (ts4_word)t26;
            p29 = (ts4_word)t27;
        } else {
            t24 = *(ts4_word *)((char *)(ts4_word)(t3) + 156);
            t25 = *(ts4_word *)((char *)(ts4_word)(t3) + 160);
            p28 = (ts4_word)t24;
            p29 = (ts4_word)t25;
        }
        p30 = (ts4_word)p28;
        p31 = (ts4_word)p29;
    } else {
        t10 = *(ts4_word *)((char *)(ts4_word)(t3) + 21888);
        if ((int)t10 == 1 && (int)(*(ts4_word *)((char *)(ts4_word)(t3) + 14836)) > 0) {
            t14 = *(ts4_u64 *)((char *)(ts4_word)(t3) + 3632);
            if ((ts4_s64)t14 > (ts4_s64)1) {
                t17 = *(ts4_word *)((char *)(ts4_word)(t3) + 22084);
                t18 = *(ts4_word *)((char *)(ts4_word)(t3) + 22088);
                p19 = (ts4_word)t17;
                p20 = (ts4_word)t18;
            } else {
                t15 = *(ts4_word *)((char *)(ts4_word)(t3) + 156);
                t16 = *(ts4_word *)((char *)(ts4_word)(t3) + 160);
                p19 = (ts4_word)t15;
                p20 = (ts4_word)t16;
            }
            p21 = (ts4_word)p19;
            p22 = (ts4_word)p20;
        } else {
            t12 = *(ts4_word *)((char *)(ts4_word)(t3) + 156);
            t13 = *(ts4_word *)((char *)(ts4_word)(t3) + 160);
            p21 = (ts4_word)t12;
            p22 = (ts4_word)t13;
        }
        p30 = (ts4_word)p21;
        p31 = (ts4_word)p22;
    }
    if ((ts4_word)a1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p30;
    }
    if ((ts4_word)a2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)p31;
    }
    return 0;
}

/* Loader_DLL.xex 0x8327F928: if_addr lbl_8303AE10, u32@0x0, ts4_tailcall_fn_833E74C0_833E1758 */
void ts4l_if_addr_lbl_8303AE10_8327F928(ts4_word a0)
{
    if ((ts4_word)a0 == 0) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8303AE10;
    ts4_tailcall_fn_833E74C0_833E1758((ts4_word)a0);
    return;
}

/* Loader_DLL.xex 0x8327F948: call_seq ts4l_import_vsprintf_83517958 */
ts4_word ts4l_call_seq_ts4l_import_vsprintf_83517958_8327F948(ts4_word a0, ...)
{
    ts4_va_list ap;
    ts4_word loc60[250];
    ts4_word t1;

    TS4_VA_START(ap, a0);
    t1 = ts4l_import_vsprintf_83517958((ts4_word)(ts4_word)&loc60[0], (ts4_word)a0, (ts4_word)(ts4_word)ap);
    return t1;
}

/* Loader_DLL.xex 0x83281028: if_call_seq u32@0xc, u32@0xc, ts4_if_get_u32_off3c_8328B5B8, u32@0xc, u32@0x10, ts4_if_get_u32_off3c_8328B5B8 */
void ts4l_if_call_seq_u32_offc_83281028(ts4_word a0, ts4_word a1)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t8;
    ts4_word t11;

    if ((ts4_word)a1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 12);
        if ((ts4_word)t2 != 0) {
            ts4_if_get_u32_off3c_8328B5B8((ts4_word)a0, (ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)0;
        }
        t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
        if ((ts4_word)t5 != 0) {
            ts4_if_get_u32_off3c_8328B5B8((ts4_word)a0, (ts4_word)t5);
            *(ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)0;
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a1) + 20);
        if ((ts4_word)t8 != 0) {
            ts4_if_get_u32_off3c_8328B5B8((ts4_word)a0, (ts4_word)t8);
            *(ts4_word *)((char *)(ts4_word)(a1) + 20) = (ts4_word)0;
        }
        t11 = *(ts4_word *)((char *)(ts4_word)(a1) + 624);
        if ((ts4_word)t11 != 0) {
            ts4_if_get_u32_off3c_8328B5B8((ts4_word)a0, (ts4_word)t11);
            *(ts4_word *)((char *)(ts4_word)(a1) + 624) = (ts4_word)0;
        }
    }
    return;
}

/* Loader_DLL.xex 0x8329FFC0: if_get u32@0x3a0, ts4l_import_RtlEnterCriticalSection_835173A8 */
void ts4l_if_get_u32_off3a0_8329FFC0(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
    if ((ts4_word)t1 == 0) {
        return;
    }
    ts4l_import_RtlEnterCriticalSection_835173A8((ts4_word)t1);
    return;
}

/* Loader_DLL.xex 0x8329FFD8: if_get u32@0x3a0, ts4l_import_RtlLeaveCriticalSection_835173C8 */
void ts4l_if_get_u32_off3a0_8329FFD8(ts4_word a0)
{
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 928);
    if ((ts4_word)t1 == 0) {
        return;
    }
    ts4l_import_RtlLeaveCriticalSection_835173C8((ts4_word)t1);
    return;
}

/* Loader_DLL.xex 0x832A0210: call_seq fn_8340BCE8 */
ts4_u64 ts4l_call_seq_fn_8340BCE8_832A0210(void)
{
    ts4_word loc50[2];

    fn_8340BCE8((ts4_word)(ts4_word)&loc50[0]);
    return ((ts4_s64)(*(ts4_u64 *)((char *)loc50 + 0)) >> 12);
}

/* Loader_DLL.xex 0x832A3B30: if_atomic interlocked_xchg, u32@0xa8, ts4l_pool_unmark_8328A398 */
ts4_word ts4l_if_atomic_interlocked_xchg_832A3B30(ts4_word a0, ts4_word a1)
{
    ts4_word t1;

    if ((ts4_word)a1 == 0) {
        return a0;
    }
    t1 = _InterlockedExchange((volatile long *)(ts4_word)(a1), (long)0);
    if ((ts4_word)t1 == 0) {
        return a0;
    }
    return ts4l_pool_unmark_8328A398((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 168)), (ts4_word)t1);
}

/* Loader_DLL.xex 0x832A8920: if_atomic interlocked_xchg, u32@0x6070, fn_83352FA0, u32@0x6070, ts4l_signal_events_8329FF70 */
void ts4l_if_atomic_interlocked_xchg_832A8920(ts4_word a0)
{
    ts4_word t1;

    t1 = _InterlockedExchange((volatile long *)(ts4_word)(((a0 + 65536) + -20296)), (long)0);
    if ((ts4_word)t1 != 0) {
        fn_83352FA0((ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 24688)) + 80), (ts4_word)t1);
        ts4l_signal_events_8329FF70((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 24688)));
    }
    return;
}

/* Loader_DLL.xex 0x832BF670: if_call_seq u32@0x14, u32@0x14, ts4_tailcall_fn_8340D830_832863B0, u32@0x14, u32@0x18, ts4_tailcall_fn_8340D830_832863B0 */
void ts4l_if_call_seq_u32_off14_832BF670(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t8;
    ts4_word t11;
    ts4_word t14;
    ts4_word t17;
    ts4_word t20;

    if ((ts4_word)a0 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
        if ((ts4_word)t2 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
        }
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
        if ((ts4_word)t5 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t5);
            *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        if ((ts4_word)t8 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t8);
            *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)0;
        }
        t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
        if ((ts4_word)t11 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t11);
            *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
        }
        t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
        if ((ts4_word)t14 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t14);
            *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)0;
        }
        t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 64);
        if ((ts4_word)t17 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t17);
            *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
        }
        t20 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
        if ((ts4_word)t20 != 0) {
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)t20);
            *(ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
        }
        ts4_tailcall_fn_8340D830_832863B0((ts4_word)a0);
    }
    return;
}

/* Loader_DLL.xex 0x832C54C0: if_get u32@0x3cfc, u32@0x3cd4, u32@0x3cd8, u32@0xf8c, u32@0x3cd4, u32@0x3cd8 */
void ts4l_if_get_u32_off3cfc_832C54C0(ts4_word a0)
{
    int t1;
    ts4_word t5;
    ts4_word t4;
    ts4_word t3;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 15612);
    if ((int)t1 < 0) {
        return;
    }
    if ((int)t1 > 4) {
        return;
    }
    if ((int)t1 == 4) {
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 3980);
        *(ts4_word *)((char *)(ts4_word)(a0) + 15572) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 15576) = (ts4_word)1;
        fn_832E6B28((ts4_word)0, (ts4_word)t5);
        return;
    }
    if ((int)t1 == 3) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 3980);
        *(ts4_word *)((char *)(ts4_word)(a0) + 15572) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 15576) = (ts4_word)1;
        fn_832E6B28((ts4_word)1, (ts4_word)t4);
        return;
    }
    if ((int)t1 == 2) {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 3980);
        *(ts4_word *)((char *)(ts4_word)(a0) + 15572) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 15576) = (ts4_word)0;
        fn_832E6B28((ts4_word)0, (ts4_word)t3);
        return;
    }
    if ((int)t1 == 1) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 3980);
        *(ts4_word *)((char *)(ts4_word)(a0) + 15572) = (ts4_word)t1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 15576) = (ts4_word)0;
        fn_832E6B28((ts4_word)1, (ts4_word)t2);
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 15572) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 15576) = (ts4_word)0;
    return;
}

/* Loader_DLL.xex 0x832CB680: fn  */
void ts4l_fn_832CB680(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __dcbt((int)(a2), (void *)(a0));
    __dcbt((int)((a1 + a2)), (void *)(a0));
    return;
}

/* Loader_DLL.xex 0x8332AA78: if_tailcall fn_83413AE8 */
void ts4l_if_tailcall_fn_83413AE8_8332AA78(ts4_word a0)
{
    if ((ts4_word)a0 == 0) {
        return;
    }
    fn_83413AE8((ts4_word)a0);
    return;
}

/* Loader_DLL.xex 0x8332B8C0: if_call_seq u32@0x0, u32@0x24, ts4_tailcall_fn_8340D830_832863B0, u32@0x24, u32@0x30, ts4_tailcall_fn_8340D830_832863B0 */
void ts4l_if_call_seq_u32_off0_8332B8C0(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;
    ts4_word t8;
    ts4_word t11;

    if ((ts4_word)a0 != 0) {
        t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_word)t1 != 0) {
            t2 = *(ts4_word *)((char *)(ts4_word)(t1) + 36);
            if ((ts4_word)t2 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t2);
                *(ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)0;
            }
            t5 = *(ts4_word *)((char *)(ts4_word)(t1) + 48);
            if ((ts4_word)t5 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t5);
                *(ts4_word *)((char *)(ts4_word)(t1) + 48) = (ts4_word)0;
            }
            t8 = *(ts4_word *)((char *)(ts4_word)(t1) + 28);
            if ((ts4_word)t8 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t8);
                *(ts4_word *)((char *)(ts4_word)(t1) + 28) = (ts4_word)0;
            }
            t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
            if ((ts4_word)t11 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t11);
                *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
            }
        }
    }
    return;
}

/* Loader_DLL.xex 0x8332C0D8: if_call_seq fn_8332BAE0, fn_8332BAE0, fn_8332BE28, fn_8332BE28 */
void ts4l_if_call_seq_fn_8332BAE0_8332C0D8(ts4_word a0, ts4_word a1, ts4_word a2, int a3, int a4, int a5, int a6)
{

    if ((int)a4 > 0) {
        if ((int)a5 == 0) {
            if ((int)a6 != 0 && (int)a6 != 4) {
                fn_8332BAE0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
            }
        } else {
            fn_8332BAE0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        }
    }
    if ((int)a3 > 0) {
        if ((int)a5 == 0) {
            if ((int)a6 != 0 && (int)a6 != 8) {
                fn_8332BE28((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
            }
        } else {
            fn_8332BE28((ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
        }
    }
    return;
}

/* Loader_DLL.xex 0x8332C240: if_call_seq u32@0x0, u32@0xc, ts4_tailcall_fn_8340D830_832863B0, u32@0xc, u32@0x0, ts4_tailcall_fn_8340D830_832863B0 */
void ts4l_if_call_seq_u32_off0_8332C240(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t5;

    if ((ts4_word)a0 != 0) {
        t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_word)t1 != 0) {
            t2 = *(ts4_word *)((char *)(ts4_word)(t1) + 12);
            if ((ts4_word)t2 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t2);
                *(ts4_word *)((char *)(ts4_word)(t1) + 12) = (ts4_word)0;
            }
            t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
            if ((ts4_word)t5 != 0) {
                ts4_tailcall_fn_8340D830_832863B0((ts4_word)t5);
                *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
            }
        }
    }
    return;
}
