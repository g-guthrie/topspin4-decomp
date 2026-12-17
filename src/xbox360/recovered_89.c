/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
#include "ts4_vector.h"

/* Swing_DLL.xex 0x8864EAB8: fn  */
void fn_8864EAB8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv8;
    __vector4 vv7;
    __vector4 vv9;
    __vector4 vv10;
    __vector4 vv12;
    __vector4 vv13;
    __vector4 vv11;
    __vector4 vv16;
    __vector4 vv14;
    __vector4 vv15;
    __vector4 vv17;
    __vector4 vv20;
    __vector4 vv18;
    __vector4 vv19;
    __vector4 vv22;
    __vector4 vv23;
    __vector4 vv21;
    __vector4 vv24;
    __vector4 vv25;
    __vector4 vv26;
    __vector4 vv28;
    __vector4 vv27;
    __vector4 vv29;

    vv1 = __lvlx((void *)(a0), 0);
    vv2 = *(volatile __vector4 *)((ts4_word)(a1));
    vv4 = __lvrx((void *)(a0), 12);
    vv5 = *(volatile __vector4 *)((ts4_word)(48 + a1));
    vv3 = __vspltisw(0);
    vv7 = __vsldoi(vv4, vv4, 4);
    vv6 = __vupkd3d(vv3, 1);
    vv11 = __vor(vv1, vv7);
    vv10 = __vspltw(vv6, 3);
    vv8 = *(volatile __vector4 *)((ts4_word)(a1 + 32));
    vv9 = *(volatile __vector4 *)((ts4_word)(a1 + 16));
    vv12 = __vspltw(vv11, 2);
    vv13 = __vspltw(vv11, 1);
    vv15 = __vmaddfp(vv8, vv12, vv5);
    vv16 = __vmaddfp(vv13, vv9, vv15);
    vv14 = __vspltw(vv11, 0);
    vv17 = __vmaddfp(vv14, vv2, vv16);
    vv18 = __vspltw(vv17, 3);
    vv19 = __vrefp(vv18);
    vv20 = __vnmsubfp(vv18, vv19, vv10);
    vv21 = __vmaddfp(vv19, vv20, vv19);
    vv22 = __vnmsubfp(vv18, vv21, vv10);
    vv24 = __vmaddfp(vv21, vv22, vv21);
    vv23 = __vcmpeqfp(vv21, vv21);
    vv25 = __vsel(vv19, vv24, vv23);
    vv26 = __vmulfp(vv17, vv25);
    vv27 = __vspltw(vv26, 0);
    vv29 = __vspltw(vv26, 2);
    __stvewx(vv27, (void *)(a2), 0);
    vv28 = __vspltw(vv26, 1);
    __stvewx(vv28, (void *)(a2), 4);
    __stvewx(vv29, (void *)(a2), 8);
    return;
}
