/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;


/* Loader_DLL.xex 0x831B0E08: get u32@0x0 */
void fn_831B0E08(ts4_word a0, float f1)
{
    float t200;
    ts4_word locm10[1];
    float t100;

    t200 = ((0.009999999776482582f));
    t100 = t200;
    *(volatile float *)(0 + (char *)locm10) = ((t100) * f1);
    *(ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(locm10[0]);
    return;
}
