/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Swing_DLL.xex, Xbox 360,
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
#include "ts4_vector.h"
double sqrt(double);
#ifdef _MSC_VER
#pragma intrinsic(sqrt)
#endif

extern char lbl_88001978[];
extern char lbl_88001A00[];
extern char lbl_88001A20[];
extern char lbl_88001A68[];
extern char lbl_8803BD08[];
extern char lbl_8803E670[];
extern char lbl_88042CEC[];
extern char lbl_8807FF74[];
extern char lbl_8808001C[];
extern char lbl_88080AD8[];
extern char lbl_88080C84[];
extern char lbl_88081810[];
extern char lbl_8808356C[];
extern char lbl_8808804C[];
extern char lbl_8808DE60[];
extern char lbl_8808E0DC[];
extern char lbl_8808E7A0[];
extern char lbl_88B3C350[];
extern char lbl_88B3C430[];
extern char lbl_88CACF08[];
extern char lbl_88CAD550[];
extern char lbl_88D259F0[];
ts4_word KeTlsGetValue();
ts4_word fn_88408BE8();
ts4_word fn_88412508(ts4_word, ts4_word, float, float, ts4_word, ts4_word, ts4_word, ts4_word);
ts4_word fn_8841A510();
ts4_word fn_8841F998();
ts4_word fn_88425AF8();
ts4_word fn_88473508();
ts4_word fn_88474120();
ts4_word fn_88475538();
ts4_word fn_88524128();
ts4_word fn_885EC530();
ts4_word fn_885F4D10();
ts4_word ts4_get_u32_off0_88428980();
ts4_word ts4_get_u32_off7c_8846AA28();
ts4_word ts4_if_call_seq_u32_off4_88428890();
ts4_word ts4_tailcall_fn_8841FDB8_8841FF98();

/* Swing_DLL.xex 0x884089E0: call_seq u32@0x28, fn_88408BE8, lbl_8803BD08, u32@0x0, u32@0x84, u32@0x88 */
ts4_word ts4_call_seq_u32_off28_884089E0(ts4_word a0, ts4_word a1)
{
    __vector4 vv7;
    __vector4 vv8;

    fn_88408BE8((ts4_word)a0, (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 40)));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8803BD08;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 132) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 136) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 140) = (ts4_word)(2147483648);
    *(volatile float *)((char *)(ts4_word)(a0) + 60) = (*(float *)((char *)(ts4_word)(a1) + 60));
    *(volatile float *)((char *)(ts4_word)(a0) + 64) = (*(float *)((char *)(ts4_word)(a1) + 64));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 68));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 72) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 72));
    vv7 = *(__vector4 *)((ts4_word)(a1 + 80));
    *(__vector4 *)((ts4_word)(a0 + 80)) = vv7;
    vv8 = *(__vector4 *)((ts4_word)(a1 + 96));
    *(__vector4 *)((ts4_word)(a0 + 96)) = vv8;
    *(volatile float *)((char *)(ts4_word)(a0) + 112) = (*(float *)((char *)(ts4_word)(a1) + 112));
    *(volatile float *)((char *)(ts4_word)(a0) + 116) = (*(float *)((char *)(ts4_word)(a1) + 116));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 120));
    *(volatile float *)((char *)(ts4_word)(a0) + 124) = (*(float *)((char *)(ts4_word)(a1) + 124));
    *(volatile float *)((char *)(ts4_word)(a0) + 128) = (*(float *)((char *)(ts4_word)(a1) + 128));
    return a0;
}

/* Swing_DLL.xex 0x88412378: get lbl_8803E670 */
void ts4_get_lbl_8803E670_88412378(float f1, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv3;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    ts4_word locm10[1];
    float t1;
    float t2;
    float t4;

    (void)a1;
    t1 = *(float *)((char *)(ts4_word)(a2) + 0);
    t2 = *(float *)((char *)(ts4_word)(a2) + 4);
    vv3 = *(__vector4 *)((ts4_word)(a3));
    t4 = *(float *)lbl_88001A68;
    vv5 = *(__vector4 *)((ts4_word)(a3 + 16));
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8803E670));
    *(float *)((char *)locm10 + 0) = ((t4 / ((t2 - f1) + (f1 - t1))) * (f1 - t1));
    vv7 = __lvlx((void *)((ts4_word)&locm10[0]), 0);
    vv8 = __vspltw(vv7, 0);
    vv9 = __vspltw(vv8, 0);
    vv10 = __vsubfp(vv6, vv9);
    vv11 = __vmulfp(vv10, vv3);
    vv12 = __vmaddfp(vv9, vv5, vv11);
    *(__vector4 *)((ts4_word)(a4)) = vv12;
    return;
}

/* Swing_DLL.xex 0x88412AA0: if_call_seq lbl_88B3C430, fn_88412508, lbl_88B3C430, u32@0x0, u32@0x0 */
ts4_word ts4_if_call_seq_lbl_88B3C430_88412AA0(ts4_word a0, float f1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    __vector4 vv2;
    __vector4 vv4;
    ts4_word p5;
    ts4_word loc50[4];
    float t1;
    ts4_word t3;

    if ((ts4_word)(a3 & 0xff) == 0) {
        vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88B3C430));
        *(__vector4 *)((ts4_word)(a6)) = vv4;
        p5 = (ts4_word)a0;
    } else {
        t1 = *(float *)((char *)(ts4_word)(a0) + 60);
        vv2 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88B3C430));
        *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv2;
        t3 = fn_88412508((ts4_word)a5, (ts4_word)a2, t1, f1, (ts4_word)a3, (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a6);
        p5 = (ts4_word)t3;
    }
    *(ts4_word *)((char *)(ts4_word)(a5) + 0) = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a5) + 0)) + 3) & 0xfffffffc);
    return p5;
}

/* Swing_DLL.xex 0x88412B30: if_call_seq lbl_88B3C430, fn_88412508, lbl_88B3C430, u32@0x0, u32@0x0 */
ts4_word ts4_if_call_seq_lbl_88B3C430_88412B30(ts4_word a0, float f1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    __vector4 vv2;
    __vector4 vv4;
    ts4_word p5;
    ts4_word loc50[4];
    float t1;
    ts4_word t3;

    if ((ts4_word)(a3 & 0xff) == 0) {
        vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88B3C430 + 32));
        *(__vector4 *)((ts4_word)(a6)) = vv4;
        p5 = (ts4_word)a0;
    } else {
        t1 = *(float *)((char *)(ts4_word)(a0) + 60);
        vv2 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88B3C430 + 32));
        *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv2;
        t3 = fn_88412508((ts4_word)a5, (ts4_word)a2, t1, f1, (ts4_word)a3, (ts4_word)a4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a6);
        p5 = (ts4_word)t3;
    }
    *(ts4_word *)((char *)(ts4_word)(a5) + 0) = (ts4_word)(((*(ts4_word *)((char *)(ts4_word)(a5) + 0)) + 3) & 0xfffffffc);
    return p5;
}

/* Swing_DLL.xex 0x88420868: call_seq ts4_tailcall_fn_8841FDB8_8841FF98, lbl_8803E670 */
ts4_word ts4_call_seq_ts4_tailcall_fn_8841FDB8_8841FF98_88420868(ts4_word a0, ts4_word a1)
{
    __vector4 vv2;
    __vector4 vv3;
    ts4_word t1;

    t1 = ts4_tailcall_fn_8841FDB8_8841FF98((ts4_word)(a0 + 16));
    vv2 = *(__vector4 *)((ts4_word)(a1 + 48));
    *(__vector4 *)((ts4_word)(a0)) = vv2;
    vv3 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8803E670));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv3;
    return t1;
}

/* Swing_DLL.xex 0x884208C8: call_seq fn_8841F998 */
ts4_word ts4_call_seq_fn_8841F998_884208C8(ts4_word a0, ts4_word a1)
{
    __vector4 vv2;
    ts4_word t1;

    t1 = fn_8841F998((ts4_word)a1, (ts4_word)(a0 + 16));
    vv2 = *(__vector4 *)((ts4_word)(a0));
    *(__vector4 *)((ts4_word)(a1 + 48)) = vv2;
    return t1;
}

/* Swing_DLL.xex 0x884256D0: fn  */
void ts4_fn_884256D0(ts4_word a0, ts4_word a1, ts4_word a2)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a2));
    vv3 = __vmulfp(vv2, vv1);
    *(__vector4 *)((ts4_word)(a0)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)(a1));
    vv5 = *(__vector4 *)((ts4_word)(a2 + 16));
    vv6 = __vmulfp(vv5, vv4);
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv6;
    vv7 = *(__vector4 *)((ts4_word)(a1));
    vv8 = *(__vector4 *)((ts4_word)(a2 + 32));
    vv9 = __vmulfp(vv8, vv7);
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv9;
    return;
}

/* Swing_DLL.xex 0x88433AC8: call_seq lbl_88042CEC, ts4_if_call_seq_u32_off4_88428890, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off0_88428980, ts4_get_u32_off0_88428980 */
ts4_word ts4_call_seq_lbl_88042CEC_88433AC8(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    __vector4 vv6;
    ts4_word loc50[2];
    ts4_word loc58[3];
    ts4_word t3;
    ts4_word t4;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&loc50[0], (ts4_word)a0, (ts4_word)(ts4_word)lbl_88042CEC);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)(ts4_word)&loc58[0], (ts4_word)a1, (ts4_word)(ts4_word)lbl_88042CEC);
    t3 = ts4_get_u32_off0_88428980((ts4_word)(ts4_word)&loc50[0]);
    t4 = ts4_get_u32_off0_88428980((ts4_word)(ts4_word)&loc58[0]);
    vv5 = *(__vector4 *)((ts4_word)(t3));
    *(__vector4 *)((ts4_word)(t4)) = vv5;
    vv6 = *(__vector4 *)((ts4_word)(t3));
    *(__vector4 *)((ts4_word)(t4 + 16)) = vv6;
    return t4;
}

/* Swing_DLL.xex 0x88437E80: if_addr lbl_88080AD8, lbl_8807FF74, u32@0x0, u16@0x6, u32@0x30, u32@0x10 */
void ts4_if_addr_lbl_88080AD8_88437E80(ts4_word a0)
{
    __vector4 vv2;
    ts4_word t1;

    if ((ts4_word)a0 == 0) {
        return;
    }
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88080AD8;
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)(ts4_word)lbl_8807FF74;
    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)11;
    vv2 = *(__vector4 *)((ts4_word)(t1 + 16));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv2;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t1) + 32));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(t1) + 36));
    return;
}

/* Swing_DLL.xex 0x8843A790: set lbl_8808001C, u16@0x6, u32@0x0, u32@0x8, u32@0xc */
void ts4_set_lbl_8808001C_8843A790(ts4_word a0, ts4_word a1, ts4_word a2, float f1)
{
    __vector4 vv1;
    __vector4 vv2;

    *(float *)((char *)(ts4_word)(a0) + 16) = f1;
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8808001C;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)6;
    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv1;
    vv2 = *(__vector4 *)((ts4_word)(a2));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv2;
    *(float *)((char *)(ts4_word)(a0) + 44) = f1;
    *(float *)((char *)(ts4_word)(a0) + 60) = f1;
    return;
}

/* Swing_DLL.xex 0x8843DD38: get u32@0x18, u32@0x0, u32@0xc, vcall */
float ts4_get_u32_off18_8843DD38(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    ts4_word loc50[2];
    ts4_word t1;
    float t4;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 24);
    t4 = ((float (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 0))) + 12))))((ts4_word)t1);
    vv5 = *(__vector4 *)((ts4_word)(a1));
    vv6 = *(__vector4 *)((ts4_word)(a0 + 32));
    vv7 = __vmsum3fp(vv5, vv6);
    __stvewx(vv7, (void *)((ts4_word)&loc50[0]), 0);
    return ((*(float *)((char *)loc50 + 0)) + t4);
}

/* Swing_DLL.xex 0x88445EA8: addr lbl_88080C84, u32@0x0, u16@0x6, u32@0x8, u32@0xc */
void ts4_addr_lbl_88080C84_88445EA8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv6;
    __vector4 vv7;
    ts4_word locm10[1];

    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88080C84;
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)27;
    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv1;
    vv2 = *(__vector4 *)((ts4_word)(a2));
    vv3 = *(__vector4 *)((ts4_word)(a1));
    vv4 = __vmsum3fp(vv3, vv2);
    __stvewx(vv4, (void *)((ts4_word)&locm10[0]), 0);
    *(float *)((char *)(ts4_word)(a0) + 28) = (-(*(float *)((char *)locm10 + 0)));
    vv6 = *(__vector4 *)((ts4_word)(a2));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv6;
    vv7 = *(__vector4 *)((ts4_word)(a3));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv7;
    return;
}

/* Swing_DLL.xex 0x88446B48: get  */
void ts4_get_88446B48(ts4_word a0, ts4_word a1, float f1, ts4_word a3)
{
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    ts4_word locm10[4];

    *(float *)((char *)locm10 + 0) = ((*(float *)((char *)(ts4_word)(a0) + 16)) + f1);
    vv2 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv3 = __vspltw(vv2, 0);
    vv4 = *(__vector4 *)((ts4_word)((a1 + 48)));
    vv5 = __vsubfp(vv4, vv3);
    *(__vector4 *)((ts4_word)(a3)) = vv5;
    vv6 = *(__vector4 *)((ts4_word)((a1 + 48)));
    vv7 = __vaddfp(vv6, vv3);
    *(__vector4 *)((ts4_word)(a3 + 16)) = vv7;
    return;
}

/* Swing_DLL.xex 0x8844BF38: get  */
__vector4 ts4_get_8844BF38(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv14;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv18;
    ts4_word locm10[4];
    float t6;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a0));
    vv3 = *(__vector4 *)((ts4_word)(a2));
    vv4 = __vsubfp(vv1, vv2);
    vv5 = __vsubfp(vv3, vv1);
    t6 = *(float *)lbl_88001A68;
    vv7 = __vpermwi(vv4, 135);
    vv8 = __vpermwi(vv5, 99);
    vv9 = __vpermwi(vv5, 135);
    vv10 = __vpermwi(vv4, 99);
    vv11 = __vmulfp(vv7, vv8);
    vv12 = __vmulfp(vv10, vv9);
    vv13 = __vsubfp(vv12, vv11);
    vv14 = __vmsum3fp(vv13, vv13);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv14;
    *(float *)((char *)locm10 + 0) = (t6 / ((float)sqrt((double)(*(float *)((char *)locm10 + 0)))));
    vv16 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv17 = __vspltw(vv16, 0);
    vv18 = __vmulfp(vv13, vv17);
    *(__vector4 *)((ts4_word)(a3)) = vv18;
    return vv16;
}

/* Swing_DLL.xex 0x88465B98: get  */
__vector4 ts4_get_88465B98(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv14;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv18;
    ts4_word locm10[4];
    float t6;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a0));
    vv3 = *(__vector4 *)((ts4_word)(a2));
    vv4 = __vsubfp(vv1, vv2);
    vv5 = __vsubfp(vv3, vv1);
    t6 = *(float *)lbl_88001A68;
    vv7 = __vpermwi(vv4, 135);
    vv8 = __vpermwi(vv5, 99);
    vv9 = __vpermwi(vv5, 135);
    vv10 = __vpermwi(vv4, 99);
    vv11 = __vmulfp(vv7, vv8);
    vv12 = __vmulfp(vv10, vv9);
    vv13 = __vsubfp(vv12, vv11);
    vv14 = __vmsum3fp(vv13, vv13);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv14;
    *(float *)((char *)locm10 + 0) = (t6 / ((float)sqrt((double)(*(float *)((char *)locm10 + 0)))));
    vv16 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv17 = __vspltw(vv16, 0);
    vv18 = __vmulfp(vv13, vv17);
    *(__vector4 *)((ts4_word)(a3)) = vv18;
    return vv16;
}

/* Swing_DLL.xex 0x88473BF8: if_get u32@0x8, u32@0x84, u32@0xd0, u32@0x38, vcall, fn_88473508 */
ts4_word ts4_if_get_u32_off8_88473BF8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv10;
    __vector4 vv12;
    ts4_word loc50[4];
    int t1;
    ts4_word t8;
    ts4_word t9;
    ts4_word t11;
    ts4_word t14;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(t1) + 132)) != 0) {
        loc50[1] = (ts4_word)a0;
        *(unsigned char *)((char *)loc50 + 0) = (unsigned char)23;
        t8 = KeTlsGetValue((ts4_word)(*(ts4_word *)lbl_88CACF08));
        t9 = fn_8841A510((ts4_word)t8, (ts4_word)32, (ts4_word)4);
        vv10 = *(__vector4 *)((ts4_word)(a1));
        loc50[2] = (ts4_word)t9;
        *(__vector4 *)((ts4_word)(t9)) = vv10;
        t11 = loc50[2];
        vv12 = *(__vector4 *)((ts4_word)(a2));
        *(__vector4 *)((ts4_word)(t11 + 16)) = vv12;
        t14 = ts4_get_u32_off7c_8846AA28((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)(ts4_word)&loc50[0]);
        return t14;
    }
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 208))) + 56))))((ts4_word)(a0 + 208), (ts4_word)a1, (ts4_word)a2);
    t6 = fn_88473508((ts4_word)a0);
    return t6;
}

/* Swing_DLL.xex 0x88473CA8: if_get u32@0x8, u32@0x84, fn_88474120, u32@0xd0, u32@0x4c, vcall */
ts4_word ts4_if_get_u32_off8_88473CA8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv10;
    __vector4 vv12;
    ts4_word loc50[4];
    int t1;
    ts4_word t8;
    ts4_word t9;
    ts4_word t11;
    ts4_word t14;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(t1) + 132)) != 0) {
        loc50[1] = (ts4_word)a0;
        *(unsigned char *)((char *)loc50 + 0) = (unsigned char)27;
        t8 = KeTlsGetValue((ts4_word)(*(ts4_word *)lbl_88CACF08));
        t9 = fn_8841A510((ts4_word)t8, (ts4_word)32, (ts4_word)4);
        vv10 = *(__vector4 *)((ts4_word)(a2));
        loc50[2] = (ts4_word)t9;
        *(__vector4 *)((ts4_word)(t9)) = vv10;
        t11 = loc50[2];
        vv12 = *(__vector4 *)((ts4_word)(a1));
        *(__vector4 *)((ts4_word)(t11 + 16)) = vv12;
        t14 = ts4_get_u32_off7c_8846AA28((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)(ts4_word)&loc50[0]);
        return t14;
    }
    fn_88474120((ts4_word)a0);
    t6 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 208))) + 76))))((ts4_word)(a0 + 208), (ts4_word)a1, (ts4_word)a2);
    return t6;
}

/* Swing_DLL.xex 0x884754A8: if_get  */
float fn_884754A8(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    ts4_word locm10[1];
    float t3;
    float t4;

    vv1 = *(__vector4 *)((ts4_word)(a0 + 192));
    vv2 = __vspltw(vv1, 3);
    __stvewx(vv2, (void *)((ts4_word)&locm10[0]), 0);
    t3 = *(float *)((char *)locm10 + 0);
    t4 = *(float *)lbl_88001A20;
    if (t3 == t4) {
        return t4;
    }
    return ((*(float *)lbl_88001A68) / t3);
}

/* Swing_DLL.xex 0x884790C8: call_seq fn_88475538, lbl_8808DE60, lbl_8808356C, u32@0x0, u8@0x8 */
ts4_word fn_884790C8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv2;

    fn_88475538((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8808356C;
    vv2 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8808DE60));
    *(unsigned char *)((char *)(ts4_word)(a0) + 8) = (unsigned char)4;
    *(__vector4 *)((ts4_word)(a0 + 192)) = vv2;
    return a0;
}

/* Swing_DLL.xex 0x88479178: get  */
void ts4_get_88479178(ts4_word a0, ts4_word a1)
{
    __vector4 vv6;
    ts4_word locm10[4];
    float t1;
    float t2;
    float t3;
    float t5;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(float *)((char *)(ts4_word)(a1) + 20);
    t3 = *(float *)((char *)(ts4_word)(a1) + 40);
    *(float *)((char *)locm10 + 12) = (*(float *)((char *)(ts4_word)(a0) + 204));
    t5 = *(float *)lbl_88001A68;
    *(float *)((char *)locm10 + 0) = (t5 / t1);
    *(float *)((char *)locm10 + 4) = (t5 / t2);
    *(float *)((char *)locm10 + 8) = (t5 / t3);
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    *(__vector4 *)((ts4_word)(a0 + 192)) = vv6;
    return;
}

/* Swing_DLL.xex 0x88479200: get  */
void ts4_get_88479200(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    ts4_word locm10[4];
    float t1;
    float t2;
    float t3;
    float t4;

    t1 = *(float *)((char *)(ts4_word)(a1) + 0);
    t2 = *(float *)((char *)(ts4_word)(a1) + 20);
    t3 = *(float *)((char *)(ts4_word)(a1) + 40);
    t4 = *(float *)((char *)(ts4_word)(a0) + 204);
    *(float *)((char *)locm10 + 0) = t1;
    *(float *)((char *)locm10 + 4) = t2;
    *(float *)((char *)locm10 + 8) = t3;
    *(float *)((char *)locm10 + 12) = t4;
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    *(__vector4 *)((ts4_word)(a0 + 192)) = vv5;
    return;
}

/* Swing_DLL.xex 0x8847FA78: call_seq fn_88425AF8, fn_88425AF8 */
ts4_word fn_8847FA78(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv8;
    __vector4 vv9;
    ts4_word loc50[4];
    ts4_word loc60[4];
    ts4_word loc70[6];
    float t1;
    float t2;
    float t3;
    ts4_word t10;

    (void)a1;
    (void)a3;
    t1 = *(float *)((char *)(ts4_word)(a0) + 32);
    *(float *)((char *)loc50 + 0) = t1;
    t2 = *(float *)((char *)(ts4_word)(a2) + 64);
    t3 = *(float *)((char *)(ts4_word)(a0) + 36);
    *(float *)((char *)(ts4_word)(a2) + 64) = (t2 * t1);
    vv4 = __lvlx((void *)((ts4_word)&loc50[0]), 0);
    vv5 = __vspltw(vv4, 0);
    *(__vector4 *)((ts4_word)((ts4_word)&loc60[0])) = vv5;
    *(float *)((char *)loc50 + 0) = t3;
    fn_88425AF8((ts4_word)(a2 + 16), (ts4_word)(ts4_word)&loc60[0]);
    *(float *)((char *)(ts4_word)(a4) + 64) = ((*(float *)((char *)(ts4_word)(a4) + 64)) * t3);
    vv8 = __lvlx((void *)((ts4_word)&loc50[0]), 0);
    vv9 = __vspltw(vv8, 0);
    *(__vector4 *)((ts4_word)((ts4_word)&loc70[0])) = vv9;
    t10 = fn_88425AF8((ts4_word)(a4 + 16), (ts4_word)(ts4_word)&loc70[0]);
    return t10;
}

/* Swing_DLL.xex 0x8847FBE8: addr lbl_88D259F0 */
ts4_word fn_8847FBE8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    (void)a1;
    (void)a2;
    (void)a4;
    vv1 = *(__vector4 *)((ts4_word)(a3));
    *(__vector4 *)((ts4_word)((ts4_word)lbl_88D259F0)) = vv1;
    vv2 = *(__vector4 *)((ts4_word)(a3 + 16));
    *(__vector4 *)((ts4_word)((ts4_word)lbl_88D259F0 + 16)) = vv2;
    vv3 = *(__vector4 *)((ts4_word)(a5));
    *(__vector4 *)((ts4_word)((ts4_word)lbl_88D259F0 + 32)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)(a5 + 16));
    *(__vector4 *)((ts4_word)((ts4_word)lbl_88D259F0 + 48)) = vv4;
    return a0;
}

/* Swing_DLL.xex 0x884969E8: get u8@0x0, u8@0x0, u8@0x1, u8@0x1, u32@0x4, u32@0x4 */
void ts4_get_u8_off0_884969E8(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;

    *(unsigned char *)((char *)(ts4_word)(a0) + 0) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 0));
    *(unsigned char *)((char *)(ts4_word)(a0) + 1) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 1));
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4));
    vv4 = *(__vector4 *)((ts4_word)(a1 + 16));
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv4;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv5;
    vv6 = *(__vector4 *)((ts4_word)(a1 + 48));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv6;
    vv7 = *(__vector4 *)((ts4_word)(a1 + 64));
    *(__vector4 *)((ts4_word)(a0 + 64)) = vv7;
    vv8 = *(__vector4 *)((ts4_word)(a1 + 80));
    *(__vector4 *)((ts4_word)(a0 + 80)) = vv8;
    vv9 = *(__vector4 *)((ts4_word)(a1 + 96));
    *(__vector4 *)((ts4_word)(a0 + 96)) = vv9;
    vv10 = *(__vector4 *)((ts4_word)(a1 + 112));
    *(__vector4 *)((ts4_word)(a0 + 112)) = vv10;
    return;
}

/* Swing_DLL.xex 0x884A86D8: call_seq fn_885F4D10, lbl_8808804C, u32@0x0 */
ts4_word fn_884A86D8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, float f1, float f2)
{
    __vector4 vv2;
    __vector4 vv3;

    fn_885F4D10((ts4_word)a0, (ts4_word)a1, (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8808804C;
    vv2 = *(__vector4 *)((ts4_word)(a2));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv2;
    vv3 = *(__vector4 *)((ts4_word)(a3));
    *(float *)((char *)(ts4_word)(a0) + 64) = f1;
    *(float *)((char *)(ts4_word)(a0) + 68) = f2;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv3;
    return a0;
}

/* Swing_DLL.xex 0x884E3490: call_seq fn_885EC530, fn_885EC530, fn_8841F998 */
ts4_word ts4_call_seq_fn_885EC530_884E3490(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    ts4_word loc50[4];
    ts4_word loc60[6];
    ts4_word t5;

    fn_885EC530((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], (ts4_word)4, (ts4_word)3);
    *(float *)((char *)loc50 + 12) = (*(float *)lbl_88001A68);
    fn_885EC530((ts4_word)a0, (ts4_word)(ts4_word)&loc60[0], (ts4_word)4, (ts4_word)4);
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)&loc50[0]));
    *(__vector4 *)((ts4_word)(a1 + 48)) = vv4;
    t5 = fn_8841F998((ts4_word)a1, (ts4_word)(ts4_word)&loc60[0]);
    return t5;
}

/* Swing_DLL.xex 0x885026A0: get u32@0x0, u32@0x10, u8@0x3, u32@0x0 */
void ts4_get_u32_off0_885026A0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv2;
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
    vv2 = *(__vector4 *)((ts4_word)(a0));
    *(__vector4 *)((ts4_word)(t1)) = vv2;
    *(ts4_word *)((char *)(ts4_word)(t1) + 16) = (ts4_word)a1;
    *(unsigned char *)((char *)(ts4_word)(t1) + 3) = (unsigned char)24;
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)(t1 + 32);
    return;
}

/* Swing_DLL.xex 0x8850B6B0: fn  */
ts4_word ts4_fn_8850B6B0(ts4_word a0, ts4_word a1)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a0)) = vv1;
    vv2 = *(__vector4 *)((ts4_word)(a1 + 16));
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv2;
    vv3 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)(a1 + 48));
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv4;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 64));
    *(__vector4 *)((ts4_word)(a0 + 64)) = vv5;
    vv6 = *(__vector4 *)((ts4_word)(a1 + 80));
    *(__vector4 *)((ts4_word)(a0 + 80)) = vv6;
    vv7 = *(__vector4 *)((ts4_word)(a1 + 96));
    *(__vector4 *)((ts4_word)(a0 + 96)) = vv7;
    vv8 = *(__vector4 *)((ts4_word)(a1 + 112));
    *(__vector4 *)((ts4_word)(a0 + 112)) = vv8;
    vv9 = *(__vector4 *)((ts4_word)(a1 + 128));
    *(__vector4 *)((ts4_word)(a0 + 128)) = vv9;
    vv10 = *(__vector4 *)((ts4_word)(a1 + 144));
    *(__vector4 *)((ts4_word)(a0 + 144)) = vv10;
    vv11 = *(__vector4 *)((ts4_word)(a1 + 160));
    *(__vector4 *)((ts4_word)(a0 + 160)) = vv11;
    vv12 = *(__vector4 *)((ts4_word)(a1 + 176));
    *(__vector4 *)((ts4_word)(a0 + 176)) = vv12;
    return a0;
}

/* Swing_DLL.xex 0x88521C80: if_get u8@0xb, lbl_88B3C350, fn_88524128 */
ts4_word fn_88521C80(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv3;
    unsigned char t1;
    float t2;

    t1 = *(unsigned char *)((char *)(ts4_word)(a2) + 11);
    if ((ts4_word)(t1 & 0x20) != 0) {
        return fn_88524128((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    }
    t2 = *(float *)lbl_8808E0DC;
    vv3 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88B3C350));
    *(__vector4 *)((ts4_word)(a3)) = vv3;
    *(float *)((char *)(ts4_word)(a3) + 12) = t2;
    return a0;
}

/* Swing_DLL.xex 0x88532078: if_get u8@0x4, u8@0x5 */
ts4_word ts4_if_get_u8_off4_88532078(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv9;
    __vector4 vv10;
    ts4_word locm10[1];
    unsigned char t1;
    float t7;
    float t8;

    t1 = *(unsigned char *)((char *)(ts4_word)(a1) + 4);
    vv3 = *(__vector4 *)((ts4_word)((*(unsigned char *)((char *)(ts4_word)(a1) + 5)) + a0));
    vv4 = *(__vector4 *)((ts4_word)((t1 + a0)));
    vv5 = __vsubfp(vv4, vv3);
    vv6 = __vmsum3fp(vv5, vv5);
    __stvewx(vv6, (void *)((ts4_word)&locm10[0]), 0);
    t7 = *(float *)((char *)(ts4_word)(a0) + 284);
    t8 = *(float *)((char *)locm10 + 0);
    if (t8 > t7) {
        return 1;
    }
    *(__vector4 *)((ts4_word)(a2 + 16)) = vv5;
    vv9 = *(__vector4 *)((ts4_word)(a0 + 256));
    *(__vector4 *)((ts4_word)(a2 + 32)) = vv9;
    vv10 = *(__vector4 *)((ts4_word)((t1 + a0)));
    *(__vector4 *)((ts4_word)(a2)) = vv10;
    return 0;
}

/* Swing_DLL.xex 0x88535800: if_get u32@0x0, u32@0x4, u32@0x4 */
void ts4_if_get_u32_off0_88535800(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv2;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    int t3;
    int t5;

    *(float *)((char *)(ts4_word)(a2) + 32) = (*(float *)((char *)(ts4_word)(a1) + 12));
    vv2 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(a2)) = vv2;
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((int)t3 == 1) {
        vv12 = *(__vector4 *)((ts4_word)(a0 + 32));
        *(__vector4 *)((ts4_word)(a2 + 16)) = vv12;
        return;
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)t5 == 1) {
        vv7 = *(__vector4 *)((ts4_word)(a1));
        vv8 = *(__vector4 *)((ts4_word)(a2));
        vv9 = __vspltw(vv7, 3);
        vv10 = *(__vector4 *)((ts4_word)(a0 + 160));
        vv11 = __vmaddfp(vv8, vv9, vv10);
        *(__vector4 *)((ts4_word)(a2 + 16)) = vv11;
        return;
    }
    vv6 = *(__vector4 *)((ts4_word)(a0 + 304));
    *(__vector4 *)((ts4_word)(a2 + 16)) = vv6;
    return;
}

/* Swing_DLL.xex 0x88545070: addr lbl_88081810, lbl_8803E670, lbl_8808E7A0 */
void ts4_addr_lbl_88081810_88545070(ts4_word a0, ts4_word a1, ts4_word a2)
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

    vv1 = *(__vector4 *)((ts4_word)(a0 + 64));
    vv2 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88081810));
    vv3 = __vxor(vv1, vv2);
    *(__vector4 *)((ts4_word)(a1)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8803E670));
    vv5 = *(__vector4 *)((ts4_word)(a0 + 96));
    vv6 = __vrlimi(vv5, vv4, 1, 0);
    vv7 = __lvlx((void *)((ts4_word)lbl_8808E7A0), 0);
    vv8 = __vspltw(vv7, 0);
    vv9 = __vrefp(vv6);
    vv10 = __vnmsubfp(vv9, vv6, vv4);
    vv11 = __vmaddfp(vv10, vv9, vv9);
    vv12 = __vmulfp(vv11, vv8);
    *(__vector4 *)((ts4_word)(a2)) = vv12;
    vv13 = *(__vector4 *)((ts4_word)(a1));
    vv14 = __vaddfp(vv12, vv13);
    *(__vector4 *)((ts4_word)(a2)) = vv14;
    return;
}

/* Swing_DLL.xex 0x88550868: addr lbl_88001978 */
void ts4_addr_lbl_88001978_88550868(ts4_word a0, ts4_word a1, ts4_word a2, float f1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv10;
    __vector4 vv11;
    ts4_word locm10[4];
    ts4_word locm20[1];
    float t12;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a2));
    vv3 = __vsubfp(vv2, vv1);
    vv4 = __lvlx((void *)((ts4_word)lbl_88001978), 0);
    vv5 = __vspltw(vv4, 0);
    vv6 = __vmulfp(vv3, vv5);
    vv7 = __vmsum3fp(vv6, vv6);
    vv8 = __vaddfp(vv1, vv6);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv7;
    *(float *)((char *)locm20 + 0) = ((float)sqrt((double)(*(float *)((char *)locm10 + 0))));
    vv10 = __lvlx((void *)((ts4_word)&locm20[0]), 0);
    vv11 = __vspltw(vv10, 0);
    __stvewx(vv11, (void *)((ts4_word)&locm20[0]), 0);
    t12 = *(float *)((char *)locm20 + 0);
    *(__vector4 *)((ts4_word)(a0)) = vv8;
    *(float *)((char *)(ts4_word)(a0) + 12) = (t12 + f1);
    return;
}

/* Swing_DLL.xex 0x885575A8: get u32@0x6c, u32@0x68, u32@0x60, u32@0x64, u32@0x6c */
void ts4_get_u32_off6c_885575A8(ts4_word a0, ts4_word a1)
{
    __vector4 vv3;
    __vector4 vv5;
    __vector4 vv7;
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;
    ts4_word t6;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 108);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 104);
    vv3 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)(t2 + (t1 << 4))) = vv3;
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 96);
    vv5 = *(__vector4 *)((ts4_word)(a1 + 16));
    *(__vector4 *)((ts4_word)(t4 + (t1 << 4))) = vv5;
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 100);
    vv7 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(t6 + (t1 << 4))) = vv7;
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)(t1 + 1);
    return;
}

/* Swing_DLL.xex 0x88561420: get u32@0x10, u32@0x20, u32@0x30 */
__vector4 ts4_get_u32_off10_88561420(ts4_word a0)
{
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv10;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv14;
    __vector4 vv15;
    __vector4 vv16;
    __vector4 vv17;
    __vector4 vv19;
    __vector4 vv20;
    __vector4 vv21;
    __vector4 vv22;
    __vector4 vv23;
    ts4_word locm10[4];
    ts4_word locm20[1];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    float t9;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 48);
    vv4 = *(__vector4 *)((ts4_word)(t1));
    vv5 = *(__vector4 *)((ts4_word)(t2));
    vv6 = *(__vector4 *)((ts4_word)(t3));
    vv7 = __vsubfp(vv4, vv5);
    vv8 = __vsubfp(vv5, vv6);
    t9 = *(float *)lbl_88001A68;
    vv10 = __vpermwi(vv7, 135);
    vv11 = __vpermwi(vv8, 99);
    vv12 = __vpermwi(vv8, 135);
    vv13 = __vpermwi(vv7, 99);
    vv14 = __vmulfp(vv10, vv11);
    vv15 = __vmulfp(vv13, vv12);
    vv16 = __vsubfp(vv15, vv14);
    vv17 = __vmsum3fp(vv16, vv16);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv17;
    *(float *)((char *)locm10 + 0) = (t9 / ((float)sqrt((double)(*(float *)((char *)locm10 + 0)))));
    vv19 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv20 = __vspltw(vv19, 0);
    vv21 = __vmulfp(vv16, vv20);
    *(__vector4 *)((ts4_word)(a0)) = vv21;
    vv22 = *(__vector4 *)((ts4_word)(t1));
    vv23 = __vmsum3fp(vv21, vv22);
    __stvewx(vv23, (void *)((ts4_word)&locm20[0]), 0);
    *(float *)((char *)(ts4_word)(a0) + 64) = (*(float *)((char *)locm20 + 0));
    return vv19;
}

/* Swing_DLL.xex 0x889D4FA0: addr lbl_88001A00, lbl_88CAD550 */
void ts4_addr_lbl_88001A00_889D4FA0(void)
{
    __vector4 vv1;

    vv1 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88001A00));
    *(__vector4 *)((ts4_word)((ts4_word)lbl_88CAD550)) = vv1;
    return;
}
