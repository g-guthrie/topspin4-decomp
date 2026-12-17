/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

extern char lbl_830028A4[];
extern char lbl_830028D8[];
ts4_word fn_83120540();
void ts4l_if_atomic_interlocked_dec_83144C50();
ts4_word ts4l_if_get_u32_lbl_8352D220_8340A360();

/* Loader_DLL.xex 0x831454C0: if_atomic interlocked_dec, u32@0x1c, u32@0x1c, ts4l_if_atomic_interlocked_dec_83144C50, u32@0x1c, u32@0x0 */
ts4_word fn_831454C0(ts4_word a0)
{
    ts4_word t1913;
    ts4_word t1813;
    ts4_word t1513;
    ts4_word t1413;
    ts4_word t1213;
    ts4_word t1313;
    int t1113;
    ts4_word t1013;
    int t913;
    ts4_word t613;
    ts4_word h2;
    ts4_word t1;
    ts4_word h1;
    ts4_word t3;
    int t5;
    int t8;
    ts4_word t10;
    int t13;

    (void)t8;
    (void)t13;
    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((24 + a0)));
    h2 = (ts4_word)((char *)(ts4_word)(a0) + 28);
    h1 = (ts4_word)(4 + (char *)(ts4_word)(a0));
    if ((int)t1 == 0) {
        t3 = *(ts4_word *)h2;
        if (t3) {
            ts4l_if_atomic_interlocked_dec_83144C50((ts4_word)t3, (ts4_word)0);
            t5 = *(volatile ts4_word *)h2;
            t1413 = (*(ts4_word *)((char *)(ts4_word)(t5) + 0));
            t1313 = t1413;
            t1113 = t1313;
            t1813 = ((*(volatile ts4_word *)((char *)(ts4_word)(((t1113))) + 4)));
            t1213 = t1813;
            t913 = (t1213);
            t613 = (t913);
            t8 = ((ts4_word (*)(ts4_word))(((t613))))((ts4_word)t5);
            *(volatile ts4_word *)h2 = (ts4_word)0;
        }
        t10 = *(volatile ts4_word *)h1;
        if (t10) {
            t1513 = (((*(ts4_word *)(0 + (char *)(ts4_word)(t10)))));
            t1913 = (*(ts4_word *)(4 + (char *)(ts4_word)(((t1513)))));
            t1013 = (t1913);
            t13 = ((ts4_word (*)(ts4_word))((((t1013)))))((ts4_word)t10);
            *(volatile ts4_word *)h1 = (ts4_word)0;
        }
        *(ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_830028A4;
        fn_83120540((ts4_word)a0);
        return 0;
    }
    return t1;
}

/* Loader_DLL.xex 0x83147270: if_atomic interlocked_dec, u32@0x8, u32@0x8, ts4l_if_get_u32_lbl_8352D220_8340A360, u32@0x1c, u32@0x8 */
ts4_word fn_83147270(int a0)
{
    ts4_word t1112;
    ts4_word h2;
    ts4_word h3;
    ts4_word h1;
    ts4_word t1;
    ts4_word t6;
    int t12;
    short t9;
    ts4_word t11;
    int t3;

    (void)t12;
    (void)t9;
    t1 = _InterlockedDecrement((volatile long *)(ts4_word)((24 + a0)));
    h2 = (ts4_word)(28 + (char *)(ts4_word)(a0));
    h3 = (ts4_word)((char *)(ts4_word)(a0) + 4);
    h1 = (ts4_word)(8 + (char *)(ts4_word)(a0));
    if ((int)t1 == 0) {
        t3 = *(ts4_word *)h1;
        if ((ts4_word)t3 != 0 && (int)t3 != -1) {
            ts4l_if_get_u32_lbl_8352D220_8340A360((ts4_word)t3);
        }
        t6 = *(volatile ts4_word *)h2;
        *(ts4_word *)h1 = (ts4_word)0;
        if (t6) {
            t1112 = (*(volatile ts4_word *)(0 + (char *)(ts4_word)(t6)));
            t9 = ((ts4_word (*)(ts4_word))(((((((((((*(ts4_word *)((char *)(ts4_word)((((((((((((((t1112)))))))))))))) + 4)))))))))))))((ts4_word)t6);
        }
        t11 = *(ts4_word *)h3;
        *(ts4_word *)h2 = (ts4_word)0;
        if (t11) {
            t12 = fn_83120540((ts4_word)t11);
        }
        *(ts4_word *)h3 = (ts4_word)0;
        *(volatile ts4_word *)(0 + (char *)(ts4_word)(a0)) = (ts4_word)(ts4_word)lbl_830028D8;
        fn_83120540((ts4_word)a0);
        return 0;
    }
    return t1;
}
