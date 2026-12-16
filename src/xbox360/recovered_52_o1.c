/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_883E2880();

/* Swing_DLL.xex 0x883F7310: call_seq u32@0x4, u32@0x10, fn_883E2880 */
ts4_word fn_883F7310(ts4_word a0)
{
    float t207;
    ts4_word loc50[6];
    float t107;
    ts4_word t1;
    float t3;
    ts4_word t2;
    float t5;
    float t7;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
    t3 = *(volatile float *)((char *)(ts4_word)(t1) + 176);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    t107 = (*(volatile float *)(96 + (char *)(ts4_word)(t2)));
    *(float *)((char *)loc50 + 0) = (t3 + t107);
    t5 = *(float *)((char *)(ts4_word)(t1) + 180);
    *(volatile float *)((char *)loc50 + 4) = ((*(volatile float *)((char *)(ts4_word)(t2) + 100)) + t5);
    t7 = *(float *)((char *)(ts4_word)(t2) + 104);
    t207 = (*(volatile float *)((char *)(ts4_word)(t1) + 184));
    *(float *)(8 + (char *)loc50) = (t7 + t207);
    return (fn_883E2880((ts4_word)t2, (ts4_word)(ts4_word)&loc50[0], (ts4_word)(t1 + 188), (ts4_word)(t1 + 200)));
}
