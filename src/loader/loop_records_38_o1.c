/* Loader vector transform and record dispatch. Field offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
#include "../xbox360/ts4_vector.h"

ts4_word fn_83105558();
ts4_word fn_8313CF80();
ts4_word fn_83140650();

/* Loader_DLL.xex 0x830E54B8: normalize a plane and form a projection matrix. */
void fn_830E54B8(ts4_word a0, __vector4 vp1, __vector4 vp2)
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

    vv1 = __vmsum3fp(vp1, vp1);
    vv2 = __vspltisw(1);
    vv3 = __vspltisw(-1);
    vv4 = __vspltisw(0);
    vv5 = __vcfsx(vv2, 1);
    vv6 = __vslw(vv3, vv3);
    vv7 = __vrsqrtefp(vv1);
    vv8 = __vmulfp(vv1, vv5);
    vv9 = __vmulfp(vv7, vv7);
    vv10 = __vnmsubfp(vv8, vv9, vv5);
    vv11 = __vmaddfp(vv7, vv10, vv7);
    vv12 = __vmulfp(vp1, vv11);
    vv13 = __vmsum4fp(vv12, vp2);
    vv14 = __vxor(vv12, vv6);
    vv15 = __vspltw(vv14, 0);
    vv16 = __vspltw(vv14, 1);
    vv17 = __vspltw(vv14, 2);
    vv18 = __vspltw(vv14, 3);
    vv19 = __vrlimi(vv4, vv13, 8, 3);
    vv20 = __vrlimi(vv4, vv13, 4, 2);
    vv21 = __vrlimi(vv4, vv13, 2, 1);
    vv22 = __vrlimi(vv4, vv13, 1, 0);
    vv23 = __vmaddfp(vp2, vv15, vv19);
    vv24 = __vmaddfp(vp2, vv16, vv20);
    vv25 = __vmaddfp(vp2, vv17, vv21);
    vv26 = __vmaddfp(vp2, vv18, vv22);
    *(__vector4 *)((ts4_word)(a0)) = vv23;
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv24;
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv25;
    *(__vector4 *)((ts4_word)(a0 + 48)) = vv26;
    return;
}

/* Loader_DLL.xex 0x8313D908: if_call_seq u16@0x0, fn_83105558, u32@0x0, fn_8313CF80, u32@0x0, u32@0x0 */
ts4_word fn_8313D908(ts4_word a0, ts4_word a1, int a2, ts4_word a3, ts4_word a4)
{
    ts4_word t119;
    ts4_word h1;
    ts4_word p5;
    ts4_word p6;
    ts4_word p9;
    ts4_word p10;
    ts4_word p17;
    ts4_word p18;
    ts4_word p20;
    ts4_word p21;
    ts4_word p22;
    unsigned short t11;
    int t19;
    ts4_word t13;
    int t16;
    ts4_word t8;
    int t4;
    ts4_word t2;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 0);
    if ((int)a2 == 5) {
        t11 = *(unsigned short *)h1;
        if ((ts4_word)t11 == 0) {
            t19 = fn_83140650((ts4_word)a4, (ts4_word)0);
            p20 = (ts4_word)t19;
            if ((int)t19 >= 0) {
                *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)2;
                p20 = (ts4_word)0;
            }
            p21 = (ts4_word)p20;
        } else {
            t13 = *(ts4_word *)((char *)(ts4_word)(a3) + 0);
            if ((ts4_word)t11 <= (ts4_word)t13) {
                t16 = fn_83140650((ts4_word)a4, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((t11 << 2) + (*(ts4_word *)((char *)(ts4_word)(a3) + 8)))) + -4)));
                p17 = (ts4_word)t16;
                if ((int)t16 >= 0) {
                    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)2;
                    p17 = (ts4_word)0;
                }
                p18 = (ts4_word)p17;
            } else {
                p18 = (ts4_word)((2150629376) | 13);
            }
            p21 = (ts4_word)p18;
        }
        p22 = (ts4_word)p21;
    } else {
        if ((int)a2 == 7) {
            t8 = fn_8313CF80((ts4_word)(a3 + 12), (ts4_word)(*(ts4_word *)h1), (ts4_word)(a4 + 4), (ts4_word)12);
            if ((int)t8 == 0) {
                p9 = (ts4_word)((2150629376) | 13);
            } else {
                *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)7;
                *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)4;
                p9 = (ts4_word)0;
            }
            p10 = (ts4_word)p9;
        } else {
            if ((int)a2 == 8) {
                t119 = (*(ts4_word *)h1);
                t4 = fn_8313CF80((ts4_word)(a3 + 24), (ts4_word)t119, (ts4_word)(a4 + 4), (ts4_word)16);
                if ((int)t4 == 0) {
                    p5 = (ts4_word)((2150629376) | 13);
                } else {
                    *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)8;
                    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)4;
                    p5 = (ts4_word)0;
                }
                p6 = (ts4_word)p5;
            } else {
                t2 = fn_83105558((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a4);
                p6 = (ts4_word)t2;
            }
            p10 = (ts4_word)p6;
        }
        p22 = (ts4_word)p10;
    }
    return p22;
}
