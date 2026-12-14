/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Loader_DLL.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word ts4l_if_call_seq_u32_off25c_8317A058();

/* Loader_DLL.xex 0x8317A8C0: if_call_seq u32@0x4, u32@0x0, u32@0x4, u32@0xc, u32@0x8, u32@0x4 */
ts4_word ts4l_get_chunk_8317A8C0(ts4_word a0, ts4_word a1)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;

    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4));
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((ts4_word)t2 != 0) {
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
        if ((ts4_word)t6 > (ts4_word)t5) {
            *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)t5;
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 8);
            t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
            t11 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 4);
            *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)(t11 + t12);
            *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(t10 - t12);
            *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)0;
        } else {
            *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)t6;
            *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 16));
            ts4l_if_call_seq_u32_off25c_8317A058((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)));
        }
    } else {
        *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)1;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
    *(ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)0;
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 24) = (ts4_u64)0;
    *(ts4_word *)((char *)(ts4_word)(a1) + 32) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a1) + 36) = (ts4_word)0;
    return 0;
}

ts4_word fn_831769E0();

/* Loader_DLL.xex 0x8317B7A0: if_get u32@0x34, u32@0x2c, u32@0x8, vcall, fn_831769E0, u32@0xb4 */
ts4_word ts4l_get_counts_8317B7A0(ts4_word a0, ts4_word a1)
{
    ts4_word p9;
    ts4_word p10;
    ts4_word loc50[6];
    ts4_word t1;
    ts4_word t6;
    ts4_word t7;
    ts4_word t12;
    ts4_word t17;
    ts4_word t20;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 44))) + 8))))((ts4_word)(t1 + 44));
    fn_831769E0((ts4_word)a0);
    t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 180);
    if ((ts4_word)t6 != 0) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 172);
        if ((ts4_word)t7 != 0) {
            p9 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0));
        } else {
            p9 = (ts4_word)0;
        }
        p10 = (ts4_word)p9;
    } else {
        p10 = (ts4_word)0;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p10;
    *(ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 180));
    t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 144);
    ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t12) + 0))) + 56))))((ts4_word)t12, (ts4_word)(ts4_word)&loc50[0]);
    *(ts4_u64 *)((char *)(ts4_word)(a1) + 8) = (ts4_u64)(ts4_word)((ts4_u64)(*(ts4_u64 *)((char *)loc50 + 8)) / (ts4_u64)((*(ts4_word *)((char *)(ts4_word)(a0) + 64)) << 1));
    t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 52);
    t20 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t17) + 44))) + 20))))((ts4_word)(t17 + 44));
    return t20;
}
