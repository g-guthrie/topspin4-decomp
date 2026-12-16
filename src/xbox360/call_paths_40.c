/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;
#include "ts4_vector.h"

extern char lbl_88029390[];
extern char lbl_880874EC[];
extern char lbl_880F210C[];
extern char lbl_880F228C[];
extern char lbl_880F3360[];
extern char lbl_88C922E4[];
ts4_word fn_88260FF8();
ts4_word fn_882617B8();
ts4_word fn_8831E168();
ts4_word fn_8838B708();
ts4_word fn_8849F6D8();
ts4_word fn_885DAEE8();
ts4_word fn_889278B8();
#ifndef _MSC_VER
#define memcpy ts4_host_memcpy
#endif
void *memcpy(void *, const void *, unsigned int);
void ts4_addr_lbl_8808384C_88476C30();
void ts4_if_get_u32_off28_88476C68();
ts4_word ts4_memset();
ts4_word ts4_traced_t2_8848C888();
ts4_word ts4_traced_t3_8848D568();

/* Swing_DLL.xex 0x882346E8: call_seq lbl_880F228C, u32@0x0, u32@0x4, u32@0x4, lbl_880F210C, u32@0x8 */
ts4_word fn_882346E8(ts4_word a0, ts4_word a1)
{
    __vector4 vv5;
    __vector4 vv6;
    __vector4 vv11;
    __vector4 vv12;
    __vector4 vv14;
    __vector4 vv15;
    unsigned char t4;

    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880F228C;
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4));
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 8));
    *(unsigned char *)((char *)(ts4_word)(a0) + 12) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 12));
    t4 = *(unsigned char *)((char *)(ts4_word)(a1) + 13);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880F210C;
    *(unsigned char *)((char *)(ts4_word)(a0) + 13) = (unsigned char)t4;
    vv5 = *(__vector4 *)((ts4_word)(a1 + 16));
    *(__vector4 *)((ts4_word)(a0 + 16)) = vv5;
    vv6 = *(__vector4 *)((ts4_word)(a1 + 32));
    *(__vector4 *)((ts4_word)(a0 + 32)) = vv6;
    *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 48));
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 52));
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880F3360;
    memcpy((void *)(a0 + 64), (const void *)(a1 + 64), 96);
    *(ts4_word *)((char *)(ts4_word)(a0) + 160) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 160));
    vv11 = *(__vector4 *)((ts4_word)(a1 + 176));
    *(__vector4 *)((ts4_word)(a0 + 176)) = vv11;
    vv12 = *(__vector4 *)((ts4_word)(a1 + 192));
    *(__vector4 *)((ts4_word)(a0 + 192)) = vv12;
    *(ts4_word *)((char *)(ts4_word)(a0) + 208) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 208));
    vv14 = *(__vector4 *)((ts4_word)(a1 + 224));
    *(__vector4 *)((ts4_word)(a0 + 224)) = vv14;
    vv15 = *(__vector4 *)((ts4_word)(a1 + 240));
    *(__vector4 *)((ts4_word)(a0 + 240)) = vv15;
    *(float *)((char *)(ts4_word)(a0) + 256) = (*(float *)((char *)(ts4_word)(a1) + 256));
    *(float *)((char *)(ts4_word)(a0) + 260) = (*(float *)((char *)(ts4_word)(a1) + 260));
    *(ts4_word *)((char *)(ts4_word)(a0) + 264) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 264));
    *(ts4_word *)((char *)(ts4_word)(a0) + 268) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 268));
    *(ts4_word *)((char *)(ts4_word)(a0) + 272) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 272));
    *(ts4_word *)((char *)(ts4_word)(a0) + 276) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 276));
    *(unsigned char *)((char *)(ts4_word)(a0) + 280) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 280));
    *(ts4_word *)((char *)(ts4_word)(a0) + 284) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 284));
    return a0;
}

/* Swing_DLL.xex 0x88261890: call_seq u32@0x4, u32@0x4, u32@0x8, u32@0x8, u32@0xc, u32@0xc */
ts4_word fn_88261890(ts4_word a0, ts4_word a1)
{
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 4));
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 8));
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 12));
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 16));
    *(unsigned char *)((char *)(ts4_word)(a0) + 20) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 20));
    *(unsigned char *)((char *)(ts4_word)(a0) + 21) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 21));
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 24));
    *(unsigned char *)((char *)(ts4_word)(a0) + 28) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 28));
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 32));
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 36));
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 40));
    *(unsigned char *)((char *)(ts4_word)(a0) + 44) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 44));
    *(unsigned char *)((char *)(ts4_word)(a0) + 45) = (unsigned char)(*(unsigned char *)((char *)(ts4_word)(a1) + 45));
    *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 48));
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 52));
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 56));
    fn_88260FF8((ts4_word)(a0 + 60), (ts4_word)(a1 + 60));
    fn_882617B8((ts4_word)(a0 + 76), (ts4_word)(a1 + 76));
    *(ts4_word *)((char *)(ts4_word)(a0) + 92) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 92));
    *(ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 96));
    *(ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 100));
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 104));
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 108));
    *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 112));
    *(ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 116));
    *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 120));
    *(ts4_word *)((char *)(ts4_word)(a0) + 124) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 124));
    *(ts4_word *)((char *)(ts4_word)(a0) + 128) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 128));
    *(ts4_word *)((char *)(ts4_word)(a0) + 132) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 132));
    *(ts4_word *)((char *)(ts4_word)(a0) + 136) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 136));
    return a0;
}

/* Swing_DLL.xex 0x88333350: call_seq fn_8831E168, lbl_88029390, u32@0x158, u32@0x0, u32@0x15c, u32@0x14c */
ts4_word fn_88333350(ts4_word a0)
{
    fn_8831E168((ts4_word)a0);
    *(ts4_word *)((char *)(ts4_word)(a0) + 344) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88029390;
    *(ts4_word *)((char *)(ts4_word)(a0) + 348) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 332) = (ts4_word)0;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 320) = (ts4_u64)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 372) = (ts4_word)4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 364) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 368) = (ts4_word)-1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 380) = (ts4_word)2;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 336) = (ts4_u64)0;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 312) = (ts4_u64)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 400) = (ts4_word)0;
    ts4_memset((ts4_word)(a0 + 408), (ts4_word)0, (ts4_word)56);
    return a0;
}

/* Swing_DLL.xex 0x88381620: call_seq u32@0xc, u8@0x5a0, u32@0xc, u8@0x5a4, u32@0xc, ts4_memset */
ts4_word fn_88381620(ts4_word a0, ts4_word a1)
{
    ts4_word t5;
    ts4_word t7;

    *(unsigned char *)((char *)(ts4_word)((a0 + (*(ts4_word *)((char *)(ts4_word)(a1) + 12)))) + 1440) = (unsigned char)1;
    *(unsigned char *)((char *)(ts4_word)((a0 + (*(ts4_word *)((char *)(ts4_word)(a1) + 12)))) + 1444) = (unsigned char)0;
    ts4_memset((ts4_word)((((int)(*(ts4_word *)((char *)(ts4_word)(a1) + 12)) * 28) + a0) + 1324), (ts4_word)0, (ts4_word)28);
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 12);
    t7 = fn_885DAEE8((ts4_word)(*(ts4_word *)((char *)(ts4_word)((t5 << 2)) + (ts4_word)lbl_88C922E4)), (ts4_word)((((int)t5 * 28) + a0) + 1324));
    return (((t7 + -997) != 0) ? 72 : 0);
}

/* Swing_DLL.xex 0x8838BC40: if_call_seq u32@0x0, u32@0x8, u32@0x8, u64@0x0, u64@0x0, fn_8838B708 */
ts4_word fn_8838BC40(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    ts4_word loc50[6];
    ts4_word t1;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_word)t1 != 0) {
        loc50[1] = (ts4_word)a2;
        loc50[0] = (ts4_word)a1;
        *(unsigned char *)((char *)loc50 + 8) = (unsigned char)0;
        fn_8838B708((ts4_word)t1, *(ts4_args3 *)((char *)(ts4_word)(a3) + 0), *(ts4_args3 *)((char *)(ts4_word)(a4) + 0), (ts4_word)(ts4_word)&loc50[0]);
        return ((*(unsigned char *)((char *)loc50 + 8)) == 0);
    }
    return 1;
}

/* Swing_DLL.xex 0x8848ACF0: if_call_seq u32@0x4, u32@0x8, u32@0x8, ts4_traced_t3_8848D568, u32@0x4, u16@0x1f4 */
ts4_word fn_8848ACF0(float f1, ts4_word a1)
{
    ts4_word p13;
    ts4_word loc50[12];
    ts4_word t1;
    ts4_word t2;
    ts4_word t6;
    unsigned short t7;
    ts4_word t10;
    unsigned short t11;
    ts4_word t12;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    *(float *)((char *)loc50 + 24) = (*(float *)((char *)(ts4_word)(a1) + 12));
    *(float *)((char *)loc50 + 20) = f1;
    loc50[3] = (ts4_word)(a1 + 32);
    loc50[0] = (ts4_word)(t1 + 16);
    loc50[4] = (ts4_word)(a1 + 64);
    loc50[7] = (ts4_word)0;
    loc50[8] = (ts4_word)0;
    loc50[1] = (ts4_word)(t2 + 16);
    ts4_traced_t3_8848D568((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t1) + 8)), (ts4_word)(ts4_word)&loc50[0]);
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t7 = *(unsigned short *)((char *)(ts4_word)(t6) + 500);
    if ((ts4_word)t7 != 0) {
        ts4_traced_t2_8848C888((ts4_word)t6, (ts4_word)(ts4_word)&loc50[0]);
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t11 = *(unsigned short *)((char *)(ts4_word)(t10) + 500);
    p13 = (ts4_word)t10;
    if ((ts4_word)t11 != 0) {
        t12 = ts4_traced_t2_8848C888((ts4_word)t10, (ts4_word)(ts4_word)&loc50[0]);
        p13 = (ts4_word)t12;
    }
    return p13;
}

/* Swing_DLL.xex 0x8848BC48: call_seq lbl_880874EC, u16@0x6, u32@0x0, u32@0x8, fn_8849F6D8, ts4_addr_lbl_8808384C_88476C30 */
ts4_word fn_8848BC48(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    unsigned short t3;
    ts4_word t4;
    unsigned short t5;

    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880874EC;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    fn_8849F6D8((ts4_word)(a0 + 20), (ts4_word)(a0 + 68), (ts4_word)a2, (ts4_word)a3);
    ts4_addr_lbl_8808384C_88476C30((ts4_word)(a0 + 68), (ts4_word)1);
    *(ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)(a0 + 20);
    *(ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)a2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 92) = (ts4_word)a3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)a1;
    *(unsigned short *)((char *)(ts4_word)(a0) + 18) = (unsigned short)0;
    *(unsigned short *)((char *)(ts4_word)(a0) + 16) = (unsigned short)0;
    *(unsigned short *)((char *)(ts4_word)(a0) + 24) = (unsigned short)0;
    *(unsigned short *)((char *)(ts4_word)(a0) + 72) = (unsigned short)0;
    t3 = *(unsigned short *)((char *)(ts4_word)(a3) + 42);
    t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 116);
    t5 = *(unsigned short *)((char *)(ts4_word)(a2) + 42);
    ts4_if_get_u32_off28_88476C68((ts4_word)(a0 + 68), (ts4_word)(*(unsigned short *)((char *)(ts4_word)(((((signed char)(*(unsigned char *)((char *)(ts4_word)(((((t5 + ((unsigned int)t5 << 2)) << 1) + t3) + t4)) + 7088))) << 6) + t4)) + 7256)));
    return a0;
}

/* Swing_DLL.xex 0x88929308: call_seq u32@0x0, u32@0x0, u32@0x4, u32@0x4, u32@0x8, u32@0x8 */
ts4_word fn_88929308(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word loc50[4];
    ts4_word t1;
    ts4_word t4;
    ts4_word t5;
    ts4_word t8;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    *(unsigned char *)((char *)loc50 + 0) = (unsigned char)0;
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)t1;
    *(ts4_word *)((char *)(ts4_word)(a2) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    *(ts4_word *)((char *)(ts4_word)(a2) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8));
    t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a2) + 8) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a2) + 4) = (ts4_word)((983040) | 65535);
    *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)((983040) | 65535);
    t8 = fn_889278B8(*(ts4_args3 *)((char *)(ts4_word)(a0) + 0), (ts4_word)t5, (ts4_word)t4, (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)&loc50[0]);
    return t8;
}
