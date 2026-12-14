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

extern char lbl_83003F74[];
ts4_word fn_830FF0B0();
ts4_word fn_83109390();
ts4_word fn_83120540();
ts4_word ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870();
ts4_word fn_832780A8();
ts4_word ts4l_call_seq_fn_83124050_83124EC0();
ts4_word ts4l_if_call_seq_u32_off0_83112538();
ts4_word ts4l_if_call_seq_u32_off0_83112628();
ts4_word ts4l_msg_ctor_5_83123220();

/* Loader_DLL.xex 0x83125870: loop_call_seq ts4l_msg_ctor_5_83123220, fn_83109390, ts4l_if_call_seq_u32_off0_83112538, ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870, ts4l_if_call_seq_u32_off0_83112628 */
ts4_word ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word p9;
    ts4_word loc58[3];
    ts4_word loc70[6];
    ts4_word loc50[2];
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;

    ts4l_msg_ctor_5_83123220((ts4_word)(ts4_word)&loc70[0], (ts4_word)(ts4_word)&loc58[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    t2 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&loc70[0]);
    if ((int)t2 >= 0 || (int)t2 == (int)((2150629376) | 38)) {
        loc50[0] = (ts4_word)0;
        ts4l_if_call_seq_u32_off0_83112538((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0]);
        while ((ts4_word)(loc50[0]) != 0) {
            t5 = loc50[0];
            t6 = ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870((ts4_word)t5, (ts4_word)a1, (ts4_word)a0, (ts4_word)a0);
            if ((int)t6 < 0) {
                return t6;
            }
            t7 = loc50[0];
            t8 = ts4l_if_call_seq_u32_off0_83112628((ts4_word)t7, (ts4_word)(ts4_word)&loc50[0]);
            p9 = (ts4_word)t8;
            if ((int)p9 < 0) {
                return p9;
            }
        }
        return 0;
    }
    return t2;
}

/* Loader_DLL.xex 0x83129DE0: if_get u32@0xa0, u32@0xf4, ts4l_call_seq_fn_83124050_83124EC0, ts4l_call_seq_fn_83124050_83124EC0 */
ts4_word ts4l_if_get_u32_offa0_83129DE0(ts4_word a0, ts4_word a1)
{
    int t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 160);
    if ((int)t1 == 2 || (int)t1 == 3) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 244);
        if ((ts4_word)(t2 & 0x1) == 1) {
            return ts4l_call_seq_fn_83124050_83124EC0((ts4_word)a1, (ts4_word)1);
        }
    }
    return ts4l_call_seq_fn_83124050_83124EC0((ts4_word)a1, (ts4_word)0);
}

/* Loader_DLL.xex 0x8314A0A0: if_get u32@0x10, lbl_83003F74, u32@0x0, u32@0x4, fn_830FF0B0, u32@0x4 */
ts4_word ts4l_if_get_u32_off10_8314A0A0(ts4_word a0)
{
    int t1;
    ts4_word t2;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_83003F74;
    if ((int)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
        if ((ts4_word)t2 != 0) {
            return fn_830FF0B0((ts4_word)t2);
        }
    }
    return fn_83120540((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 4)));
}

/* Loader_DLL.xex 0x832A4F00: if_get u32@0x5580, u32@0x9c, u32@0x5628, u32@0x9c, u32@0x5628, u32@0xa0 */
ts4_word ts4l_if_get_u32_off5580_832A4F00(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6, ts4_word a7)
{
    int t1;
    int t4;
    int t5;
    int t8;
    int t9;

    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 21888);
    if ((int)t1 != 0) {
        t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 156);
        t5 = *(ts4_word *)((char *)(ts4_word)(a0) + 22056);
        if ((int)t4 != (int)t5) {
            return a0;
        }
        t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 160);
        t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 22060);
        if ((int)t8 != (int)t9) {
            return a0;
        }
    }
    return fn_832780A8((ts4_word)a0);
}
