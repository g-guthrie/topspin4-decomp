/* Loader packed component and range operations. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_83084840[];

/* Loader_DLL.xex 0x830B14B8: get lbl_83084840 */
ts4_word fn_830B14B8(ts4_word a0)
{
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;

    t1 = *(float *)((char *)(ts4_word)(a0) + 10468);
    t2 = *(float *)((char *)(ts4_word)(a0) + 10472);
    t4 = *(float *)((char *)(ts4_word)(a0) + 10476);
    t3 = *(float *)((char *)(ts4_word)(a0) + 10464);
    t6 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 372);
    t5 = *(float *)((char *)(ts4_word)((ts4_word)lbl_83084840) + 36);
    return ((((unsigned int)((((unsigned int)((((unsigned int)(ts4_word)(((t4 * t6) + t5)) << 8) & 0xffffff00) | ((ts4_word)(((t3 * t6) + t5)) & 0xff)) << 8) & 0xffffff00) | ((ts4_word)(((t1 * t6) + t5)) & 0xff)) << 8) & 0xffffff00) | ((ts4_word)(((t2 * t6) + t5)) & 0xff));
}
