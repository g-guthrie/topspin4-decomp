/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_880395D0[];

/* Swing_DLL.xex 0x883E1358: set u32@0x8, u32@0xc, u32@0x4, u32@0x0, u16@0x34, u16@0x36 */
void fn_883E1358(ts4_word a0)
{
    float t1;
    float t2;

    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    t1 = (1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    t2 = (0.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 16) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)60;
    *(float *)((char *)(ts4_word)(a0) + 20) = t2;
    *(unsigned short *)((char *)(ts4_word)(a0) + 52) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 24) = t2;
    *(unsigned short *)((char *)(ts4_word)(a0) + 54) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 28) = t2;
    *(unsigned short *)((char *)(ts4_word)(a0) + 56) = (unsigned short)0;
    *(float *)((char *)(ts4_word)(a0) + 32) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 60) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 36) = t2;
    *(float *)((char *)(ts4_word)(a0) + 40) = t2;
    *(float *)((char *)(ts4_word)(a0) + 44) = t2;
    *(float *)((char *)(ts4_word)(a0) + 48) = t2;
    return;
}

/* Swing_DLL.xex 0x883E2AC8: get u32@0x8, u32@0xc, u32@0x10, u32@0x34, u32@0x38 */
ts4_word fn_883E2AC8(ts4_word a0)
{
    float t1;
    float t2;
    float t3;

    t1 = (0.0f);
    t2 = (1.0f);
    t3 = (-1.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 24) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 28) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)-1;
    *(float *)((char *)(ts4_word)(a0) + 32) = t1;
    *(float *)((char *)(ts4_word)(a0) + 36) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)34;
    *(float *)((char *)(ts4_word)(a0) + 40) = t3;
    *(float *)((char *)(ts4_word)(a0) + 44) = t1;
    *(float *)((char *)(ts4_word)(a0) + 48) = t1;
    return 0;
}

/* Swing_DLL.xex 0x883E2FB0: get lbl_880395D0, u32@0x0, u32@0x8, u32@0xc, u32@0x10, u32@0x34 */
void fn_883E2FB0(ts4_word a0)
{
    float t1;
    float t2;
    float t3;

    t1 = (0.0f);
    t2 = (1.0f);
    t3 = (-1.0f);
    *(float *)((char *)(ts4_word)(a0) + 20) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_880395D0;
    *(float *)((char *)(ts4_word)(a0) + 24) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 28) = t2;
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 32) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 36) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 52) = (ts4_word)-1;
    *(float *)((char *)(ts4_word)(a0) + 40) = t3;
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)34;
    *(float *)((char *)(ts4_word)(a0) + 44) = t1;
    *(float *)((char *)(ts4_word)(a0) + 48) = t1;
    return;
}
