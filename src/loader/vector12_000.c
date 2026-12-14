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
#include "../xbox360/ts4_vector.h"

extern char lbl_83086AD8[];
extern char lbl_830871A0[];
extern char lbl_830871B0[];
ts4_word fn_830B37D0();
ts4_word fn_830B5F18(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, float);

/* Loader_DLL.xex 0x830E31D0: fn  */
__vector4 ts4l_fn_830E31D0(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __lvsl((void *)(a0), 0);
    vv3 = *(__vector4 *)((ts4_word)(a0 + 7));
    vv4 = __vperm(vv1, vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x830E31E8: fn  */
__vector4 ts4l_fn_830E31E8(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __lvsl((void *)(a0), 0);
    vv3 = *(__vector4 *)((ts4_word)(a0 + 11));
    vv4 = __vperm(vv1, vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x830E3250: fn  */
void ts4l_fn_830E3250(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = __vspltw(vp1, 0);
    vv2 = __vspltw(vp1, 1);
    __stvewx(vv1, (void *)(a0), 0);
    __stvewx(vv2, (void *)(a0), 4);
    return;
}

/* Loader_DLL.xex 0x830E3268: fn  */
void ts4l_fn_830E3268(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __vspltw(vp1, 0);
    vv2 = __vspltw(vp1, 1);
    vv3 = __vspltw(vp1, 2);
    __stvewx(vv1, (void *)(a0), 0);
    __stvewx(vv2, (void *)(a0), 4);
    __stvewx(vv3, (void *)(a0), 8);
    return;
}

/* Loader_DLL.xex 0x830E3290: fn  */
void ts4l_fn_830E3290(ts4_word a0, __vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;

    vv1 = __lvsr((void *)(a0), 0);
    vv2 = __vperm(vp1, vp1, vv1);
    __stvewx(vv2, (void *)(a0), 0);
    __stvewx(vv2, (void *)(a0), 4);
    __stvewx(vv2, (void *)(a0), 8);
    __stvewx(vv2, (void *)(a0), 12);
    return;
}

/* Loader_DLL.xex 0x830E33A8: fn  */
__vector4 ts4l_fn_830E33A8(void)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __vspltisw(-6);
    vv2 = __vspltisw(13);
    vv3 = __vslw(vv2, vv1);
    return vv3;
}

/* Loader_DLL.xex 0x830F6AD8: fn  */
__vector4 ts4l_fn_830F6AD8(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __lvsl((void *)(a0), 0);
    vv3 = *(__vector4 *)((ts4_word)(a0 + 11));
    vv4 = __vperm(vv1, vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x8311B2B0: fn  */
__vector4 ts4l_fn_8311B2B0(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __lvsl((void *)(a0), 0);
    vv3 = *(__vector4 *)((ts4_word)(a0 + 15));
    vv4 = __vperm(vv1, vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x83122D58: fn  */
__vector4 ts4l_fn_83122D58(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = *(__vector4 *)((ts4_word)(a0));
    vv2 = __lvsl((void *)(a0), 0);
    vv3 = *(__vector4 *)((ts4_word)(a0 + 7));
    vv4 = __vperm(vv1, vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x83492620: if_call_seq u8@0x8c, u32@0xc, u32@0x4, fn_830B37D0, u32@0x4, lbl_830871B0 */
ts4_word ts4l_if_call_seq_u8_off8c_83492620(ts4_word a0)
{
    __vector4 vv6;
    __vector4 vv7;
    __vector4 vv8;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv11;
    ts4_word loc50[4];
    ts4_word loc60[4];
    unsigned char t1;
    ts4_word t2;
    ts4_word t5;
    float t12;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 140);
    if ((ts4_word)t1 == 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        fn_830B37D0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)0, (ts4_word)t2);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
        loc50[0] = (ts4_word)0;
        vv6 = __lvlx((void *)((ts4_word)&loc50[0]), 0);
        vv7 = __vsldoi(vv6, vv6, 4);
        vv8 = __vupkd3d(vv7, 0);
        vv9 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830871B0));
        vv10 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830871A0));
        vv11 = __vmaddfp(vv9, vv8, vv10);
        t12 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83086AD8) + 16);
        *(__vector4 *)((ts4_word)((ts4_word)&loc60[0])) = vv11;
        fn_830B5F18((ts4_word)t5, (ts4_word)15, (ts4_word)0, (ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)lbl_830871B0, (ts4_word)0, (ts4_word)(ts4_word)lbl_83086AD8, t12);
    }
    return 0;
}
