/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8354A350[];
ts4_word fn_830ADF68();
ts4_word fn_833617A8();
ts4_word fn_83363318();
ts4_word fn_833640D8();

/* Loader_DLL.xex 0x830A5E50: call_seq fn_830ADF68, u32@0x0 */
ts4_word fn_830A5E50(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7, ts4_word a8)
{
    ts4_word t1;

    (void)a0;
    (void)a5;
    (void)a6;
    t1 = fn_830ADF68((ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a8);
    *(ts4_word *)((char *)(ts4_word)(a7) + 0) = (ts4_word)t1;
    return ((t1 == 0) ? ((2147942400) | 14) : 0);
}

/* Loader_DLL.xex 0x83366ED8: if_call_seq u32@lbl_8354A350, u32@0x70, u32@0x74, u32@0x78, u32@0x64, u32@0x68 */
ts4_word fn_83366ED8(int a0, int a1, int a2, int a3, int a4, int a5, ts4_word a6, ts4_word a7, ts4_word a8, ts4_word a9, ts4_word a10, ts4_word a11)
{
    ts4_word p6;
    int p4;
    ts4_word t1;
    ts4_word p8;

    (void)a7;
    (void)a8;
    (void)a9;
    (void)a10;
    t1 = a11;
    *(volatile ts4_word *)lbl_8354A350 = (ts4_word)(((13392 | (825294848)) - t1) == 0);
    *(ts4_word *)(112 + (char *)(ts4_word)(a0)) = (ts4_word)a4;
    *(ts4_word *)(116 + (char *)(ts4_word)(a0)) = (ts4_word)a5;
    *(ts4_word *)(120 + (char *)(ts4_word)(a0)) = (ts4_word)a6;
    *(ts4_word *)(100 + (char *)(ts4_word)(a0)) = (ts4_word)a1;
    *(ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)a2;
    *(ts4_word *)(108 + (char *)(ts4_word)(a0)) = (ts4_word)a3;
    if ((ts4_word)t1 == (ts4_word)(21849 | (844693504))) {
        p8 = (ts4_word)(fn_833640D8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)1));
    } else {
        if ((ts4_word)t1 == (ts4_word)((1498808320) | 22869)) {
            p6 = (ts4_word)(fn_833640D8((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)0));
        } else {
            if (0 == (ts4_word)t1) {
                p4 = (ts4_word)(fn_83363318((ts4_word)a0));
            } else {
                p4 = (ts4_word)(fn_833617A8((ts4_word)a0));
            }
            p6 = (ts4_word)p4;
        }
        p8 = (ts4_word)p6;
    }
    return p8;
}
