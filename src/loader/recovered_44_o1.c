/* Loader vector loads, transforms and conditional calls. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
#include "../xbox360/ts4_vector.h"

extern char lbl_835312C4[];
ts4_word fn_830FFB68();
ts4_word fn_83109520();
ts4_word ts4_call_seq_fn_831235E8_83123740();
ts4_word ts4l_if_call_seq_u32_off0_831124C0();

/* Loader_DLL.xex 0x830B4A00: unaligned vector load */
__vector4 fn_830B4A00(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __lvrx((void *)(a0), 16);
    vv3 = __vor(vv1, vv2);
    return vv3;
}

/* Loader_DLL.xex 0x830B4A18: unaligned vector load */
__vector4 fn_830B4A18(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __lvrx((void *)(a0), 16);
    vv3 = __vor(vv1, vv2);
    return vv3;
}

/* Loader_DLL.xex 0x830D7E90: unaligned vector load */
__vector4 fn_830D7E90(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __lvrx((void *)(a0), 16);
    vv3 = __vor(vv1, vv2);
    return vv3;
}

/* Loader_DLL.xex 0x830EBAD0: fn  */
void fn_830EBAD0(ts4_word a0, ts4_word a1, ts4_word a2)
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
    __vector4 vv9;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv13;

    vv1 = *(volatile __vector4 *)((ts4_word)(a2));
    vv3 = __vspltisw(-1);
    vv2 = *(volatile __vector4 *)((ts4_word)(a1));
    vv4 = __lvsl((void *)(a2), 0);
    vv5 = __lvsl((void *)(a1), 0);
    vv6 = *(__vector4 *)((ts4_word)(a2 + 11));
    vv8 = *(__vector4 *)((ts4_word)(a1 + 11));
    vv7 = __vslw(vv3, vv3);
    vv9 = __vperm(vv1, vv6, vv4);
    vv10 = __vperm(vv2, vv8, vv5);
    vv11 = __vmsum3fp(vv10, vv9);
    vv12 = __vxor(vv11, vv7);
    vv13 = __vrlimi(vv12, vv9, 14, 0);
    __stvlx(vv13, (void *)(a0), 0);
    __stvrx(vv13, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830F6C08: get  */
void fn_830F6C08(ts4_word a0, float f1, int a2)
{
    float t1;
    float t2;
    float t3;

    t1 = *(volatile float *)((char *)(ts4_word)(a2) + 0);
    t2 = *(float *)((char *)(ts4_word)(a2) + 4);
    t3 = *(volatile float *)((char *)(ts4_word)(a2) + 8);
    *(volatile float *)((char *)(ts4_word)(a0) + 0) = (t1 * f1);
    *(float *)((char *)(ts4_word)(a0) + 4) = (f1 * t2);
    *(float *)((char *)(ts4_word)(a0) + 8) = (t3 * f1);
    return;
}

/* Loader_DLL.xex 0x83126A08: if_call_seq ts4l_if_call_seq_u32_off0_831124C0, fn_830FFB68, ts4_call_seq_fn_831235E8_83123740, fn_83109520 */
ts4_word fn_83126A08(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; ts4_word loc60[4]; ts4_word loc70[6]; } frame;
    ts4_word p7;

    ts4_word t2;
    ts4_word t5;
    ts4_word t6;

    frame.loc54[0] = (ts4_word)0;
    ts4l_if_call_seq_u32_off0_831124C0((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc54[0]);
    t2 = frame.loc54[0];
    if (0 == (ts4_word)t2) {
        p7 = (ts4_word)0;
    } else {
        ts4_call_seq_fn_831235E8_83123740((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(fn_830FFB68((ts4_word)a0)), (ts4_word)a1);
        t5 = frame.loc54[0];
        t6 = fn_83109520((ts4_word)t5, (ts4_word)(ts4_word)&frame.loc70[0]);
        p7 = (ts4_word)t6;
    }
    return p7;
}

/* Loader_DLL.xex 0x8314E520: if_get u32@lbl_835312C4, u32@0x0, u32@0xc0, vcall, u32@0x0, u32@0x38 */
ts4_word fn_8314E520(ts4_word a0)
{
    ts4_word t107;
    ts4_word p8;
    ts4_word t4;
    ts4_word t1;
    int t7;

    t1 = *(volatile ts4_word *)lbl_835312C4;
    p8 = (ts4_word)t1;
    if (t1) {
        t107 = (*(ts4_word *)((char *)(ts4_word)(t1) + 0));
        t4 = ((ts4_word (*)(ts4_word))(((*(ts4_word *)(192 + (char *)(ts4_word)(t107))))))((ts4_word)t1);
        t7 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)(56 + (char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t4) + 0)))))))((ts4_word)t4, (ts4_word)a0);
        p8 = (ts4_word)t7;
    }
    return p8;
}

/* Loader_DLL.xex 0x8315DC68: fn  */
void fn_8315DC68(ts4_word a0, ts4_word a1)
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

    vv1 = __lvlx((void *)(a1), 0);
    vv2 = __vspltisw(0);
    vv3 = __lvrx((void *)(a1), 16);
    vv4 = __vupkd3d(vv2, 1);
    vv5 = __vor(vv1, vv3);
    vv6 = __vpermwi(vv4, 254);
    vv7 = __vaddfp(vv5, vv5);
    vv8 = __vspltw(vv5, 3);
    vv9 = __vpermwi(vv5, 7);
    vv10 = __vpermwi(vv4, 171);
    vv11 = __vmulfp(vv5, vv7);
    vv12 = __vpermwi(vv7, 155);
    vv13 = __vpermwi(vv7, 99);
    vv14 = __vmulfp(vv9, vv12);
    vv15 = __vmulfp(vv8, vv13);
    vv16 = __vpermwi(vv11, 64);
    vv17 = __vpermwi(vv11, 164);
    vv18 = __vsubfp(vv6, vv16);
    vv19 = __vaddfp(vv14, vv15);
    vv20 = __vsubfp(vv14, vv15);
    vv21 = __vsubfp(vv18, vv17);
    vv22 = __vpermwi(vv19, 66);
    vv23 = __vsldoi(vv20, vv19, 8);
    vv24 = __vrlimi(vv22, vv20, 6, 3);
    vv25 = __vpermwi(vv23, 136);
    vv26 = __vrlimi(vv21, vv4, 1, 3);
    vv27 = __vpermwi(vv26, 7);
    vv28 = __vrlimi(vv25, vv26, 3, 0);
    vv29 = __vmrglw(vv24, vv27);
    vv30 = __vrlimi(vv26, vv24, 6, 3);
    __stvlx(vv30, (void *)(a0), 0);
    __stvrx(vv30, (void *)(a0), 16);
    __stvlx(vv29, (void *)(a0), 16);
    __stvrx(vv29, (void *)(a0), 32);
    __stvlx(vv28, (void *)(a0), 32);
    __stvrx(vv28, (void *)(a0), 48);
    __stvlx(vv10, (void *)(a0), 48);
    __stvrx(vv10, (void *)(a0), 64);
    return;
}

/* Loader_DLL.xex 0x8315DED8: fn  */
void fn_8315DED8(ts4_word a0, ts4_word a1)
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

    vv1 = __lvlx((void *)(a1), 0);
    vv2 = __lvrx((void *)(a1), 16);
    vv3 = __vor(vv1, vv2);
    vv4 = __lvrx((void *)(a1), 32);
    vv5 = __lvlx((void *)(a1), 16);
    vv6 = __vor(vv5, vv4);
    vv7 = __lvrx((void *)(a1), 48);
    vv8 = __lvlx((void *)(a1), 32);
    vv9 = __vor(vv8, vv7);
    vv10 = __lvrx((void *)(a1), 64);
    vv11 = __lvlx((void *)(a1), 48);
    vv12 = __vor(vv11, vv10);
    vv13 = __vmrghw(vv3, vv9);
    vv14 = __vmrglw(vv3, vv9);
    vv15 = __vmrghw(vv6, vv12);
    vv16 = __vmrglw(vv6, vv12);
    vv17 = __vmrghw(vv13, vv15);
    vv18 = __vmrglw(vv13, vv15);
    vv19 = __vmrghw(vv14, vv16);
    vv20 = __vmrglw(vv14, vv16);
    __stvlx(vv17, (void *)(a0), 0);
    __stvrx(vv17, (void *)(a0), 16);
    __stvlx(vv18, (void *)(a0), 16);
    __stvrx(vv18, (void *)(a0), 32);
    __stvlx(vv19, (void *)(a0), 32);
    __stvrx(vv19, (void *)(a0), 48);
    __stvlx(vv20, (void *)(a0), 48);
    __stvrx(vv20, (void *)(a0), 64);
    return;
}

/* Loader_DLL.xex 0x8315DF60: fn  */
void fn_8315DF60(ts4_word a0, ts4_word a1, ts4_word a2)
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

    vv1 = __lvlx((void *)(a2), 0);
    vv2 = __lvlx((void *)(a1), 0);
    vv3 = __vspltisw(-1);
    vv4 = __lvrx((void *)(a1), 12);
    vv5 = __vslw(vv3, vv3);
    vv6 = __lvrx((void *)(a2), 12);
    vv7 = __vsldoi(vv4, vv4, 4);
    vv8 = __vsldoi(vv6, vv6, 4);
    vv9 = __vor(vv2, vv7);
    vv10 = __vor(vv1, vv8);
    vv11 = __vmsum3fp(vv9, vv10);
    vv12 = __vxor(vv11, vv5);
    vv13 = __vrlimi(vv12, vv10, 14, 0);
    __stvlx(vv13, (void *)(a0), 0);
    __stvrx(vv13, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x83175C88: if_get u32@0x0, u32@0x78, vcall, u32@0x8, u32@0x34, u32@0x2c */
ts4_word fn_83175C88(ts4_word a0)
{
    ts4_word t211;
    ts4_word t111;
    int t4;
    ts4_word t6;
    ts4_word t11;

    ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 120))))((ts4_word)a0, (ts4_word)0);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
    if ((int)t4 != 2) {
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 52))) + 40) += t6;
    }
    t211 = (*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    t111 = (*(ts4_word *)((char *)(ts4_word)(t211) + 92));
    t11 = ((ts4_word (*)(ts4_word, ts4_word))(t111))((ts4_word)(a0 + 4), (ts4_word)0);
    return t11;
}

/* Loader_DLL.xex 0x83486630: interpolate two vectors */
void fn_83486630(ts4_word a0, ts4_word a1, ts4_word a2, float f1)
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

    vv1 = __lvlx((void *)(a1), 0);
    vv2 = __lvlx((void *)(a2), 0);
    vv3 = __lvrx((void *)(a1), 16);
    vv4 = __lvrx((void *)(a2), 16);
    vv5 = __vor(vv1, vv3);
    vv6 = __vor(vv2, vv4);
    vv7 = __lvlx((void *)((ts4_word)&f1), 0);
    vv8 = __vspltw(vv7, 0);
    vv9 = __vsubfp(vv6, vv5);
    vv10 = __vmaddfp(vv9, vv8, vv5);
    __stvlx(vv10, (void *)(a0), 0);
    __stvrx(vv10, (void *)(a0), 16);
    return;
}
