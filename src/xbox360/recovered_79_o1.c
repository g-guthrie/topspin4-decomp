/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88038D84[];
extern char lbl_88091F04[];
extern char lbl_88091F18[];
extern char lbl_88091F2C[];
extern char lbl_88C326F8[];
extern char lbl_88D2F130[];
ts4_word fn_8857ACB8();
ts4_word fn_88593B18();
#ifndef _MSC_VER
#define memset ts4_host_memset
#endif
void *memset(void *, int, unsigned int);
ts4_word ts4_memset();
void ts4_set_u32_off0_884BE210();
void ts4_set_u32_off4_88597EC0();

/* Swing_DLL.xex 0x882C00A0: if_get u32@0x4 */
void fn_882C00A0(ts4_word a0)
{
    float pf4;
    int t1;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    float t10;
    float t11;
    float t12;
    float t13;
    float t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)t1 == (int)((438304768) | 339)) {
        pf4 = ((15.0f));
    } else {
        pf4 = ((255.0f));
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 48);
    t6 = *(float *)((char *)(ts4_word)(a0) + 40);
    *(float *)((char *)(ts4_word)(a0) + 128) = pf4;
    t7 = *(float *)((char *)(ts4_word)(a0) + 36);
    t8 = *(float *)((char *)(ts4_word)(a0) + 44);
    t9 = (0.5f);
    t10 = (63.0f);
    t11 = (1.0f);
    t12 = (31.0f);
    *(float *)((char *)(ts4_word)(a0) + 132) = (t11 / pf4);
    t13 = (0.032258063554763794f);
    t14 = (0.01587301678955555f);
    *(float *)((char *)(ts4_word)(a0) + 36) = (((float)((double)((ts4_s64)(int)(int)(((t7 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 40) = (((float)((double)((ts4_s64)(int)(int)(((t6 * t10) + t9))))) * t14);
    *(float *)((char *)(ts4_word)(a0) + 44) = (((float)((double)((ts4_s64)(int)(int)(((t8 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 48) = (((float)((double)((ts4_s64)(int)(int)(((t5 * pf4) + t9))))) * (t11 / pf4));
    return;
}

/* Swing_DLL.xex 0x882DBC48: if_get u32@0x4 */
void fn_882DBC48(ts4_word a0)
{
    float pf4;
    ts4_word t1;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    float t10;
    float t11;
    float t12;
    float t13;
    float t14;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)(t1 & 0xfffffe3f) == (int)((438304768) | 19)) {
        pf4 = ((15.0f));
    } else {
        pf4 = ((255.0f));
    }
    t5 = *(float *)((char *)(ts4_word)(a0) + 48);
    t6 = *(float *)((char *)(ts4_word)(a0) + 40);
    *(float *)((char *)(ts4_word)(a0) + 128) = pf4;
    t7 = *(float *)((char *)(ts4_word)(a0) + 36);
    t8 = *(float *)((char *)(ts4_word)(a0) + 44);
    t9 = (0.5f);
    t10 = (63.0f);
    t11 = (1.0f);
    t12 = (31.0f);
    *(float *)((char *)(ts4_word)(a0) + 132) = (t11 / pf4);
    t13 = (0.032258063554763794f);
    t14 = (0.01587301678955555f);
    *(float *)((char *)(ts4_word)(a0) + 36) = (((float)((double)((ts4_s64)(int)(int)(((t7 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 40) = (((float)((double)((ts4_s64)(int)(int)(((t6 * t10) + t9))))) * t14);
    *(float *)((char *)(ts4_word)(a0) + 44) = (((float)((double)((ts4_s64)(int)(int)(((t8 * t12) + t9))))) * t13);
    *(float *)((char *)(ts4_word)(a0) + 48) = (((float)((double)((ts4_s64)(int)(int)(((t5 * pf4) + t9))))) * (t11 / pf4));
    return;
}

/* Swing_DLL.xex 0x883C6B50: if_call_seq u32@0xa8, u32@0x0, u32@0xa8, u32@0x4, u32@0xa8, u32@0x8 */
ts4_word fn_883C6B50(ts4_word a0)
{
    ts4_word t1;
    int t7;
    ts4_word t23;
    float t30;
    float t31;
    float t32;
    float t34;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 168);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 4) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 8) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 12) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 16) = (ts4_word)0;
        t7 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 20);
        if ((int)t7 != 0) {
            ts4_memset((ts4_word)t7, (ts4_word)0, (ts4_word)16);
        }
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 24) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 28) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 32) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 40) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 36) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 44) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 48) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 52) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 56) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 60) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 168))) + 64) = (ts4_word)0;
    }
    t23 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
    if ((ts4_word)t23 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t23) + 0) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 172))) + 16) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 172))) + 20) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 172))) + 24) = (ts4_word)0;
        *(unsigned short *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 172))) + 28) = (unsigned short)0;
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 172))) + 32) = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    t30 = (1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)128;
    t31 = (0.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
    t32 = (10000.0f);
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 72) = (ts4_u64)0;
    *(float *)((char *)(ts4_word)(a0) + 48) = t30;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 80) = (ts4_u64)0;
    *(float *)((char *)(ts4_word)(a0) + 52) = t30;
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 88) = (ts4_u64)0;
    *(float *)((char *)(ts4_word)(a0) + 56) = t31;
    *(float *)((char *)(ts4_word)(a0) + 212) = t30;
    *(float *)((char *)(ts4_word)(a0) + 216) = t32;
    *(float *)((char *)(ts4_word)(a0) + 176) = t31;
    *(float *)((char *)(ts4_word)(a0) + 180) = t31;
    *(float *)((char *)(ts4_word)(a0) + 184) = t31;
    *(float *)((char *)(ts4_word)(a0) + 188) = t31;
    *(float *)((char *)(ts4_word)(a0) + 192) = t31;
    *(float *)((char *)(ts4_word)(a0) + 196) = t31;
    *(float *)((char *)(ts4_word)(a0) + 200) = t31;
    *(float *)((char *)(ts4_word)(a0) + 204) = t31;
    *(float *)((char *)(ts4_word)(a0) + 208) = t30;
    fn_8857ACB8((ts4_word)(a0 + 280), (ts4_word)(ts4_word)lbl_88038D84, (ts4_word)32);
    *(float *)((char *)(ts4_word)(a0) + 128) = t31;
    *(float *)((char *)(ts4_word)(a0) + 132) = t31;
    *(ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 256) = t30;
    *(unsigned short *)((char *)(ts4_word)(a0) + 100) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 260) = t30;
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)0;
    t34 = (360.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 248) = t34;
    *(ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 252) = t34;
    *(ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 140) = t31;
    *(ts4_word *)((char *)(ts4_word)(a0) + 124) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 144) = t31;
    *(ts4_word *)((char *)(ts4_word)(a0) + 136) = (ts4_word)10000;
    *(float *)((char *)(ts4_word)(a0) + 264) = t31;
    *(ts4_word *)((char *)(ts4_word)(a0) + 244) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 268) = t31;
    *(float *)((char *)(ts4_word)(a0) + 272) = t31;
    *(unsigned short *)((char *)(ts4_word)(a0) + 164) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 276) = t30;
    *(unsigned short *)((char *)(ts4_word)(a0) + 166) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 148) = t31;
    *(float *)((char *)(ts4_word)(a0) + 152) = t30;
    *(float *)((char *)(ts4_word)(a0) + 156) = t31;
    *(float *)((char *)(ts4_word)(a0) + 160) = t30;
    *(float *)((char *)(ts4_word)(a0) + 220) = t31;
    *(float *)((char *)(ts4_word)(a0) + 224) = t31;
    *(float *)((char *)(ts4_word)(a0) + 228) = t31;
    return 0;
}

/* Swing_DLL.xex 0x884BB330: call_seq ts4_set_u32_off0_884BE210, u32@0x18 */
ts4_word fn_884BB330(ts4_word a0)
{
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;

    ts4_set_u32_off0_884BE210((ts4_word)(a0 + 192));
    t2 = (0.5f);
    t3 = (3.0f);
    t4 = (5.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)24;
    t5 = (1.5f);
    t6 = (2.0f);
    *(float *)((char *)(ts4_word)(a0) + 8) = t2;
    *(float *)((char *)(ts4_word)(a0) + 4) = t3;
    *(float *)((char *)(ts4_word)(a0) + 0) = t4;
    *(float *)((char *)(ts4_word)(a0) + 12) = t5;
    *(float *)((char *)(ts4_word)(a0) + 16) = t6;
    *(float *)((char *)(ts4_word)(a0) + 20) = t6;
    return a0;
}

/* Swing_DLL.xex 0x885A6D58: call_seq lbl_88C326F8, ts4_set_u32_off4_88597EC0, lbl_88091F2C, lbl_88091F18, u32@0x0, lbl_88091F04 */
ts4_word fn_885A6D58(ts4_word a0)
{
    float t2;
    float t3;
    float t4;

    ts4_set_u32_off4_88597EC0((ts4_word)a0, (ts4_word)(ts4_word)lbl_88C326F8);
    t2 = (0.0009765625f);
    t3 = (0.0f);
    t4 = (1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88091F2C;
    *(float *)((char *)(ts4_word)(a0) + 88) = t3;
    *(float *)((char *)(ts4_word)(a0) + 92) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(ts4_word)lbl_88091F18;
    *(float *)((char *)(ts4_word)(a0) + 96) = t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)(ts4_word)lbl_88091F04;
    *(float *)((char *)(ts4_word)(a0) + 100) = t4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)0;
    fn_88593B18((ts4_word)(ts4_word)lbl_88D2F130);
    memset((void *)(ts4_word)(a0 + 40), 0, 40);
    return a0;
}
