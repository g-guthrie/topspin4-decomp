/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_830B08B8();

/* Loader_DLL.xex 0x830CD688: if_call_seq u64@0x20, u32@0x28c8, u32@0x28c4, fn_830B08B8, u64@0x0, u64@0x8 */
ts4_word fn_830CD688(int a0, ts4_word a1)
{
    ts4_word p5;
    ts4_word t3;
    ts4_word h1;
    ts4_word t2;
    ts4_u64 t6;
    ts4_u64 t7;
    ts4_u64 t8;
    ts4_u64 t9;
    ts4_u64 t10;

    p5 = (ts4_word)a0;
    h1 = (ts4_word)((char *)(ts4_word)(a1) + 32);
    if ((ts4_u64)((ts4_u64)7 << 46) != (ts4_u64)(((ts4_u64)7 << 46) & (*(volatile ts4_u64 *)h1))) {
        t2 = *(volatile ts4_word *)(10440 + (char *)(ts4_word)(a0));
        t3 = *(volatile ts4_word *)(10436 + (char *)(ts4_word)(a0));
        p5 = (ts4_word)(fn_830B08B8((ts4_word)a0, (ts4_word)((int)(t3 << 17) >> 17), (ts4_word)((int)(t3 << 1) >> 17), (ts4_word)((int)(t2 << 17) >> 17), (ts4_word)((int)(t2 << 1) >> 17)));
    }
    t6 = *(volatile ts4_u64 *)((char *)(ts4_word)(a1) + 0);
    t7 = *(volatile ts4_u64 *)(8 + (char *)(ts4_word)(a1));
    t8 = *(ts4_u64 *)(16 + (char *)(ts4_word)(a1));
    t9 = *(ts4_u64 *)((char *)(ts4_word)(a1) + 24);
    t10 = *(volatile ts4_u64 *)h1;
    *(volatile ts4_u64 *)(0 + (char *)(ts4_word)(a0)) = (ts4_u64)(~(t6 | t6));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 8) = (ts4_u64)(~(t7 | t7));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 16) = (ts4_u64)(~(t8 | t8));
    *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 24) = (ts4_u64)(~(t9 | t9));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 32) = (ts4_u64)(~(t10 | t10));
    return p5;
}
