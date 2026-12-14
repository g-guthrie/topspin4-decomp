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

ts4_word fn_83120540();
ts4_word ts4l_if_call_seq_u32_off24_8315FC70();
ts4_word fn_83160408();
ts4_word fn_83160628();

/* Loader_DLL.xex 0x83160F10: loop_call_seq u8@0x4, u32@0x1c, u32@0x0, u32@0x0, u32@0x1c, u32@0x0 */
ts4_word ts4l_loop_call_seq_u8_off4_83160F10(ts4_word a0, ts4_word a1)
{
    ts4_word lv3;
    ts4_word lv4;
    ts4_word p14;
    ts4_word p15;
    ts4_word p22;
    unsigned char t1;
    ts4_word t2;
    ts4_word t6;
    ts4_word t8;
    ts4_word t12;
    ts4_word t13;
    ts4_word t17;
    ts4_word t21;

    t1 = *(unsigned char *)((char *)(ts4_word)(a0) + 4);
    p22 = (ts4_word)a0;
    if ((ts4_word)t1 != 0 && (ts4_word)a1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        lv3 = (ts4_word)0;
        lv4 = (ts4_word)t2;
        while ((ts4_word)lv4 != 0) {
            if ((ts4_word)lv4 == (ts4_word)a1) {
                t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
                if ((ts4_word)lv3 != 0) {
                    *(ts4_word *)((char *)(ts4_word)(lv3) + 0) = (ts4_word)t6;
                } else {
                    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)t6;
                }
                fn_83160628((ts4_word)a0);
                t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
                if ((ts4_word)t8 == 0) {
                    fn_83160408((ts4_word)a0);
                }
                ts4l_if_call_seq_u32_off24_8315FC70((ts4_word)a1);
                t12 = fn_83120540((ts4_word)a1);
                return t12;
            }
            t13 = *(ts4_word *)((char *)(ts4_word)(lv4) + 0);
            p14 = (ts4_word)lv4;
            p15 = (ts4_word)t13;
            lv3 = p14;
            lv4 = p15;
        }
        fn_83160628((ts4_word)a0);
        t17 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
        if ((ts4_word)t17 == 0) {
            fn_83160408((ts4_word)a0);
        }
        ts4l_if_call_seq_u32_off24_8315FC70((ts4_word)a1);
        t21 = fn_83120540((ts4_word)a1);
        p22 = (ts4_word)t21;
    }
    return p22;
}
