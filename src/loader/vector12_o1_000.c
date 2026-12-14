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

extern char lbl_830009F8[];
extern char lbl_83000A10[];
extern char lbl_8307E200[];
extern char lbl_830871A0[];
extern char lbl_830871B0[];

/* Loader_DLL.xex 0x830B4A30: addr lbl_830871B0, lbl_830871A0 */
__vector4 ts4l_addr_lbl_830871B0_830B4A30(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = __vsldoi(vv1, vv1, 4);
    vv3 = __vupkd3d(vv2, 0);
    vv4 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830871B0));
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)lbl_830871A0));
    vv6 = __vmaddfp(vv4, vv3, vv5);
    return vv6;
}

/* Loader_DLL.xex 0x830E33D0: fn  */
__vector4 ts4l_fn_830E33D0(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __vspltisw(-1);
    vv2 = __vslw(vv1, vv1);
    vv3 = __vxor(vp1, vv2);
    return vv3;
}

/* Loader_DLL.xex 0x830E3DA0: fn  */
__vector4 ts4l_fn_830E3DA0(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = __vspltisw(0);
    vv2 = __vsldoi(vv1, vp2, 8);
    vv3 = __vsldoi(vv1, vp1, 8);
    vv4 = __vmsum4fp(vv3, vv2);
    return vv4;
}

/* Loader_DLL.xex 0x830E3DB8: fn  */
__vector4 ts4l_fn_830E3DB8(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;

    vv1 = __vspltisw(0);
    vv2 = __vsldoi(vv1, vp1, 8);
    vv3 = __vmsum4fp(vv2, vv2);
    return vv3;
}

/* Loader_DLL.xex 0x830E5390: fn  */
void ts4l_fn_830E5390(ts4_word a0, __vector4 vp1)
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

    vv1 = __vaddfp(vp1, vp1);
    vv2 = __vspltisw(0);
    vv3 = __vspltw(vp1, 3);
    vv4 = __vpermwi(vp1, 7);
    vv5 = __vupkd3d(vv2, 1);
    vv6 = __vpermwi(vv5, 254);
    vv7 = __vpermwi(vv5, 171);
    vv8 = __vmulfp(vp1, vv1);
    vv9 = __vpermwi(vv1, 155);
    vv10 = __vpermwi(vv1, 99);
    vv11 = __vmulfp(vv4, vv9);
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv7;
    vv12 = __vmulfp(vv3, vv10);
    vv13 = __vpermwi(vv8, 64);
    vv14 = __vpermwi(vv8, 164);
    vv15 = __vsubfp(vv6, vv13);
    vv16 = __vaddfp(vv11, vv12);
    vv17 = __vsubfp(vv11, vv12);
    vv18 = __vsubfp(vv15, vv14);
    vv19 = __vpermwi(vv16, 66);
    vv20 = __vsldoi(vv17, vv16, 8);
    vv21 = __vrlimi(vv19, vv17, 6, 3);
    vv22 = __vpermwi(vv20, 136);
    vv23 = __vrlimi(vv18, vv5, 1, 3);
    vv24 = __vpermwi(vv23, 7);
    vv25 = __vrlimi(vv22, vv23, 3, 0);
    vv26 = __vmrglw(vv21, vv24);
    vv27 = __vrlimi(vv23, vv21, 6, 3);
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv25;
    *(__vector4 *)((ts4_word)(a0)) = vv27;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv26;
    return;
}

/* Loader_DLL.xex 0x830E5550: fn  */
void ts4l_fn_830E5550(ts4_word a0, __vector4 vp1, __vector4 vp2, __vector4 vp3)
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
    __vector4 vv44;
    __vector4 vv45;
    __vector4 vv46;

    vv1 = __vmsum3fp(vp2, vp2);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(-1);
    vv4 = __vpermwi(vp3, 99);
    vv5 = __vpermwi(vp3, 135);
    vv6 = __vcfsx(vv2, 1);
    vv7 = __vspltisw(0);
    vv8 = __vslw(vv3, vv3);
    vv9 = __vupkd3d(vv7, 1);
    vv10 = __vxor(vp1, vv8);
    vv11 = __vpermwi(vv9, 171);
    vv12 = __vrsqrtefp(vv1);
    vv13 = __vmulfp(vv1, vv6);
    vv14 = __vmulfp(vv12, vv12);
    vv15 = __vnmsubfp(vv13, vv14, vv6);
    vv16 = __vmaddfp(vv12, vv15, vv12);
    vv17 = __vmulfp(vp2, vv16);
    vv18 = __vpermwi(vv17, 135);
    vv19 = __vmsum3fp(vv17, vv10);
    vv20 = __vpermwi(vv17, 99);
    vv21 = __vmulfp(vv4, vv18);
    vv22 = __vnmsubfp(vv5, vv20, vv21);
    vv23 = __vrlimi(vv19, vv17, 14, 0);
    vv24 = __vmsum3fp(vv22, vv22);
    vv25 = __vrsqrtefp(vv24);
    vv26 = __vmulfp(vv24, vv6);
    vv27 = __vmulfp(vv25, vv25);
    vv28 = __vnmsubfp(vv26, vv27, vv6);
    vv29 = __vmaddfp(vv25, vv28, vv25);
    vv30 = __vmulfp(vv22, vv29);
    vv31 = __vpermwi(vv30, 135);
    vv32 = __vmsum3fp(vv30, vv10);
    vv33 = __vpermwi(vv30, 99);
    vv34 = __vmulfp(vv20, vv31);
    vv35 = __vnmsubfp(vv18, vv33, vv34);
    vv36 = __vrlimi(vv32, vv30, 14, 0);
    vv37 = __vmrghw(vv36, vv23);
    vv38 = __vmrglw(vv36, vv23);
    vv39 = __vmsum3fp(vv35, vv10);
    vv40 = __vrlimi(vv39, vv35, 14, 0);
    vv41 = __vmrghw(vv40, vv11);
    vv42 = __vmrglw(vv40, vv11);
    vv43 = __vmrghw(vv37, vv41);
    vv44 = __vmrglw(vv37, vv41);
    vv45 = __vmrghw(vv38, vv42);
    vv46 = __vmrglw(vv38, vv42);
    *(__vector4 *)((ts4_word)(a0)) = vv43;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv44;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv45;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv46;
    return;
}

/* Loader_DLL.xex 0x830E5B58: fn  */
__vector4 ts4l_fn_830E5B58(__vector4 vp1, __vector4 vp2)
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

    vv1 = __vspltisw(-1);
    vv2 = __vpermwi(vp2, 177);
    vv3 = __vpermwi(vp2, 78);
    vv4 = __vpermwi(vp2, 228);
    vv5 = __vslw(vv1, vv1);
    vv6 = __vxor(vp1, vv5);
    vv7 = __vrlimi(vv6, vp1, 11, 0);
    vv8 = __vrlimi(vv6, vp1, 1, 0);
    vv9 = __vrlimi(vv6, vp1, 13, 0);
    vv10 = __vrlimi(vv6, vp1, 7, 0);
    vv11 = __vmsum4fp(vv7, vv4);
    vv12 = __vmsum4fp(vv8, vp2);
    vv13 = __vmsum4fp(vv9, vv2);
    vv14 = __vmsum4fp(vv10, vv3);
    vv15 = __vmrghw(vv13, vv12);
    vv16 = __vmrghw(vv11, vv14);
    vv17 = __vmrghw(vv16, vv15);
    return vv17;
}

/* Loader_DLL.xex 0x830E5BB8: fn  */
__vector4 ts4l_fn_830E5BB8(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;

    vv1 = __vspltisw(-1);
    vv2 = __vslw(vv1, vv1);
    vv3 = __vxor(vp1, vv2);
    vv4 = __vrlimi(vv3, vp1, 1, 0);
    return vv4;
}

/* Loader_DLL.xex 0x830E8330: fn  */
__vector4 ts4l_fn_830E8330(__vector4 vp1, __vector4 vp2)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;

    vv1 = __vmsum3fp(vp1, vp2);
    vv2 = __vspltisw(-1);
    vv3 = __vslw(vv2, vv2);
    vv4 = __vxor(vv1, vv3);
    vv5 = __vrlimi(vv4, vp2, 14, 0);
    return vv5;
}

/* Loader_DLL.xex 0x830E8348: fn  */
__vector4 ts4l_fn_830E8348(__vector4 vp1, __vector4 vp2, __vector4 vp3)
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

    vv1 = __vsubfp(vp1, vp2);
    vv2 = __vspltisw(1);
    vv3 = __vsubfp(vp1, vp3);
    vv4 = __vspltisw(-1);
    vv5 = __vspltisw(0);
    vv6 = __vcfsx(vv2, 1);
    vv7 = __vslw(vv4, vv4);
    vv8 = __vpermwi(vv1, 99);
    vv9 = __vpermwi(vv3, 135);
    vv10 = __vpermwi(vv1, 135);
    vv11 = __vpermwi(vv3, 99);
    vv12 = __vmulfp(vv8, vv9);
    vv13 = __vnmsubfp(vv10, vv11, vv12);
    vv14 = __vmsum3fp(vv13, vv13);
    vv15 = __vrsqrtefp(vv14);
    vv16 = __vmulfp(vv14, vv6);
    vv17 = __vcmpeqfp(vv14, vv5);
    vv18 = __vmulfp(vv15, vv15);
    vv19 = __vnmsubfp(vv16, vv18, vv6);
    vv20 = __vmaddfp(vv15, vv19, vv15);
    vv21 = __vmulfp(vv13, vv20);
    vv22 = __vsel(vv21, vv14, vv17);
    vv23 = __vmsum3fp(vv22, vp1);
    vv24 = __vxor(vv23, vv7);
    vv25 = __vrlimi(vv24, vv22, 14, 0);
    return vv25;
}

/* Loader_DLL.xex 0x830E83B8: addr lbl_83000A10 */
__vector4 ts4l_addr_lbl_83000A10_830E83B8(float f1, __vector4 vp1)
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
    ts4_word locm10[4];

    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv1 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv2 = *(__vector4 *)((ts4_word)((ts4_word)lbl_83000A10));
    vv3 = __vmulfp(vp1, vv2);
    vv4 = __vsldoi(vv3, vv3, 8);
    vv5 = __vaddfp(vv3, vv4);
    vv6 = __vsldoi(vv5, vv5, 4);
    vv7 = __vaddfp(vv5, vv6);
    vv8 = __vsubfp(vp1, vv7);
    vv9 = __vmaddfp(vv8, vv1, vv7);
    vv10 = __vrlimi(vv9, vp1, 1, 0);
    return vv10;
}

/* Loader_DLL.xex 0x830EA698: fn  */
void ts4l_fn_830EA698(ts4_word a0, ts4_word a1, ts4_word a2)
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

    vv1 = __vspltisw(-1);
    vv2 = *(__vector4 *)((ts4_word)(a1));
    vv3 = __lvsl((void *)(a1), 0);
    vv4 = *(__vector4 *)((ts4_word)(a2));
    vv5 = __vslw(vv1, vv1);
    vv6 = __lvsl((void *)(a2), 0);
    vv7 = *(__vector4 *)((ts4_word)(a1 + 15));
    vv8 = *(__vector4 *)((ts4_word)(a2 + 15));
    vv9 = __vperm(vv2, vv7, vv3);
    vv10 = __vperm(vv4, vv8, vv6);
    vv11 = __vxor(vv9, vv5);
    vv12 = __vpermwi(vv10, 177);
    vv13 = __vpermwi(vv10, 78);
    vv14 = __vpermwi(vv10, 228);
    vv15 = __vrlimi(vv11, vv9, 11, 0);
    vv16 = __vrlimi(vv11, vv9, 1, 0);
    vv17 = __vrlimi(vv11, vv9, 13, 0);
    vv18 = __vrlimi(vv11, vv9, 7, 0);
    vv19 = __vmsum4fp(vv15, vv14);
    vv20 = __vmsum4fp(vv16, vv10);
    vv21 = __vmsum4fp(vv17, vv12);
    vv22 = __vmsum4fp(vv18, vv13);
    vv23 = __vmrghw(vv21, vv20);
    vv24 = __vmrghw(vv19, vv22);
    vv25 = __vmrghw(vv24, vv23);
    __stvlx(vv25, (void *)(a0), 0);
    __stvrx(vv25, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830EBD20: addr lbl_83000A10 */
void ts4l_addr_lbl_83000A10_830EBD20(ts4_word a0, ts4_word a1, float f1)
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
    ts4_word locm10[4];

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    *(float *)((char *)locm10 + 4) = f1;
    vv3 = *(__vector4 *)((ts4_word)(a1 + 15));
    *(float *)((char *)locm10 + 0) = f1;
    vv4 = __vperm(vv1, vv3, vv2);
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)lbl_83000A10));
    vv7 = __vmulfp(vv4, vv6);
    vv8 = __vsldoi(vv7, vv7, 8);
    vv9 = __vaddfp(vv7, vv8);
    vv10 = __vsldoi(vv9, vv9, 4);
    vv11 = __vaddfp(vv9, vv10);
    vv12 = __vsubfp(vv4, vv11);
    vv13 = __vmaddfp(vv12, vv5, vv11);
    vv14 = __vrlimi(vv13, vv4, 1, 0);
    __stvlx(vv14, (void *)(a0), 0);
    __stvrx(vv14, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830EBD88: fn  */
void ts4l_fn_830EBD88(ts4_word a0, ts4_word a1, float f1)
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
    ts4_word locm10[4];

    vv1 = __vspltisw(1);
    vv2 = *(__vector4 *)((ts4_word)(a1));
    vv3 = __lvsl((void *)(a1), 0);
    *(float *)((char *)locm10 + 12) = f1;
    vv4 = __vcfsx(vv1, 1);
    *(float *)((char *)locm10 + 8) = f1;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 15));
    *(float *)((char *)locm10 + 4) = f1;
    vv6 = __vperm(vv2, vv5, vv3);
    *(float *)((char *)locm10 + 0) = f1;
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv8 = __vsubfp(vv6, vv4);
    vv9 = __vmaddfp(vv8, vv7, vv4);
    vv10 = __vrlimi(vv9, vv6, 1, 0);
    __stvlx(vv10, (void *)(a0), 0);
    __stvrx(vv10, (void *)(a0), 16);
    return;
}

/* Loader_DLL.xex 0x830EDDE0: fn  */
void ts4l_fn_830EDDE0(ts4_word a0, __vector4 vp1, __vector4 vp2, __vector4 vp3)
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
    __vector4 vv44;
    __vector4 vv45;
    __vector4 vv46;
    __vector4 vv47;

    vv1 = __vsubfp(vp2, vp1);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(-1);
    vv4 = __vpermwi(vp3, 99);
    vv5 = __vpermwi(vp3, 135);
    vv6 = __vcfsx(vv2, 1);
    vv7 = __vspltisw(0);
    vv8 = __vslw(vv3, vv3);
    vv9 = __vupkd3d(vv7, 1);
    vv10 = __vxor(vp1, vv8);
    vv11 = __vmsum3fp(vv1, vv1);
    vv12 = __vpermwi(vv9, 171);
    vv13 = __vrsqrtefp(vv11);
    vv14 = __vmulfp(vv11, vv6);
    vv15 = __vmulfp(vv13, vv13);
    vv16 = __vnmsubfp(vv14, vv15, vv6);
    vv17 = __vmaddfp(vv13, vv16, vv13);
    vv18 = __vmulfp(vv1, vv17);
    vv19 = __vpermwi(vv18, 135);
    vv20 = __vmsum3fp(vv18, vv10);
    vv21 = __vpermwi(vv18, 99);
    vv22 = __vmulfp(vv4, vv19);
    vv23 = __vnmsubfp(vv5, vv21, vv22);
    vv24 = __vrlimi(vv20, vv18, 14, 0);
    vv25 = __vmsum3fp(vv23, vv23);
    vv26 = __vrsqrtefp(vv25);
    vv27 = __vmulfp(vv25, vv6);
    vv28 = __vmulfp(vv26, vv26);
    vv29 = __vnmsubfp(vv27, vv28, vv6);
    vv30 = __vmaddfp(vv26, vv29, vv26);
    vv31 = __vmulfp(vv23, vv30);
    vv32 = __vpermwi(vv31, 135);
    vv33 = __vmsum3fp(vv31, vv10);
    vv34 = __vpermwi(vv31, 99);
    vv35 = __vmulfp(vv21, vv32);
    vv36 = __vnmsubfp(vv19, vv34, vv35);
    vv37 = __vrlimi(vv33, vv31, 14, 0);
    vv38 = __vmrghw(vv37, vv24);
    vv39 = __vmrglw(vv37, vv24);
    vv40 = __vmsum3fp(vv36, vv10);
    vv41 = __vrlimi(vv40, vv36, 14, 0);
    vv42 = __vmrghw(vv41, vv12);
    vv43 = __vmrglw(vv41, vv12);
    vv44 = __vmrghw(vv38, vv42);
    vv45 = __vmrglw(vv38, vv42);
    vv46 = __vmrghw(vv39, vv43);
    vv47 = __vmrglw(vv39, vv43);
    *(__vector4 *)((ts4_word)(a0)) = vv44;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv45;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv46;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv47;
    return;
}

/* Loader_DLL.xex 0x830EDEC8: fn  */
void ts4l_fn_830EDEC8(ts4_word a0, __vector4 vp1, __vector4 vp2, __vector4 vp3)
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
    __vector4 vv44;
    __vector4 vv45;
    __vector4 vv46;
    __vector4 vv47;

    vv1 = __vsubfp(vp1, vp2);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(-1);
    vv4 = __vpermwi(vp3, 99);
    vv5 = __vpermwi(vp3, 135);
    vv6 = __vcfsx(vv2, 1);
    vv7 = __vspltisw(0);
    vv8 = __vslw(vv3, vv3);
    vv9 = __vupkd3d(vv7, 1);
    vv10 = __vxor(vp1, vv8);
    vv11 = __vmsum3fp(vv1, vv1);
    vv12 = __vpermwi(vv9, 171);
    vv13 = __vrsqrtefp(vv11);
    vv14 = __vmulfp(vv11, vv6);
    vv15 = __vmulfp(vv13, vv13);
    vv16 = __vnmsubfp(vv14, vv15, vv6);
    vv17 = __vmaddfp(vv13, vv16, vv13);
    vv18 = __vmulfp(vv1, vv17);
    vv19 = __vpermwi(vv18, 135);
    vv20 = __vmsum3fp(vv18, vv10);
    vv21 = __vpermwi(vv18, 99);
    vv22 = __vmulfp(vv4, vv19);
    vv23 = __vnmsubfp(vv5, vv21, vv22);
    vv24 = __vrlimi(vv20, vv18, 14, 0);
    vv25 = __vmsum3fp(vv23, vv23);
    vv26 = __vrsqrtefp(vv25);
    vv27 = __vmulfp(vv25, vv6);
    vv28 = __vmulfp(vv26, vv26);
    vv29 = __vnmsubfp(vv27, vv28, vv6);
    vv30 = __vmaddfp(vv26, vv29, vv26);
    vv31 = __vmulfp(vv23, vv30);
    vv32 = __vpermwi(vv31, 135);
    vv33 = __vmsum3fp(vv31, vv10);
    vv34 = __vpermwi(vv31, 99);
    vv35 = __vmulfp(vv21, vv32);
    vv36 = __vnmsubfp(vv19, vv34, vv35);
    vv37 = __vrlimi(vv33, vv31, 14, 0);
    vv38 = __vmrghw(vv37, vv24);
    vv39 = __vmrglw(vv37, vv24);
    vv40 = __vmsum3fp(vv36, vv10);
    vv41 = __vrlimi(vv40, vv36, 14, 0);
    vv42 = __vmrghw(vv41, vv12);
    vv43 = __vmrglw(vv41, vv12);
    vv44 = __vmrghw(vv38, vv42);
    vv45 = __vmrglw(vv38, vv42);
    vv46 = __vmrghw(vv39, vv43);
    vv47 = __vmrglw(vv39, vv43);
    *(__vector4 *)((ts4_word)(a0)) = vv44;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv45;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv46;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv47;
    return;
}

/* Loader_DLL.xex 0x830F0E90: fn  */
void ts4l_fn_830F0E90(ts4_word a0, ts4_word a1)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    vv3 = __lvsr((void *)(a0), 0);
    vv4 = *(__vector4 *)((ts4_word)(a1 + 16));
    vv5 = *(__vector4 *)((ts4_word)(a1 + 32));
    vv6 = *(__vector4 *)((ts4_word)(a1 + 48));
    vv7 = __vperm(vv1, vv4, vv2);
    vv8 = *(__vector4 *)((ts4_word)(a1 + 63));
    vv9 = __vperm(vv4, vv5, vv2);
    vv10 = __vperm(vv5, vv6, vv2);
    vv11 = __vperm(vv6, vv8, vv2);
    vv12 = __vmrghw(vv7, vv10);
    vv13 = __vmrghw(vv9, vv11);
    vv14 = __vmrglw(vv9, vv11);
    vv15 = __vmrglw(vv7, vv10);
    vv16 = __vmrghw(vv12, vv13);
    vv17 = __vmrglw(vv12, vv13);
    vv18 = __vmrghw(vv15, vv14);
    vv19 = __vmrglw(vv15, vv14);
    vv20 = __vperm(vv16, vv16, vv3);
    vv21 = __vperm(vv17, vv17, vv3);
    vv22 = __vperm(vv18, vv18, vv3);
    vv23 = __vperm(vv19, vv19, vv3);
    __stvewx(vv20, (void *)(a0), 0);
    __stvewx(vv20, (void *)(a0), 4);
    __stvewx(vv20, (void *)(a0), 8);
    __stvewx(vv20, (void *)(a0), 12);
    __stvewx(vv21, (void *)(a0), 16);
    __stvewx(vv21, (void *)(a0), 20);
    __stvewx(vv21, (void *)(a0), 24);
    __stvewx(vv21, (void *)(a0), 28);
    __stvewx(vv22, (void *)(a0), 32);
    __stvewx(vv22, (void *)(a0), 36);
    __stvewx(vv22, (void *)(a0), 40);
    __stvewx(vv22, (void *)(a0), 44);
    __stvewx(vv23, (void *)(a0), 48);
    __stvewx(vv23, (void *)(a0), 52);
    __stvewx(vv23, (void *)(a0), 56);
    __stvewx(vv23, (void *)(a0), 60);
    return;
}

/* Loader_DLL.xex 0x830F1390: get  */
void ts4l_get_830F1390(ts4_word a0, float f1, float f2, float f3)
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
    __vector4 vv15;
    ts4_word locm50[4];
    ts4_word locm40[4];
    ts4_word locm30[4];
    float t3;

    *(float *)((char *)locm50 + 0) = f3;
    vv1 = __vspltisw(0);
    *(float *)((char *)locm40 + 0) = f1;
    *(float *)((char *)locm30 + 0) = f2;
    vv2 = __lvsr((void *)(a0), 0);
    t3 = *(float *)lbl_830009F8;
    vv4 = __vupkd3d(vv1, 1);
    *(float *)((char *)locm50 + 4) = t3;
    *(float *)((char *)locm50 + 8) = t3;
    *(float *)((char *)locm50 + 12) = t3;
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)&locm50[0]));
    *(float *)((char *)locm40 + 4) = t3;
    *(float *)((char *)locm40 + 8) = t3;
    *(float *)((char *)locm40 + 12) = t3;
    vv6 = *(__vector4 *)((ts4_word)((ts4_word)&locm40[0]));
    vv7 = __vrlimi(vv6, vv1, 7, 0);
    *(float *)((char *)locm30 + 4) = t3;
    vv8 = __vpermwi(vv4, 171);
    *(float *)((char *)locm30 + 8) = t3;
    vv9 = __vperm(vv7, vv7, vv2);
    *(float *)((char *)locm30 + 12) = t3;
    vv10 = __vrlimi(vv1, vv5, 2, 2);
    vv11 = *(__vector4 *)((ts4_word)((ts4_word)&locm30[0]));
    vv12 = __vrlimi(vv1, vv11, 4, 3);
    vv13 = __vperm(vv12, vv12, vv2);
    __stvewx(vv9, (void *)(a0), 0);
    vv14 = __vperm(vv10, vv10, vv2);
    __stvewx(vv9, (void *)(a0), 4);
    __stvewx(vv9, (void *)(a0), 8);
    __stvewx(vv9, (void *)(a0), 12);
    vv15 = __vperm(vv8, vv8, vv2);
    __stvewx(vv13, (void *)(a0), 16);
    __stvewx(vv13, (void *)(a0), 20);
    __stvewx(vv13, (void *)(a0), 24);
    __stvewx(vv13, (void *)(a0), 28);
    __stvewx(vv14, (void *)(a0), 32);
    __stvewx(vv14, (void *)(a0), 36);
    __stvewx(vv14, (void *)(a0), 40);
    __stvewx(vv14, (void *)(a0), 44);
    __stvewx(vv15, (void *)(a0), 48);
    __stvewx(vv15, (void *)(a0), 52);
    __stvewx(vv15, (void *)(a0), 56);
    __stvewx(vv15, (void *)(a0), 60);
    return;
}

/* Loader_DLL.xex 0x830F1EC0: fn  */
void ts4l_fn_830F1EC0(ts4_word a0, ts4_word a1)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    vv3 = __vspltisw(0);
    vv4 = __lvsr((void *)(a0), 0);
    vv5 = *(__vector4 *)((ts4_word)(a1 + 15));
    vv6 = __vupkd3d(vv3, 1);
    vv7 = __vperm(vv1, vv5, vv2);
    vv8 = __vpermwi(vv6, 171);
    vv9 = __vpermwi(vv6, 254);
    vv10 = __vaddfp(vv7, vv7);
    vv11 = __vpermwi(vv7, 7);
    vv12 = __vspltw(vv7, 3);
    vv13 = __vperm(vv8, vv8, vv4);
    vv14 = __vmulfp(vv7, vv10);
    vv15 = __vpermwi(vv10, 155);
    vv16 = __vpermwi(vv10, 99);
    vv17 = __vmulfp(vv11, vv15);
    vv18 = __vmulfp(vv12, vv16);
    vv19 = __vpermwi(vv14, 64);
    vv20 = __vpermwi(vv14, 164);
    vv21 = __vsubfp(vv9, vv19);
    vv22 = __vaddfp(vv17, vv18);
    vv23 = __vsubfp(vv17, vv18);
    vv24 = __vsubfp(vv21, vv20);
    vv25 = __vpermwi(vv22, 66);
    vv26 = __vsldoi(vv23, vv22, 8);
    vv27 = __vrlimi(vv25, vv23, 6, 3);
    vv28 = __vpermwi(vv26, 136);
    vv29 = __vrlimi(vv24, vv6, 1, 3);
    vv30 = __vpermwi(vv29, 7);
    vv31 = __vrlimi(vv28, vv29, 3, 0);
    vv32 = __vrlimi(vv29, vv27, 6, 3);
    vv33 = __vmrglw(vv27, vv30);
    vv34 = __vperm(vv31, vv31, vv4);
    vv35 = __vperm(vv32, vv32, vv4);
    vv36 = __vperm(vv33, vv33, vv4);
    __stvewx(vv35, (void *)(a0), 0);
    __stvewx(vv35, (void *)(a0), 4);
    __stvewx(vv35, (void *)(a0), 8);
    __stvewx(vv35, (void *)(a0), 12);
    __stvewx(vv36, (void *)(a0), 16);
    __stvewx(vv36, (void *)(a0), 20);
    __stvewx(vv36, (void *)(a0), 24);
    __stvewx(vv36, (void *)(a0), 28);
    __stvewx(vv34, (void *)(a0), 32);
    __stvewx(vv34, (void *)(a0), 36);
    __stvewx(vv34, (void *)(a0), 40);
    __stvewx(vv34, (void *)(a0), 44);
    __stvewx(vv13, (void *)(a0), 48);
    __stvewx(vv13, (void *)(a0), 52);
    __stvewx(vv13, (void *)(a0), 56);
    __stvewx(vv13, (void *)(a0), 60);
    return;
}

/* Loader_DLL.xex 0x830F42A8: fn  */
void ts4l_fn_830F42A8(ts4_word a0, ts4_word a1)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    vv3 = __vspltisw(1);
    vv4 = __vspltisw(-2);
    vv5 = __lvsr((void *)(a0), 0);
    vv6 = __vspltisw(0);
    vv7 = *(__vector4 *)((ts4_word)(a1 + 15));
    vv8 = __vcfsx(vv3, 1);
    vv9 = __vcfsx(vv4, 0);
    vv10 = __vperm(vv1, vv7, vv2);
    vv11 = __vupkd3d(vv6, 1);
    vv12 = __vmsum3fp(vv10, vv10);
    vv13 = __vrlimi(vv6, vv10, 14, 0);
    vv14 = __vpermwi(vv11, 234);
    vv15 = __vpermwi(vv11, 186);
    vv16 = __vpermwi(vv11, 174);
    vv17 = __vpermwi(vv11, 171);
    vv18 = __vmulfp(vv13, vv9);
    vv19 = __vrsqrtefp(vv12);
    vv20 = __vmulfp(vv12, vv8);
    vv21 = __vmulfp(vv19, vv19);
    vv22 = __vnmsubfp(vv20, vv21, vv8);
    vv23 = __vmaddfp(vv19, vv22, vv19);
    vv24 = __vmulfp(vv10, vv23);
    vv25 = __vmulfp(vv18, vv23);
    vv26 = __vspltw(vv24, 0);
    vv27 = __vspltw(vv24, 1);
    vv28 = __vspltw(vv24, 2);
    vv29 = __vspltw(vv24, 3);
    vv30 = __vmaddfp(vv26, vv25, vv14);
    vv31 = __vmaddfp(vv27, vv25, vv15);
    vv32 = __vmaddfp(vv28, vv25, vv16);
    vv33 = __vmaddfp(vv29, vv25, vv17);
    vv34 = __vperm(vv30, vv30, vv5);
    vv35 = __vperm(vv31, vv31, vv5);
    vv36 = __vperm(vv32, vv32, vv5);
    vv37 = __vperm(vv33, vv33, vv5);
    __stvewx(vv34, (void *)(a0), 0);
    __stvewx(vv34, (void *)(a0), 4);
    __stvewx(vv34, (void *)(a0), 8);
    __stvewx(vv34, (void *)(a0), 12);
    __stvewx(vv35, (void *)(a0), 16);
    __stvewx(vv35, (void *)(a0), 20);
    __stvewx(vv35, (void *)(a0), 24);
    __stvewx(vv35, (void *)(a0), 28);
    __stvewx(vv36, (void *)(a0), 32);
    __stvewx(vv36, (void *)(a0), 36);
    __stvewx(vv36, (void *)(a0), 40);
    __stvewx(vv36, (void *)(a0), 44);
    __stvewx(vv37, (void *)(a0), 48);
    __stvewx(vv37, (void *)(a0), 52);
    __stvewx(vv37, (void *)(a0), 56);
    __stvewx(vv37, (void *)(a0), 60);
    return;
}

/* Loader_DLL.xex 0x830F6C30: fn  */
float ts4l_fn_830F6C30(ts4_word a0, ts4_word a1)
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
    ts4_word locm10[4];

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a0));
    vv3 = __lvsl((void *)(a1), 0);
    vv4 = __lvsl((void *)(a0), 0);
    vv5 = *(__vector4 *)((ts4_word)(a1 + 11));
    vv6 = *(__vector4 *)((ts4_word)(a0 + 11));
    vv7 = __vperm(vv1, vv5, vv3);
    vv8 = __vperm(vv2, vv6, vv4);
    vv9 = __vmsum3fp(vv8, vv7);
    *(__vector4 *)((ts4_word)((ts4_word)&locm10[0])) = vv9;
    return (*(float *)((char *)locm10 + 0));
}

/* Loader_DLL.xex 0x83100FA0: fn  */
void ts4l_fn_83100FA0(ts4_word a0)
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

    vv1 = __vspltisw(0);
    vv2 = __lvsr((void *)(a0), 0);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __vpermwi(vv3, 234);
    vv5 = __vpermwi(vv3, 186);
    vv6 = __vpermwi(vv3, 174);
    vv7 = __vpermwi(vv3, 171);
    vv8 = __vperm(vv4, vv4, vv2);
    vv9 = __vperm(vv5, vv5, vv2);
    vv10 = __vperm(vv6, vv6, vv2);
    vv11 = __vperm(vv7, vv7, vv2);
    __stvewx(vv8, (void *)(a0), 0);
    __stvewx(vv8, (void *)(a0), 4);
    __stvewx(vv8, (void *)(a0), 8);
    __stvewx(vv8, (void *)(a0), 12);
    __stvewx(vv9, (void *)(a0), 16);
    __stvewx(vv9, (void *)(a0), 20);
    __stvewx(vv9, (void *)(a0), 24);
    __stvewx(vv9, (void *)(a0), 28);
    __stvewx(vv10, (void *)(a0), 32);
    __stvewx(vv10, (void *)(a0), 36);
    __stvewx(vv10, (void *)(a0), 40);
    __stvewx(vv10, (void *)(a0), 44);
    __stvewx(vv11, (void *)(a0), 48);
    __stvewx(vv11, (void *)(a0), 52);
    __stvewx(vv11, (void *)(a0), 56);
    __stvewx(vv11, (void *)(a0), 60);
    return;
}

/* Loader_DLL.xex 0x8311B3D8: fn  */
void ts4l_fn_8311B3D8(ts4_word a0, ts4_word a1, ts4_word a2, float f1)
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
    ts4_word locm10[4];

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    vv3 = *(__vector4 *)((ts4_word)(a2));
    vv4 = __lvsl((void *)(a2), 0);
    *(float *)((char *)locm10 + 12) = f1;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 11));
    vv6 = *(__vector4 *)((ts4_word)(a2 + 11));
    vv7 = __vperm(vv1, vv5, vv2);
    *(float *)((char *)locm10 + 8) = f1;
    vv8 = __vperm(vv3, vv6, vv4);
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv9 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv10 = __vsubfp(vv8, vv7);
    vv11 = __vmaddfp(vv10, vv9, vv7);
    vv12 = __vspltw(vv11, 0);
    vv13 = __vspltw(vv11, 1);
    vv14 = __vspltw(vv11, 2);
    __stvewx(vv12, (void *)(a0), 0);
    __stvewx(vv13, (void *)(a0), 4);
    __stvewx(vv14, (void *)(a0), 8);
    return;
}

/* Loader_DLL.xex 0x8311B440: fn  */
void ts4l_fn_8311B440(ts4_word a0, ts4_word a1, ts4_word a2, float f1)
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
    ts4_word locm10[4];

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = __lvsl((void *)(a1), 0);
    vv3 = *(__vector4 *)((ts4_word)(a2));
    vv4 = __lvsl((void *)(a2), 0);
    *(float *)((char *)locm10 + 12) = f1;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 15));
    vv6 = *(__vector4 *)((ts4_word)(a2 + 15));
    vv7 = __vperm(vv1, vv5, vv2);
    *(float *)((char *)locm10 + 8) = f1;
    vv8 = __vperm(vv3, vv6, vv4);
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv9 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv10 = __lvsr((void *)(a0), 0);
    vv11 = __vsubfp(vv8, vv7);
    vv12 = __vmaddfp(vv11, vv9, vv7);
    vv13 = __vperm(vv12, vv12, vv10);
    __stvewx(vv13, (void *)(a0), 0);
    __stvewx(vv13, (void *)(a0), 4);
    __stvewx(vv13, (void *)(a0), 8);
    __stvewx(vv13, (void *)(a0), 12);
    return;
}

/* Loader_DLL.xex 0x83122DE8: fn  */
void ts4l_fn_83122DE8(ts4_word a0, ts4_word a1, float f1)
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
    ts4_word locm10[4];

    *(float *)((char *)locm10 + 12) = f1;
    *(float *)((char *)locm10 + 8) = f1;
    vv1 = __vspltisw(0);
    *(float *)((char *)locm10 + 4) = f1;
    *(float *)((char *)locm10 + 0) = f1;
    vv2 = *(__vector4 *)((ts4_word)(a1));
    vv3 = *(__vector4 *)((ts4_word)((ts4_word)&locm10[0]));
    vv4 = __vrefp(vv3);
    vv5 = __vupkd3d(vv1, 1);
    vv6 = *(__vector4 *)((ts4_word)(a1 + 7));
    vv7 = __lvsl((void *)(a1), 0);
    vv8 = __vspltw(vv5, 3);
    vv9 = __vperm(vv2, vv6, vv7);
    vv10 = __vnmsubfp(vv3, vv4, vv8);
    vv11 = __vmaddfp(vv4, vv10, vv4);
    vv12 = __vnmsubfp(vv3, vv11, vv8);
    vv13 = __vcmpeqfp(vv11, vv11);
    vv14 = __vmaddfp(vv11, vv12, vv11);
    vv15 = __vsel(vv4, vv14, vv13);
    vv16 = __vmulfp(vv9, vv15);
    vv17 = __vspltw(vv16, 0);
    vv18 = __vspltw(vv16, 1);
    __stvewx(vv17, (void *)(a0), 0);
    __stvewx(vv18, (void *)(a0), 4);
    return;
}

/* Loader_DLL.xex 0x83122FF0: fn  */
void ts4l_fn_83122FF0(ts4_word a0)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;

    vv1 = __vspltisw(0);
    vv2 = __lvsr((void *)(a0), 0);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __vpermwi(vv3, 171);
    vv5 = __vperm(vv4, vv4, vv2);
    __stvewx(vv5, (void *)(a0), 0);
    __stvewx(vv5, (void *)(a0), 4);
    __stvewx(vv5, (void *)(a0), 8);
    __stvewx(vv5, (void *)(a0), 12);
    return;
}

/* Loader_DLL.xex 0x83163938: fn  */
__vector4 ts4l_fn_83163938(__vector4 vp1)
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

    vv1 = __vspltisw(0);
    vv2 = __vspltisw(1);
    vv3 = __vsldoi(vv1, vp1, 8);
    vv4 = __vcfsx(vv2, 1);
    vv5 = __vmsum4fp(vv3, vv3);
    vv6 = __vrsqrtefp(vv5);
    vv7 = __vmulfp(vv5, vv4);
    vv8 = __vcmpeqfp(vv5, vv1);
    vv9 = __vmulfp(vv6, vv6);
    vv10 = __vnmsubfp(vv7, vv9, vv4);
    vv11 = __vmaddfp(vv6, vv10, vv6);
    vv12 = __vmulfp(vp1, vv11);
    vv13 = __vsel(vv12, vv5, vv8);
    return vv13;
}

/* Loader_DLL.xex 0x83163978: fn  */
__vector4 ts4l_fn_83163978(__vector4 vp1)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;

    vv1 = __vspltisw(-1);
    vv2 = __vspltw(vp1, 0);
    vv3 = __vslw(vv1, vv1);
    vv4 = __vxor(vp1, vv3);
    vv5 = __vrlimi(vv2, vv4, 8, 1);
    return vv5;
}

/* Loader_DLL.xex 0x8341C078: fn  */
void ts4l_fn_8341C078(ts4_word a0, ts4_word a1, ts4_word a2)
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

    vv1 = *(__vector4 *)((ts4_word)(a1));
    vv2 = *(__vector4 *)((ts4_word)(a2));
    vv3 = __lvsl((void *)(a1), 0);
    vv4 = __lvsl((void *)(a2), 0);
    vv5 = *(__vector4 *)((ts4_word)(a1 + 11));
    vv6 = *(__vector4 *)((ts4_word)(a2 + 11));
    vv7 = __vperm(vv1, vv5, vv3);
    vv8 = __vperm(vv2, vv6, vv4);
    vv9 = __vpermwi(vv7, 99);
    vv10 = __vpermwi(vv8, 135);
    vv11 = __vpermwi(vv8, 99);
    vv12 = __vpermwi(vv7, 135);
    vv13 = __vmulfp(vv9, vv10);
    vv14 = __vnmsubfp(vv12, vv11, vv13);
    vv15 = __vspltw(vv14, 0);
    vv16 = __vspltw(vv14, 1);
    vv17 = __vspltw(vv14, 2);
    __stvewx(vv15, (void *)(a0), 0);
    __stvewx(vv16, (void *)(a0), 4);
    __stvewx(vv17, (void *)(a0), 8);
    return;
}

/* Loader_DLL.xex 0x8346E100: loop_addr lbl_8307E200 */
#include "../xbox360/normalize_vector_block.h"
NORMALIZE_VECTOR_BLOCK(fn_8346E100, lbl_8307E200)
