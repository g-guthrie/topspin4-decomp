/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_885E1DA8();
#ifndef _MSC_VER
#define memcpy ts4_host_memcpy
#endif
void *memcpy(void *, const void *, unsigned int);
ts4_word ts4_if_call_seq_ExAllocatePoolTypeWithTag_885851E0();

/* Swing_DLL.xex 0x885853E0: if_call_seq ts4_if_call_seq_ExAllocatePoolTypeWithTag_885851E0, u8@0x34, u16@0x36, u8@0x34, u16@0x36, memcpy */
ts4_word fn_885853E0(int a0, ts4_word a1)
{
    signed char t217;
    ts4_word h1;
    unsigned char t117;
    ts4_word t1;
    ts4_word t2;
    short t3;
    signed char t5;
    ts4_word t8;
    ts4_word t9;
    int t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;
    ts4_word t17;
    ts4_word t15;
    ts4_word t16;

    t1 = ts4_if_call_seq_ExAllocatePoolTypeWithTag_885851E0((ts4_word)a1);
    h1 = (ts4_word)(53 + (char *)(ts4_word)(t1));
    if (t1) {
        t2 = *(volatile unsigned char *)((char *)(ts4_word)(a0) + 52);
        t3 = *(volatile unsigned short *)((char *)(ts4_word)(a0) + 54);
        *(volatile unsigned char *)((char *)(ts4_word)(t1) + 52) = (unsigned char)t2;
        *(volatile unsigned short *)((char *)(ts4_word)(t1) + 54) = (unsigned short)t3;
        memcpy((void *)(t1 + 80), (const void *)(ts4_word)(a0 + 80), t2);
        t5 = *(volatile unsigned char *)(53 + (char *)(ts4_word)(a0));
        if ((int)(t5 & 0x2) != 0) {
            t217 = (*(volatile unsigned char *)h1);
            t117 = t217;
            *(volatile unsigned char *)h1 = (unsigned char)(t117 | 2);
        }
        t8 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 32);
        t9 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20);
        t10 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
        t11 = *(volatile ts4_word *)(28 + (char *)(ts4_word)(a0));
        t12 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 64);
        t13 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68);
        t14 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 36);
        t15 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 40);
        t16 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 44);
        t17 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 48);
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 32) = (ts4_word)t8;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 20) = (ts4_word)t9;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 24) = (ts4_word)t10;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 28) = (ts4_word)t11;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 64) = (ts4_word)t12;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 68) = (ts4_word)t13;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 36) = (ts4_word)t14;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 40) = (ts4_word)t15;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 44) = (ts4_word)t16;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 48) = (ts4_word)t17;
        *(volatile ts4_word *)((char *)(ts4_word)(t1) + 12) = (ts4_word)a0;
        *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)t1;
    }
    return t1;
}

/* Swing_DLL.xex 0x885DD1F8: if_call_seq u32@0x8, u32@0x10, fn_885E1DA8, u32@0x8, u8@0x28, u32@0x14 */
ts4_word fn_885DD1F8(int a0, int a1)
{
    ts4_word t815;
    ts4_word h6;
    ts4_word h5;
    ts4_word t715;
    ts4_word h4;
    ts4_word h3;
    ts4_word h2;
    ts4_word t315;
    int t415;
    ts4_word t215;
    ts4_word t115;
    ts4_word p9;
    ts4_word h1;
    ts4_word t2;
    int p14;
    int t5;
    ts4_word t7;
    unsigned char t6;
    int t13;
    int t15;

    t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16);
    h4 = (ts4_word)(0xfffffffc & (3 + a1));
    h6 = (ts4_word)((char *)(ts4_word)(a0) + 8);
    if ((ts4_word)((*(ts4_word *)h6) + h4) > (ts4_word)t2) {
        fn_885E1DA8((ts4_word)a0, (ts4_word)h4);
    }
    t5 = *(volatile ts4_word *)h6;
    t6 = *(volatile unsigned char *)((char *)(ts4_word)(a0) + 40);
    h1 = (ts4_word)((char *)(ts4_word)(a0) + 20);
    *(volatile ts4_word *)h1 = (ts4_word)t5;
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 36);
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 28);
    h5 = (ts4_word)(12 + (char *)(ts4_word)(a0));
    if (t6) {
        t7 = *(volatile ts4_word *)h5;
        if ((ts4_word)t5 < (ts4_word)t7) {
            t415 = (*(volatile ts4_word *)h3);
            t315 = t415;
            t215 = t315;
            *(volatile ts4_word *)h3 = (ts4_word)(t215 + 1);
            if ((ts4_word)(h4 + t5) < (ts4_word)t7) {
                p9 = (ts4_word)h4;
            } else {
                p9 = (ts4_word)(t7 - t5);
            }
            t815 = (*(volatile ts4_word *)h2);
            t715 = t815;
            t115 = ((t715));
            *(volatile ts4_word *)h2 = (ts4_word)(t115 + p9);
        }
    }
    t13 = *(volatile ts4_word *)h5;
    p14 = (ts4_word)(t5 + h4);
    *(volatile ts4_word *)(8 + (char *)(ts4_word)(a0)) = (ts4_word)(t5 + h4);
    if ((ts4_word)t13 >= (ts4_word)(t5 + h4)) {
        p14 = (ts4_word)t13;
    }
    t15 = *(ts4_word *)h1;
    *(volatile ts4_word *)h5 = (ts4_word)p14;
    return t15;
}
