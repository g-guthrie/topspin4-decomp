/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8832EDB0();
ts4_word ts4_strlen_88329658();

/* Swing_DLL.xex 0x883FAB60: if_call_seq fn_8832EDB0, u32@0x14, ts4_strlen_88329658, fn_8832EDB0, u32@0x18, u32@0x1c */
ts4_word fn_883FAB60(int a0, ts4_word a1)
{
    ts4_word t2;
    ts4_word t7;

    fn_8832EDB0((ts4_word)a1, (ts4_word)1, (ts4_word)16384, (ts4_word)32);
    t2 = *(ts4_word *)(20 + (char *)(ts4_word)(a0));
    if (t2) {
        fn_8832EDB0((ts4_word)a1, (ts4_word)0, (ts4_word)2, (ts4_word)((ts4_strlen_88329658((ts4_word)t2)) + 1));
    }
    if ((int)(*(ts4_word *)((char *)(ts4_word)(a0) + 24)) == 2) {
        t7 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 28);
        if ((ts4_word)t7 != 0) {
            fn_8832EDB0((ts4_word)a1, (ts4_word)0, (ts4_word)2, (ts4_word)((ts4_strlen_88329658((ts4_word)t7)) + 1));
        }
    }
    return 0;
}
