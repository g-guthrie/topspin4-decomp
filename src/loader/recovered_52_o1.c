/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830009F8[];
extern char lbl_8352C070[];
extern char lbl_8352F820[];
ts4_word fn_830FFAB0();
ts4_word fn_830FFB68();
ts4_word fn_83109390();
ts4_word fn_831299F8();
ts4_word fn_831334E0();
ts4_word ts4_call_seq_u32_lbl_83527DA0_83112358();
ts4_word ts4_if_get_u32_lbl_8352C070_833E4608();
ts4_word ts4l_call_seq_fn_831233F0_83124370();
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_83112858();
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_83116780(ts4_word, float, float);
ts4_word ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870();
void ts4l_msg_ctor_32_831231D0();

/* Loader_DLL.xex 0x830CC088: get u64@0x0, u64@0x8, u64@0x10, u64@0x18, u64@0x20, u64@0x0 */
void fn_830CC088(int a0, int a1)
{
    ts4_u64 t1;
    ts4_u64 t2;
    ts4_u64 t3;
    ts4_u64 t4;
    ts4_u64 t5;

    t1 = *(volatile ts4_u64 *)((char *)(ts4_word)(a1) + 0);
    t2 = *(volatile ts4_u64 *)((char *)(ts4_word)(a1) + 8);
    t3 = *(ts4_u64 *)((char *)(ts4_word)(a1) + 16);
    t4 = *(volatile ts4_u64 *)((char *)(ts4_word)(a1) + 24);
    t5 = *(ts4_u64 *)((char *)(ts4_word)(a1) + 32);
    *(ts4_u64 *)(0 + (char *)(ts4_word)(a0)) = (ts4_u64)(~(t1 | t1));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 8) = (ts4_u64)(~(t2 | t2));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 16) = (ts4_u64)(~(t3 | t3));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 24) = (ts4_u64)(~(t4 | t4));
    *(ts4_u64 *)((char *)(ts4_word)(a0) + 32) = (ts4_u64)(~(t5 | t5));
    return;
}

/* Loader_DLL.xex 0x83129D20: if_call_seq u32@0x2c, u32@lbl_8352C070, u32@0x18, u32@0x18, u32@0x20, ts4l_call_seq_fn_831233F0_83124370 */
ts4_word fn_83129D20(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[4]; ts4_word loc70[4]; ts4_word loc80[4]; } frame;
    ts4_word h1;
    ts4_word t4;
    ts4_word t10;
    ts4_word t1;
    int t14;
    int t20;

    h1 = (ts4_word)((char *)(ts4_word)(a0) + 44);
    t1 = *(ts4_word *)h1;
    frame.loc80[3] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    if (t1) {
        t4 = *(ts4_word *)(24 + (char *)(ts4_word)(a0));
        if ((ts4_word)t4 != 0 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32)) != 0) {
            ts4l_call_seq_fn_831233F0_83124370((ts4_word)t1, (ts4_word)1);
            fn_831299F8((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc60[0]);
            *(float *)(4 + (char *)frame.loc80) = (*(float *)((char *)frame.loc50 + 4));
            t10 = *(ts4_word *)h1;
            *(float *)(8 + (char *)frame.loc80) = (*(float *)lbl_830009F8);
            *(float *)((char *)frame.loc80 + 0) = (*(volatile float *)((char *)frame.loc50 + 0));
            ts4l_if_call_seq_u32_lbl_8352F7A8_83112858((ts4_word)t10, (ts4_word)(ts4_word)&frame.loc80[0]);
            t14 = *(ts4_word *)h1;
            ts4l_if_call_seq_u32_lbl_8352F7A8_83116780((ts4_word)t14, (*(float *)((char *)frame.loc50 + 8)), (*(float *)((char *)frame.loc50 + 12)));
        } else {
            ts4l_call_seq_fn_831233F0_83124370((ts4_word)t1, (ts4_word)0);
        }
    }
    t20 = frame.loc80[3];
    return (ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t20));
}

/* Loader_DLL.xex 0x83133A40: if_call_seq u32@0x28, u32@0xf0, u32@0x0, u32@0xf0, u32@lbl_8352F820, fn_830FFB68 */
ts4_word fn_83133A40(ts4_word a0, int a1)
{
    ts4_word t135;
    ts4_word loc50[4];
    ts4_word loc60[8];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    int t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t30;
    ts4_word t32;
    ts4_word t34;
    ts4_word t35;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;
    ts4_word t14;
    ts4_word t18;
    ts4_word t19;
    ts4_word t21;
    int t22;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    if ((ts4_word)t1 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 240);
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        *(ts4_word *)((char *)(ts4_word)(a0) + 240) = (ts4_word)(t2 | 2);
        t4 = *(ts4_word *)lbl_8352F820;
        t5 = fn_830FFB68((ts4_word)t3);
        t6 = fn_830FFAB0((ts4_word)t5, (ts4_word)t4);
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
        if ((ts4_word)t6 != 0) {
            if ((ts4_word)t7 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t7) + 240) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 240)) | 32768);
            }
            t30 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
            if ((ts4_word)t30 != 0) {
                t135 = (*(ts4_word *)((char *)(ts4_word)(a0) + 36));
                *(ts4_word *)((char *)(ts4_word)(t30) + 36) = (ts4_word)t135;
            }
            t32 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
            if ((ts4_word)t32 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t32) + 32) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32));
            }
            t34 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
            t35 = *(ts4_word *)((char *)(ts4_word)(t34) + 44);
            if ((ts4_word)t35 == (ts4_word)a0) {
                *(ts4_word *)((char *)(ts4_word)(t34) + 44) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32));
            }
            *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
        } else {
            t9 = fn_830FFB68((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t7) + 0)));
            t10 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
            t11 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
            if ((ts4_word)t10 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t10) + 36) = (ts4_word)t11;
            } else {
                *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 40))) + 28) = (ts4_word)t11;
            }
            t14 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);
            if ((ts4_word)t14 != 0) {
                *(ts4_word *)((char *)(ts4_word)(t14) + 32) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32));
            } else {
                *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 40))) + 24) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32));
            }
            t18 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
            *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)0;
            t19 = fn_830FFB68((ts4_word)t18);
            ts4l_msg_ctor_32_831231D0((ts4_word)(ts4_word)&loc60[0], (ts4_word)(ts4_word)&loc50[0], (ts4_word)t19);
            t21 = fn_83109390((ts4_word)t9, (ts4_word)(ts4_word)&loc60[0]);
            if ((int)a1 == 0) {
                t22 = ts4_call_seq_u32_lbl_83527DA0_83112358((ts4_word)t21);
                if ((int)t22 == 0) {
                    ts4l_loop_call_seq_ts4l_msg_ctor_5_83123220_83125870((ts4_word)(fn_830FFB68((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)))), (ts4_word)0, (ts4_word)t9, (ts4_word)0);
                }
            }
            fn_831334E0((ts4_word)a0);
        }
    }
    return 0;
}
