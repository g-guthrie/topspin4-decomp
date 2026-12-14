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

extern char lbl_88001990[];
extern char lbl_880019A0[];
extern char lbl_880019B0[];
extern char lbl_880019C0[];
extern char lbl_88001A30[];
extern char lbl_88001A40[];
ts4_word fn_882ABB68();
ts4_word fn_882ACDE0();
#ifndef _MSC_VER
#define memset ts4_host_memset
#endif
void *memset(void *, int, unsigned int);

/* Swing_DLL.xex 0x882ABE00: loop_addr lbl_88001990 */
#include "../xbox360/normalize_vector_block.h"
NORMALIZE_VECTOR_BLOCK(fn_882ABE00, lbl_88001990)

/* Swing_DLL.xex 0x882ABFF0: loop_call_seq fn_882ABB68 */
ts4_word ts4_loop_call_seq_fn_882ABB68_882ABFF0(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    __vector4 vv5;
    ts4_word c2;
    ts4_word lv3;
    ts4_word p6;
    ts4_word t1;

    t1 = fn_882ABB68((ts4_word)a0, (ts4_word)a1);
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

/* Swing_DLL.xex 0x882AC068: addr lbl_88001A40, lbl_880019C0, lbl_880019B0, lbl_880019A0 */
void ts4_addr_lbl_88001A40_882AC068(ts4_word a0, ts4_word a1)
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
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88001A40));
    vv6 = __vupkd3d(vv2, 0);
    vv7 = __vperm(vv4, vv4, vv5);
    vv8 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019C0));
    vv9 = __vcfux(vv7, 0);
    vv10 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019B0));
    vv11 = __vmulfp(vv9, vv8);
    vv12 = __vperm(vv11, vv6, vv10);
    *(__vector4 *)((ts4_word)(a1)) = vv12;
    vv13 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019A0));
    vv14 = __vperm(vv11, vv6, vv13);
    *(__vector4 *)((ts4_word)(a1 + 16)) = vv14;
    return;
}

/* Swing_DLL.xex 0x882AC0E0: addr lbl_88001A30, lbl_880019C0, lbl_880019B0, lbl_880019A0 */
void ts4_addr_lbl_88001A30_882AC0E0(ts4_word a0, ts4_word a1)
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
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_88001A30));
    vv6 = __vupkd3d(vv2, 0);
    vv7 = __vperm(vv4, vv4, vv5);
    vv8 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019C0));
    vv9 = __vcfux(vv7, 0);
    vv10 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019B0));
    vv11 = __vmulfp(vv9, vv8);
    vv12 = __vperm(vv11, vv6, vv10);
    *(__vector4 *)((ts4_word)(a1)) = vv12;
    vv13 = *(__vector4 *)((ts4_word)((ts4_word)lbl_880019A0));
    vv14 = __vperm(vv11, vv6, vv13);
    *(__vector4 *)((ts4_word)(a1 + 16)) = vv14;
    return;
}

/* Swing_DLL.xex 0x882AC3D0: get u32@0x4, memset, vcall */
ts4_word ts4_get_u32_off4_882AC3D0(ts4_word a0, ts4_word a1, ts4_word a2, __vector4 vp1, __vector4 vp2, __vector4 vp3, __vector4 vp4, __vector4 vp5, __vector4 vp6, __vector4 vp7)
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
    memset((void *)a0, 0, (unsigned int)(t2 >> 3));
    vv6 = __vrfin(vv4);
    vv7 = __vctuxs(vv6, 0);
    vv8 = __vsel(vv4, vv7, vp2);
    vv9 = __vxor(vv8, vp7);
    t10 = ((ts4_word (*)(ts4_word, ts4_word, __vector4))(a2))((ts4_word)a0, (ts4_word)a1, vv9);
    return t10;
}

/* Swing_DLL.xex 0x882AD050: loop_call_seq fn_882ACDE0 */
ts4_word ts4_loop_call_seq_fn_882ACDE0_882AD050(ts4_word a0, ts4_word a1)
{
    __vector4 vv4;
    __vector4 vv5;
    ts4_word c2;
    ts4_word lv3;
    ts4_word p6;
    ts4_word t1;

    t1 = fn_882ACDE0((ts4_word)a0, (ts4_word)a1, (ts4_word)3);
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

/* Swing_DLL.xex 0x882AD0A0: loop_call_seq fn_882ACDE0, fn_882ACDE0 */
ts4_word ts4_loop_call_seq_fn_882ACDE0_882AD0A0(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    __vector4 vv6;
    ts4_word c3;
    ts4_word lv4;
    ts4_word p7;
    ts4_word t2;

    fn_882ACDE0((ts4_word)a0, (ts4_word)a1, (ts4_word)0);
    t2 = fn_882ACDE0((ts4_word)(a0 + 8), (ts4_word)a1, (ts4_word)1);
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
