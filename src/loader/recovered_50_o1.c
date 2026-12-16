/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_8311E1C8();
ts4_word fn_83412960();
ts4_word ts4_get_u32_lbl_8354BA9C_83413808();
ts4_word ts4_if_call_seq_fn_833E8350_833E9F90();
ts4_word ts4_if_get_u32_off0_8311E260();
ts4_word ts4_tailcall_fn_8340F0C0_8340D118();
ts4_word ts4l_crt_get_errno_from_oserr_833E9F20();

/* Loader_DLL.xex 0x83148E48: if_call_seq u32@0xc, u32@0x8, ts4_if_get_u32_off0_8311E260, u32@0x8, fn_8311E1C8 */
ts4_word fn_83148E48(int a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p6;
    ts4_word loc50[4];
    ts4_word t3;

    t3 = ts4_if_get_u32_off0_8311E260((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)1, (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 12)) + a1));
    p6 = (ts4_word)t3;
    if ((int)t3 >= 0) {
        p6 = (ts4_word)(fn_8311E1C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 8)), (ts4_word)a2, (ts4_word)a3, (ts4_word)(ts4_word)&loc50[0]));
    }
    return p6;
}

/* Loader_DLL.xex 0x833E74C0: if_call_seq ts4_get_u32_lbl_8354BA9C_83413808, fn_83412960, ts4_if_call_seq_fn_833E8350_833E9F90, ts4_tailcall_fn_8340F0C0_8340D118, ts4l_crt_get_errno_from_oserr_833E9F20, u32@0x0 */
void fn_833E74C0(ts4_word a0)
{
    ts4_word t3;
    int t2;

    if ((ts4_word)a0 != 0) {
        t2 = fn_83412960((ts4_word)(ts4_get_u32_lbl_8354BA9C_83413808()), (ts4_word)0, (ts4_word)a0);
        if ((int)t2 == 0) {
            t3 = ts4_if_call_seq_fn_833E8350_833E9F90((ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(t3) + 0) = (ts4_word)(ts4l_crt_get_errno_from_oserr_833E9F20((ts4_word)(ts4_tailcall_fn_8340F0C0_8340D118((ts4_word)t3))));
        }
    }
    return;
}
