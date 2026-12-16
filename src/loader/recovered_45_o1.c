/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8313CF80();

/* Loader_DLL.xex 0x83101DD8: if_get u32@0x0, u32@0x84, u32@0x84 */
ts4_word fn_83101DD8(ts4_word a0, ts4_word a1, ts4_word a2)
{
    float t2;
    float t3;
    float t4;

    (void)a0;
    if ((ts4_word)a1 != 0 && (int)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0)) == 7) {
        t2 = *(volatile float *)((char *)(ts4_word)(a2) + 4);
        t3 = *(volatile float *)((char *)(ts4_word)(a2) + 8);
        t4 = *(volatile float *)((char *)(ts4_word)(a2) + 12);
        *(volatile float *)((char *)(ts4_word)(a1) + 40) = t2;
        *(volatile float *)((char *)(ts4_word)(a1) + 44) = t3;
        *(volatile float *)((char *)(ts4_word)(a1) + 48) = t4;
        *(volatile ts4_word *)((char *)(ts4_word)(a1) + 132) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 132)) | 2);
        return 0;
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x83101E28: if_get u32@0x0, u32@0x84, u32@0x84 */
ts4_word fn_83101E28(ts4_word a0, ts4_word a1, ts4_word a2)
{
    float t2;
    float t3;
    float t4;

    (void)a0;
    if ((ts4_word)a1 != 0 && (int)(*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0)) == 7) {
        t2 = *(volatile float *)((char *)(ts4_word)(a2) + 4);
        t3 = *(volatile float *)((char *)(ts4_word)(a2) + 8);
        t4 = *(volatile float *)((char *)(ts4_word)(a2) + 12);
        *(volatile float *)((char *)(ts4_word)(a1) + 52) = t2;
        *(volatile float *)((char *)(ts4_word)(a1) + 56) = t3;
        *(volatile float *)((char *)(ts4_word)(a1) + 60) = t4;
        *(volatile ts4_word *)((char *)(ts4_word)(a1) + 132) = (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 132)) | 2);
        return 0;
    }
    return ((2147942400) | 87);
}

/* Loader_DLL.xex 0x831444C0: if_get u16@0x0, u32@0xc, u32@0x8, fn_8313CF80, u32@0x8 */
ts4_word fn_831444C0(ts4_word a0, ts4_word a1)
{
    unsigned short t1;
    ts4_word t4;
    float t5;
    float t6;
    float t7;
    ts4_word t2;

    t1 = *(unsigned short *)((char *)(ts4_word)(a0) + 0);
    if ((int)(t1 & 0x8) != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        t5 = *(volatile float *)((char *)(ts4_word)(t4) + 4);
        t6 = *(volatile float *)((char *)(ts4_word)(t4) + 8);
        t7 = *(volatile float *)((char *)(ts4_word)(t4) + 12);
        *(volatile float *)((char *)(ts4_word)(a1) + 0) = t5;
        *(volatile float *)((char *)(ts4_word)(a1) + 4) = t6;
        *(volatile float *)((char *)(ts4_word)(a1) + 8) = t7;
        return a0;
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
    return fn_8313CF80((ts4_word)(t2 + 12), (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)a1, (ts4_word)12);
}
