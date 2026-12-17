/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_88322AB0();
ts4_word fn_8832EAA8();
ts4_word fn_8832EBE0();
ts4_word ts4_call_seq_fn_8831A830_88322A78();
ts4_word ts4_call_seq_fn_8857AFE8_8831A8F0();
ts4_word ts4_if_get_u32_off238_8832C2E8();

/* Swing_DLL.xex 0x8832ECB8: if_call_seq u32@0x140, u32@0x8, ts4_call_seq_fn_8831A830_88322A78, fn_8832EAA8, u32@0xc, u32@0x140 */
ts4_word fn_8832ECB8(ts4_word a0)
{
    ts4_word loc58[3];
    ts4_word loc50[1];
    ts4_word loc54[1];
    ts4_word t4;
    ts4_word t10;
    float t18;

    ts4_call_seq_fn_8831A830_88322A78((ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 320))) + 8)) + 24932));
    t4 = fn_8832EAA8((ts4_word)a0);
    if ((ts4_word)t4 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(t4) + 12)) == 0) {
        t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 320);
        fn_8832EBE0((ts4_word)t10, (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t10) + 8)) + 20896), (ts4_word)(t4 + 20), (ts4_word)(t4 + 32), (ts4_word)(t4 + 36));
        ts4_if_get_u32_off238_8832C2E8((ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 320))) + 8)) + 24988), (ts4_word)(ts4_word)&loc58[0], (ts4_word)0, (ts4_word)0);
        fn_8832EBE0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 320)), (ts4_word)(t4 + 20), (ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&loc54[0], (ts4_word)(ts4_word)&loc50[0]);
        t18 = *(float *)((char *)loc50 + 0);
        *(ts4_word *)((char *)(ts4_word)(t4) + 12) = (ts4_word)1;
        *(float *)((char *)(ts4_word)(t4) + 40) = (((1.0f)) - t18);
        fn_88322AB0((ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 320))) + 8)) + 24932), (ts4_word)95);
        return 0;
    }
    fn_88322AB0((ts4_word)((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 320))) + 8)) + 24932), (ts4_word)95);
    ts4_call_seq_fn_8857AFE8_8831A8F0((ts4_word)10);
    return 0;
}
