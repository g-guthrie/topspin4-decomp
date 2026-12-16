/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
void __emit(unsigned int opcode);
extern long _InterlockedExchange(volatile long *value, long v);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedExchange, __emit)
#endif

extern char lbl_8303A7B8[];
ts4_word fn_8320D850();
ts4_word fn_8320DA80();
ts4_word fn_833E3AD0();
ts4_word ts4_tailcall_fn_8340A360_8321B730();
ts4_word ts4_tailcall_fn_8340D830_832863B0();

/* Loader_DLL.xex 0x832188D0: if_atomic interlocked_xchg, u32@0x1c, u32@0x1c, ts4_tailcall_fn_8340A360_8321B730, u32@0x24, ts4_tailcall_fn_8340A360_8321B730 */
void fn_832188D0(ts4_word a0)
{
    ts4_word loc50[4];
    int t1;
    ts4_word t3;
    ts4_word t6;
    ts4_word t9;
    ts4_word t10;
    ts4_word t12;

    if ((ts4_word)a0 != 0) {
        t1 = _InterlockedExchange((volatile long *)(ts4_word)((a0 + 64)), (long)0);
        if ((int)t1 == (int)((1281753088) | 20853)) {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
            if ((ts4_word)t3 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t3);
            }
            t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
            if ((ts4_word)t6 != 0) {
                ts4_tailcall_fn_8340A360_8321B730((ts4_word)t6);
            }
            t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 60);
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 72);
            loc50[0] = (ts4_word)t9;
            fn_8320DA80((ts4_word)t10, (ts4_word)(a0 + 40), (ts4_word)(ts4_word)&loc50[0]);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 68);
            fn_8320D850((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 72)), (ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
            __emit(0x7C2004AC);
        }
    }
    return;
}

/* Loader_DLL.xex 0x83279BF0: if_call_seq u32@0x50c8, u32@0x50cc, u32@0x120, u32@0x0, u32@0x5514, u32@0x5510 */
void fn_83279BF0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    int t1;
    ts4_word t4;

    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 20680);
    if ((int)t1 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(a1) + 20684)) != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 21780);
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(((((t4 + (t4 << 1)) << 1) + (*(ts4_word *)((char *)(ts4_word)(a1) + 21776))) << 2)) + (ts4_word)lbl_8303A7B8));
    } else {
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 288));
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21864));
    *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21540));
    *(ts4_word *)((char *)(ts4_word)(a0) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21544));
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21868));
    *(ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)a2;
    fn_833E3AD0((ts4_word)(a0 + 24), (ts4_word)a3, (ts4_word)(a2 << 4));
    *(ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21680));
    *(ts4_word *)((char *)(ts4_word)(a0) + 92) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 3484));
    *(ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 3488));
    *(ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21572));
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 21576));
    *(ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 22140));
    return;
}

/* Loader_DLL.xex 0x8332B0D8: loop_call_seq u32@0x8, u32@0x8, u32@0x0, ts4_tailcall_fn_8340D830_832863B0, u32@0x0, u32@0x8 */
void fn_8332B0D8(ts4_word a0)
{
    ts4_word lv3;
    ts4_word p6;
    ts4_word lv9;
    ts4_word p12;
    ts4_word t4;
    ts4_word t8;
    ts4_word t10;

    if ((ts4_word)a0 != 0) {
        lv3 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8));
        while ((ts4_word)lv3 != 0) {
            t4 = *(ts4_word *)((char *)(ts4_word)(lv3) + 0);
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)lv3);
            p6 = (ts4_word)t4;
            lv3 = p6;
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
        lv9 = (ts4_word)t8;
        while ((ts4_word)lv9 != 0) {
            t10 = *(ts4_word *)((char *)(ts4_word)(lv9) + 0);
            ts4_tailcall_fn_8340D830_832863B0((ts4_word)lv9);
            p12 = (ts4_word)t10;
            lv9 = p12;
        }
        *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)0;
    }
    return;
}
