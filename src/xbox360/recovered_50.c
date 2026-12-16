/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88081E74[];
extern char lbl_8808CDAC[];
extern char lbl_88CACF08[];
ts4_word KeTlsGetValue();
ts4_word fn_8841A510();

/* Swing_DLL.xex 0x88448290: addr lbl_88081E74, u16@0x6, u32@0x0, u32@0x44, u32@0x48, u32@0x4c */
void fn_88448290(ts4_word a0)
{
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(volatile ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_88081E74;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
    *(volatile ts4_word *)(72 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)(76 + (char *)(ts4_word)(a0)) = (ts4_word)(2147483648);
    return;
}

/* Swing_DLL.xex 0x884DB768: call_seq lbl_8808CDAC, u16@0x6, u32@0x0, u32@0x8, u32@0xc, u32@0x10 */
ts4_word fn_884DB768(ts4_word a0)
{
    int t2;
    ts4_word t3;

    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(volatile ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_8808CDAC;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    *(ts4_word *)(12 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(2147483648);
    t2 = KeTlsGetValue((ts4_word)(*(volatile ts4_word *)lbl_88CACF08));
    t3 = fn_8841A510((ts4_word)t2, (ts4_word)1, (ts4_word)23);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)t3;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)1;
    *(volatile unsigned char *)((char *)(ts4_word)(t3) + 0) = (unsigned char)0;
    return a0;
}

/* Swing_DLL.xex 0x885EE1D0: if_get u32@0x4, u32@0x4, u32@0x4, u32@0x8, u32@0x8, u32@0x8 */
void fn_885EE1D0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7, float f9, float f10, double f11, float f13)
{
    ts4_word h2;
    ts4_word h1;
    int t1;
    ts4_word t2;
    ts4_word t3;
    float t4;
    int t16;
    ts4_word t17;
    ts4_word t18;
    float t19;
    ts4_word t32;
    ts4_word t35;
    ts4_word t33;

    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)f9;
    (void)f10;
    (void)f11;
    (void)f13;
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    h1 = (ts4_word)((char *)(ts4_word)(a2) + 4);
    if ((int)t1 >= 0 && (int)t1 < 8) {
        t2 = *(ts4_word *)h1;
        t3 = *(ts4_word *)((char *)(ts4_word)(a3) + 4);
        t4 = *(float *)((char *)(ts4_word)(a1) + 16);
        *(float *)((char *)(ts4_word)((t1 << 2)) + a0) = ((((float)((double)((ts4_s64)(ts4_word)(t3 - t2)))) * t4) + (*(float *)((char *)(ts4_word)((t1 << 2)) + a0)));
        *(unsigned short *)((char *)(ts4_word)(((t1 + 16) << 1)) + a0) = (unsigned short)((*(unsigned short *)((char *)(ts4_word)(((t1 + 16) << 1)) + a0)) + 1);
    }
    t16 = *(ts4_word *)((char *)(ts4_word)(a1) + 8);
    h2 = (ts4_word)((char *)(ts4_word)(a2) + 8);
    if ((int)t16 >= 0 && (int)t16 < 8) {
        t17 = *(ts4_word *)((char *)(ts4_word)(a3) + 8);
        t18 = *(ts4_word *)h2;
        t19 = *(float *)((char *)(ts4_word)(a1) + 20);
        *(float *)(a0 + (char *)(ts4_word)((t16 << 2))) = ((((float)((double)((ts4_s64)(ts4_word)(t17 - t18)))) * t19) + (*(float *)((char *)(ts4_word)((t16 << 2)) + a0)));
        *(unsigned short *)((char *)(ts4_word)(((t16 + 16) << 1)) + a0) = (unsigned short)((*(unsigned short *)((char *)(ts4_word)(((t16 + 16) << 1)) + a0)) + 1);
    }
    t32 = *(ts4_word *)((char *)(ts4_word)(a1) + 12);
    if ((ts4_word)t32 == 0) {
        t35 = *(ts4_word *)h1;
        *(double *)((char *)(ts4_word)(a0) + 64) = ((*(float *)((char *)(ts4_word)(a1) + 16)) * ((double)((ts4_s64)t35)));
        return;
    }
    if ((ts4_word)t32 != 1) {
        return;
    }
    t33 = *(ts4_word *)h2;
    *(double *)((char *)(ts4_word)(a0) + 64) = ((*(float *)((char *)(ts4_word)(a1) + 20)) * ((double)((ts4_s64)t33)));
    return;
}

/* Swing_DLL.xex 0x88936A90: if_get u32@0x0, u32@0x8, u32@0xc, vcall, u32@0x8, u8@0x0 */
ts4_word fn_88936A90(ts4_word a0, ts4_word a1)
{
    ts4_word h1;
    ts4_word t207;
    unsigned char t107;
    ts4_word t1;
    ts4_word t2;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 8);
    t2 = *(ts4_word *)h1;
    t207 = (*(ts4_word *)((char *)(ts4_word)(t1) + 12));
    t107 = (*(unsigned char *)((((ts4_word (*)(ts4_word))(t207))((ts4_word)a0)) + (char *)(ts4_word)(((t2) >> 3))));
    *(unsigned char *)((char *)(ts4_word)(a1) + 0) = (unsigned char)((t107 >> ((*(volatile ts4_word *)(8 + (char *)(ts4_word)(a0))) & 0x7)) & 0x1);
    t7 = *(ts4_word *)h1;
    if ((int)(t7 + 1) >= 0) {
        *(ts4_word *)h1 = (ts4_word)(t7 + 1);
    }
    return a0;
}
