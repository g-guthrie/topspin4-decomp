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

/* Swing_DLL.xex 0x883FEA58: set u32@0x14, u32@0x18, u32@0x10, u32@0x1c, u32@0x20, u32@0x24 */
ts4_word fn_883FEA58(ts4_word a0)
{
    float t1;

    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)0;
    t1 = (0.0f);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    *(float *)((char *)(ts4_word)(a0) + 8) = t1;
    *(float *)((char *)(ts4_word)(a0) + 12) = t1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)4;
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)-1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)-1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 48) = (ts4_word)0;
    *(unsigned short *)((char *)(ts4_word)(a0) + 52) = (unsigned short)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 56) = (ts4_word)0;
    return 0;
}
