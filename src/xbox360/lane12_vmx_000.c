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

extern char lbl_88001A6C[];
extern char lbl_880038E0[];
extern char lbl_88029278[];
extern char lbl_8803E670[];
extern char lbl_8803E6B0[];
extern char lbl_88087A40[];
extern char lbl_88CAD350[];
ts4_word fn_8841C678();
ts4_word fn_885F4AB8();
ts4_word ts4_addr_fn_8852DA00_8852DB68();
ts4_word ts4_rotate_88420E98();

/* Swing_DLL.xex 0x884040F0: loop_get u32@0x10, u32@0xc, u8@0x4, u32@0x14 */
void ts4_loop_get_u32_off10_884040F0(int a0, ts4_word a1)
{
    __vector4 vv9;
    ts4_word c2;
    ts4_word lv3;
    ts4_word lv4;
    ts4_word p11;
    ts4_word p12;
    ts4_word t1;
    unsigned char t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    if ((int)t1 <= 0) {
        return;
    }
    c2 = (ts4_word)t1;
    lv4 = (ts4_word)0;
    lv3 = (ts4_word)0;
    do {
        t7 = *(unsigned char *)((char *)(ts4_word)((*(ts4_word *)((*(ts4_word *)((char *)(ts4_word)(a0) + 12)) + (char *)(ts4_word)(lv3)))) + 4);
        if ((ts4_word)t7 != 0) {
            vv9 = *(__vector4 *)((ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 20)) + lv4));
            *(__vector4 *)((ts4_word)(lv4 + a1)) = vv9;
        }
        p12 = (ts4_word)(lv4 + 48);
        p11 = (ts4_word)(lv3 + 4);
        lv3 = p11;
        lv4 = p12;
    } while (--c2 != 0);
    return;
}

/* Swing_DLL.xex 0x8841F998: addr lbl_8803E670, lbl_88CAD350 */
ts4_word fn_8841F998(ts4_word a0, ts4_word a1)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __vaddfp(vv1, vv1);
    vv3 = __vpermwi(vv1, 99);
    vv4 = __vspltw(vv1, 3);
    vv5 = __vpermwi(vv1, 135);
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8803E670));
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88CAD350 + 128));
    vv8 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88CAD350 + 32));
    vv9 = __vpermwi(vv2, 99);
    vv10 = __vmulfp(vv3, vv2);
    vv11 = __vpermwi(vv2, 135);
    vv12 = __vmulfp(vv9, vv4);
    vv13 = __vnmsubfp(vv3, vv9, vv6);
    vv14 = __vnmsubfp(vv11, vv4, vv10);
    vv15 = __vmaddfp(vv5, vv2, vv12);
    vv16 = __vnmsubfp(vv5, vv11, vv13);
    vv17 = __vsel(vv14, vv15, vv7);
    vv18 = __vsel(vv15, vv16, vv7);
    vv19 = __vsel(vv16, vv14, vv7);
    vv20 = __vsel(vv17, vv16, vv8);
    vv21 = __vsel(vv18, vv14, vv8);
    vv22 = __vsel(vv19, vv15, vv8);
    *(__vector4 *)((ts4_word)(a0)) = vv21;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv22;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv20;
    return a0;
}

/* Swing_DLL.xex 0x88425AF8: fn  */
ts4_word fn_88425AF8(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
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
    vv2 = *(__vector4 *)((ts4_word)(a0));
    vv3 = __vmulfp(vv2, vv1);
    *(__vector4 *)((ts4_word)(a0)) = vv3;
    vv4 = *(__vector4 *)((ts4_word)(a1));
    h1 = (ts4_word)((ts4_word)((a0 + 16)));
    vv5 = *(__vector4 *)h1;
    vv6 = __vmulfp(vv5, vv4);
    *(__vector4 *)h1 = vv6;
    vv7 = *(__vector4 *)((ts4_word)(a1));
    vv8 = *(__vector4 *)((ts4_word)((a0 + 32)));
    vv9 = __vmulfp(vv8, vv7);
    *(__vector4 *)((ts4_word)((a0 + 32))) = vv9;
    return a0;
}

/* Swing_DLL.xex 0x88439A58: if_get  */
void ts4_if_get_88439A58(ts4_word a0, int a1)
{
    __vector4 vv1;
    float pf4;
    float t2;
    float t5;
    float t3;

    vv1 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)((32 + a0))) = vv1;
    t2 = *(volatile float *)((char *)(ts4_word)(a0) + 32);
    t3 = *(volatile float *)((char *)(ts4_word)(a0) + 36);
    pf4 = t2;
    if (!(t2 < t3)) {
        pf4 = t3;
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 40);
    *(float *)((char *)(ts4_word)(a0) + 44) = pf4;
    if (t5 < pf4) {
        *(float *)((char *)(ts4_word)(a0) + 44) = t5;
        return;
    }
    *(float *)((char *)(ts4_word)(a0) + 44) = pf4;
    return;
}

/* Swing_DLL.xex 0x8844CF28: get u32@0x0, u32@0x0, u32@0x14, vcall, u32@0x8, ts4_addr_fn_8852DA00_8852DB68 */
ts4_word ts4_get_u32_off0_8844CF28(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word h1;
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    ts4_word loc50[8];
    ts4_word t5;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;

    h1 = (ts4_word)((ts4_word)((a0 + 16)));
    vv1 = *(__vector4 *)h1;
    vv2 = __vxor(vv1, vv1);
    *(__vector4 *)h1 = vv2;
    vv3 = *(__vector4 *)((ts4_word)((a0 + 32)));
    vv4 = __vxor(vv3, vv3);
    *(__vector4 *)((ts4_word)((a0 + 32))) = vv4;
    t5 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
    t8 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t5) + 0))) + 20))))((ts4_word)t5);
    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    loc50[3] = (ts4_word)t8;
    loc50[0] = (ts4_word)a1;
    loc50[1] = (ts4_word)a2;
    loc50[4] = (ts4_word)a3;
    loc50[5] = (ts4_word)t9;
    loc50[6] = (ts4_word)a4;
    t10 = ts4_addr_fn_8852DA00_8852DB68((ts4_word)(a0 + 48), (ts4_word)(ts4_word)&loc50[0]);
    return t10;
}

/* Swing_DLL.xex 0x88466A58: get  */
ts4_word fn_88466A58(ts4_word a0)
{
    ts4_word h1;
    __vector4 vv1;
    __vector4 vv2;
    float t3;

    h1 = (ts4_word)((ts4_word)((a0 + 32)));
    vv1 = *(__vector4 *)h1;
    vv2 = __vxor(vv1, vv1);
    t3 = *(float *)lbl_88001A6C;
    *(__vector4 *)h1 = vv2;
    *(float *)((char *)(ts4_word)(a0) + 24) = t3;
    return a0;
}

/* Swing_DLL.xex 0x88478BE0: if_call_seq u32@0x20, u32@0x1c, fn_8841C678, u32@0x4, u32@0x0, u32@0x4 */
ts4_word ts4_if_call_seq_u32_off20_88478BE0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word h1;
    __vector4 vv7;
    __vector4 vv8;
    ts4_word p4;
    ts4_word t1;
    int t2;
    ts4_word t3;
    ts4_word t5;
    ts4_word t6;

    h1 = (ts4_word)(a0 + 24);
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
    p4 = (ts4_word)a0;
    if ((int)t2 == (int)(t1 & 0x3fffffff)) {
        t3 = fn_8841C678((ts4_word)h1, (ts4_word)32);
        p4 = (ts4_word)t3;
    }
    t5 = *(ts4_word *)((char *)(ts4_word)(h1) + 4);
    t6 = *(ts4_word *)((char *)(ts4_word)(h1) + 0);
    *(ts4_word *)((char *)(ts4_word)(h1) + 4) = (ts4_word)(t5 + 1);
    vv7 = *(__vector4 *)((ts4_word)(a1));
    *(__vector4 *)((ts4_word)((t5 << 5) + t6)) = vv7;
    vv8 = *(__vector4 *)((ts4_word)(a2));
    *(__vector4 *)((ts4_word)(((t5 << 5) + t6) + 16)) = vv8;
    return p4;
}

/* Swing_DLL.xex 0x884A48E8: call_seq fn_885F4AB8, lbl_8803E6B0, lbl_88087A40, u32@0x0 */
ts4_word ts4_call_seq_fn_885F4AB8_884A48E8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    __vector4 vv4;
    float t2;
    float t3;

    fn_885F4AB8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    t2 = *(float *)lbl_88029278;
    t3 = *(float *)lbl_880038E0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88087A40;
    *(float *)((char *)(ts4_word)(a0) + 48) = t2;
    *(float *)((char *)(ts4_word)(a0) + 52) = t3;
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_8803E6B0));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv4;
    return a0;
}

/* Swing_DLL.xex 0x885E85B8: call_seq ts4_rotate_88420E98 */
ts4_word ts4_call_seq_ts4_rotate_88420E98_885E85B8(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    ts4_word loc50[4];
    ts4_word loc60[4];
    ts4_word t4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = *(__vector4 *)((ts4_word)((a1 + 128)));
    vv3 = __vsubfp(vv1, vv2);
    *(__vector4 *)((ts4_word)((a1 + 128))) = vv1;
    *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv3;
    t4 = ts4_rotate_88420E98((ts4_word)(ts4_word)&loc60[0], (ts4_word)a1, (ts4_word)(ts4_word)&loc50[0]);
    vv5 = __vspltisw(0);
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)&loc60[0]));
    vv7 = __vrlimi(vv6, vv5, 1, 0);
    h1 = (ts4_word)((ts4_word)((a1 + 64)));
    vv8 = *(__vector4 *)h1;
    vv9 = __vaddfp(vv8, vv7);
    *(__vector4 *)h1 = vv9;
    vv10 = *(__vector4 *)((ts4_word)((a1 + 80)));
    vv11 = __vaddfp(vv10, vv7);
    *(__vector4 *)((ts4_word)((a1 + 80))) = vv11;
    return t4;
}
