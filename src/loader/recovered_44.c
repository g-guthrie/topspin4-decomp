/* Recovered loop and conditional paths. Offsets are in bytes. */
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
ts4_word fn_833E3A30();

/* Loader_DLL.xex 0x831B1CF8: call_seq fn_833E3A30 */
ts4_word fn_831B1CF8(int a0)
{
    ts4_word t1;
    float t2;

    t1 = fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)(131072));
    t2 = *(float *)lbl_830009F8;
    *(float *)(a0 + (char *)(ts4_word)(((131072) | 24))) = t2;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + (131072)) = (ts4_word)0;
    *(volatile float *)((char *)(ts4_word)(a0) + ((131072) | 28)) = t2;
    return t1;
}

/* Loader_DLL.xex 0x832307A8: fn  */
void fn_832307A8(ts4_word a0, ts4_word a1)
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

    vv1 = __vspltisw(0);
    vv2 = __lvlx((void *)(a1), 0);
    vv3 = __vupkd3d(vv1, 1);
    vv4 = __lvrx((void *)(a1), 16);
    vv5 = __lvrx((void *)(a1), 32);
    vv6 = __vor(vv2, vv4);
    vv7 = __lvlx((void *)(a1), 16);
    vv8 = __lvlx((void *)(a1), 32);
    vv9 = __vor(vv7, vv5);
    vv10 = __vrlimi(vv8, vv3, 4, 1);
    vv11 = __vpermwi(vv3, 171);
    vv12 = __vsldoi(vv6, vv9, 12);
    vv13 = __vsldoi(vv9, vv10, 8);
    vv14 = __vrlimi(vv6, vv3, 1, 3);
    vv15 = __vrlimi(vv12, vv3, 1, 3);
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv11;
    *(__vector4 *)((ts4_word)(a0)) = vv14;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv13;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv15;
    return;
}
