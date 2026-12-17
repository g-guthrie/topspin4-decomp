/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
double sqrt(double);
#ifdef _MSC_VER
#pragma intrinsic(sqrt)
#endif

ts4_word fn_83195E10();
ts4_word fn_833E3A30();

/* Loader_DLL.xex 0x831969B8: if_call_seq fn_83195E10, fn_833E3A30, u32@0x28, u32@0x75ac, u32@0x75b0, u32@0x75b8 */
ts4_word fn_831969B8(ts4_word a0)
{
    int t1;
    float t3;

    t1 = fn_83195E10((ts4_word)a0);
    if ((int)t1 >= 0) {
        fn_833E3A30((ts4_word)a0, (ts4_word)0, (ts4_word)((65536) | 2920));
        t3 = (1.0f);
        *(float *)((char *)(ts4_word)(a0) + 30180) = t3;
        *(float *)((char *)(ts4_word)(a0) + 30196) = t3;
        *(float *)((char *)(ts4_word)(a0) + 30228) = ((9.999999974752427e-07f));
        *(float *)((char *)(ts4_word)(a0) + 30236) = t3;
        *(float *)((char *)(ts4_word)(a0) + 30240) = t3;
        *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 30124) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 30128) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 30136) = (ts4_word)1;
        *(unsigned char *)((char *)(ts4_word)(a0) + 30144) = (unsigned char)15;
        *(ts4_word *)((char *)(ts4_word)(a0) + 30572) = (ts4_word)((2147418112) | 65535);
        *(unsigned short *)((char *)(ts4_word)(a0) + ((65536) | 2256)) = (unsigned short)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + ((65536) | 2500)) = (ts4_word)1;
        *(ts4_word *)((char *)(ts4_word)(a0) + 30668) = (ts4_word)0;
    }
    return t1;
}

/* Loader_DLL.xex 0x831DBC00: if_get  */
float fn_831DBC00(float f1, float f2, int a2, float f3, int a4)
{
    float t1;
    float t2;

    t1 = (0.0f);
    if (f2 == t1) {
        return ((3.4028234663852886e+38f));
    }
    if ((int)a2 == 0 && (int)a4 != 0) {
        t2 = (1.1699999570846558f);
        if (f3 > t2) {
            return ((((float)sqrt((double)((float)sqrt((double)((float)sqrt((double)f1)))))) * f1) / (f2 * ((3.0f))));
        }
        return ((((float)sqrt((double)((float)sqrt((double)f1)))) * f1) / (f2 * ((2.0f))));
    }
    return (f1 / f2);
}

/* Loader_DLL.xex 0x83293880: if_get u32@0x3c04, u32@0x120, u32@0xd54, u32@0xd58, u32@0xd68, u32@0xd5c */
void fn_83293880(int a0)
{
    ts4_word h4;
    ts4_word h3;
    int t1;
    ts4_word h2;
    ts4_word h1;

    (void)h4;
    (void)h3;
    (void)h2;
    (void)h1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 288) = (ts4_word)0;
    *(ts4_word *)(3412 + (char *)(ts4_word)(a0)) = (ts4_word)-3;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 15364);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 3436);
    *(ts4_word *)((char *)(ts4_word)(a0) + 3416) = (ts4_word)0;
    *(volatile ts4_word *)(3432 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    h2 = (ts4_word)(3420 + (char *)(ts4_word)(a0));
    h3 = (ts4_word)(22136 + (char *)(ts4_word)(a0));
    h4 = (ts4_word)(14852 + (char *)(ts4_word)(a0));
    if (t1) {
        *(ts4_word *)h4 = (ts4_word)0;
        *(ts4_word *)h2 = (ts4_word)0;
        *(volatile ts4_word *)h1 = (ts4_word)0;
        *(ts4_word *)h3 = (ts4_word)0;
        return;
    }
    *(volatile ts4_word *)h2 = (ts4_word)0;
    *(volatile ts4_word *)h1 = (ts4_word)0;
    *(ts4_word *)h4 = (ts4_word)1;
    *(volatile ts4_word *)h3 = (ts4_word)0;
    return;
}
