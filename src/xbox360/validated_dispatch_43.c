/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;
typedef struct ts4_args7 { ts4_word w[7]; } ts4_args7;

extern char g_ts4_session_context[];
ts4_word fn_88627EC0();
ts4_word fn_8892D5F8();
ts4_word fn_8892D7B0();
ts4_word ts4_glue_handle_resolve_88923530();
ts4_word ts4_if_call_seq_fn_8892EE88_8817F5E0();
void ts4_span28_append();
void ts4_vec28_move_tail_88161540();
void ts4_vector28_reserve_1388_88170AB0();

/* Swing_DLL.xex 0x8892DB10: if_call_seq u32@0x4, ts4_vec28_move_tail_88161540, ts4_vector28_reserve_1388_88170AB0, ts4_span28_append, u32@0x0, fn_8892D5F8 */
void fn_8892DB10(ts4_word a0, ts4_word a1, ts4_word a2, ts4_args7 sp3, ts4_word a7)
{
    ts4_word loc50[10];
    int t1;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;

    t1 = *(ts4_word *)((char *)(ts4_word)(a2) + 4);
    if ((int)t1 != 0) {
        ts4_vector28_reserve_1388_88170AB0((ts4_word)a7);
        t4 = sp3.w[4];
        t5 = sp3.w[5];
        t6 = sp3.w[6];
        t7 = sp3.w[0];
        t8 = sp3.w[1];
        t9 = sp3.w[2];
        *(unsigned char *)((char *)loc50 + 24) = (unsigned char)1;
        loc50[3] = (ts4_word)t4;
        loc50[4] = (ts4_word)t5;
        loc50[5] = (ts4_word)t6;
        loc50[0] = (ts4_word)t7;
        loc50[1] = (ts4_word)t8;
        loc50[2] = (ts4_word)t9;
        ts4_span28_append((ts4_word)a7, (ts4_word)(ts4_word)&loc50[0]);
        fn_8892D5F8((ts4_word)a0, (ts4_word)a1, (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a2) + 0)) + a2), (ts4_word)a7);
        return;
    }
    ts4_vec28_move_tail_88161540((ts4_word)a7);
    return;
}

/* Swing_DLL.xex 0x8892DBC0: if_call_seq u32@0x4, ts4_vec28_move_tail_88161540, ts4_vector28_reserve_1388_88170AB0, ts4_span28_append, u32@0x0, fn_8892D7B0 */
void fn_8892DBC0(ts4_word a0, ts4_args7 sp1, ts4_word a5, ts4_word a6, ts4_word a7)
{
    ts4_word loc50[10];
    int t1;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if ((int)t1 != 0) {
        ts4_vector28_reserve_1388_88170AB0((ts4_word)a5);
        t4 = sp1.w[4];
        t5 = sp1.w[5];
        t6 = sp1.w[6];
        t7 = sp1.w[0];
        t8 = sp1.w[1];
        t9 = sp1.w[2];
        *(unsigned char *)((char *)loc50 + 24) = (unsigned char)1;
        loc50[3] = (ts4_word)t4;
        loc50[4] = (ts4_word)t5;
        loc50[5] = (ts4_word)t6;
        loc50[0] = (ts4_word)t7;
        loc50[1] = (ts4_word)t8;
        loc50[2] = (ts4_word)t9;
        ts4_span28_append((ts4_word)a5, (ts4_word)(ts4_word)&loc50[0]);
        fn_8892D7B0((ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0)) + a0), (ts4_word)a5, (ts4_word)a6, (ts4_word)a7);
        return;
    }
    ts4_vec28_move_tail_88161540((ts4_word)a5);
    return;
}

/* Swing_DLL.xex 0x8893F548: get fn_88627EC0, u32@g_ts4_session_context, u32@0x0, u32@0x5c, vcall, u32@0x1c */
ts4_word fn_8893F548(ts4_word a0, ts4_args3 sp1)
{
    ts4_word loc50[3];
    ts4_word t1;
    ts4_word t3;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;

    t1 = sp1.w[2];
    fn_88627EC0((ts4_word)a0, sp1);
    t3 = *(ts4_word *)g_ts4_session_context;
    t6 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t3) + 0))) + 92))))((ts4_word)t3);
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)t6;
    *(ts4_word *)((char *)(ts4_word)(t6) + 32) = (ts4_word)2;
    t7 = ts4_glue_handle_resolve_88923530((ts4_word)t1, sp1, (ts4_word)((2406219776) | 46331));
    loc50[0] = (ts4_word)0;
    loc50[1] = (ts4_word)((983040) | 65535);
    loc50[2] = (ts4_word)0;
    t8 = ts4_if_call_seq_fn_8892EE88_8817F5E0((ts4_word)(t7 + 28), *(ts4_args3 *)&loc50[0]);
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)t8;
    return t8;
}
