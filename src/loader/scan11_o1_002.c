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

extern char lbl_835446B8[];
ts4_word fn_83120540();
ts4_word ts4l_if_call_seq_u32_off24_8315FC70();
ts4_word fn_834005F8();
ts4_word fn_83400E00();
ts4_word fn_83401FE0();
ts4_word fn_83407480();
ts4_word ts4l_if_call_seq_u32_off0_83162F50();
ts4_word ts4l_if_call_seq_u32_off4_83401AB8();
ts4_word ts4l_release_83162DF0();


/* Loader_DLL.xex 0x83407580: if_call_seq lbl_835446B8, fn_834005F8, u32@0x0, u8@0x4, u8@0x5, fn_83407480 */
ts4_word ts4l_if_call_seq_lbl_835446B8_83407580(ts4_word a0, ts4_word a1)
{
    ts4_word p2;
    ts4_word loc60[4];
    ts4_word loc50[2];
    ts4_word loc58[2];
    ts4_word t1;

    t1 = fn_834005F8((ts4_word)(ts4_word)lbl_835446B8, (ts4_word)8, (ts4_word)0);
    if ((ts4_word)t1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(t1) + 0) = (ts4_word)0;
        *(unsigned char *)((char *)(ts4_word)(t1) + 4) = (unsigned char)0;
        *(unsigned char *)((char *)(ts4_word)(t1) + 5) = (unsigned char)0;
        p2 = (ts4_word)t1;
    } else {
        p2 = (ts4_word)0;
    }
    fn_83407480((ts4_word)a0, (ts4_word)p2);
    fn_83400E00((ts4_word)(ts4_word)&loc60[0]);
    *(ts4_u64 *)((char *)loc50 + 0) = (ts4_u64)(*(ts4_u64 *)((char *)loc60 + 0));
    fn_83401FE0((ts4_word)(ts4_word)&loc50[0], (ts4_word)32);
    *(ts4_u64 *)((char *)loc58 + 0) = (ts4_u64)(*(ts4_u64 *)((char *)loc50 + 0));
    ts4l_if_call_seq_u32_off4_83401AB8((ts4_word)(ts4_word)&loc58[0], (ts4_word)a1);
    *(ts4_u64 *)((char *)(ts4_word)(p2) + 0) = (ts4_u64)*(ts4_u64 *)((char *)loc58 + 0);
    return a0;
}
