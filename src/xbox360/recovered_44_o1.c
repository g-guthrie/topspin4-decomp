/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8828B8D0(ts4_word, float, float, float, float, float, float);
ts4_word fn_88995AB8();

/* Swing_DLL.xex 0x8828DF30: call_seq u32@0xc, u32@0x0, u32@0x4, u32@0x8, fn_8828B8D0 */
ts4_word fn_8828DF30(ts4_word a0, ts4_word a1)
{
    ts4_word t107;
    float t2;
    ts4_word t1;
    ts4_word t5;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 12);
    t2 = *(float *)(20 + (char *)(ts4_word)(a1));
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    t107 = (*(ts4_word *)((char *)(ts4_word)(a1) + 8));
    t7 = fn_8828B8D0((ts4_word)a0, ((float)((double)((ts4_s64)(*(ts4_word *)((char *)(ts4_word)(a1) + 0))))), ((float)((double)((ts4_s64)t5))), ((float)((double)((ts4_s64)t107))), ((float)((double)((ts4_s64)t1))), (*(float *)((char *)(ts4_word)(a1) + 16)), t2);
    return t7;
}

/* Swing_DLL.xex 0x883C6F70: if_get u32@0xa8, u32@0xac, u32@0xac, u32@0x0, u32@0xa8, u32@0x1c */
void fn_883C6F70(ts4_word a0, int a1, ts4_word a2)
{
    ts4_word p5;
    ts4_word p6;
    ts4_word p12;
    ts4_word t1;
    ts4_word t3;
    int t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 168);
    if ((ts4_word)t1 != 0) {
        p6 = (ts4_word)a0;
    } else {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t3 != 0) {
            p5 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 0));
        } else {
            p5 = (ts4_word)0;
        }
        p6 = (ts4_word)p5;
    }
    if ((int)a1 < 0) {
        return;
    }
    t10 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(p6) + 168))) + 28);
    if ((int)a1 >= (int)t10) {
        return;
    }
    if ((int)(a2 & 0xff) != 0) {
        p12 = (ts4_word)((1 << a1) | (*(ts4_word *)((char *)(ts4_word)(a0) + 104)));
    } else {
        p12 = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 104)) & ~(1 << a1));
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)p12;
    return;
}

/* Swing_DLL.xex 0x88995C78: call_seq u32@0x6c, fn_88995AB8 */
ts4_word fn_88995C78(int a0, ts4_u64 a1)
{
    ts4_word loc50[6];
    ts4_word t1;

    *(ts4_u64 *)((char *)loc50 + 16) = (ts4_u64)a1;
    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 108);
    loc50[0] = (ts4_word)((536870912) | 33);
    *(unsigned char *)((char *)loc50 + 8) = (unsigned char)2;
    return (fn_88995AB8((ts4_word)a0, (ts4_word)t1, (ts4_word)(ts4_word)&loc50[0]));
}
