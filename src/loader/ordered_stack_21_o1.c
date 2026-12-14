/* Stack-sensitive call sequences. Keep adjacent fields in offset order. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_830010DC[];
extern char lbl_83002680[];
extern char lbl_830026A0[];
extern char lbl_83086AC0[];
extern char lbl_8352F7A8[];
extern char lbl_8352F7E4[];
ts4_word fn_830FC660();
ts4_word fn_830FCAD0();
ts4_word fn_830FF250();
ts4_word fn_830FF2F8();
ts4_word fn_830FFAB0();
ts4_word fn_83109390();
ts4_word fn_831161B0();
ts4_word fn_83121340(ts4_word, float, float);
void fn_83121D70(ts4_word);
ts4_word fn_83126218(ts4_word, float, float);
ts4_word fn_83129D20();
ts4_word fn_83161B98();
ts4_word fn_831626A0();
ts4_word fn_833FAF88();
ts4_word fn_833FB0E8();
ts4_word fn_83406190();
ts4_word ts4l_call_seq_fn_83140430_83140C90();
ts4_word ts4l_forward_varargs_833E4550(ts4_word, ts4_word, ...);
ts4_word ts4l_if_call_seq_ts4l_msg_ctor_831232B8_831242B8();
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_831131E0();
ts4_word ts4l_if_call_seq_u32_lbl_8352F7A8_83116780(ts4_word, float, float);
ts4_word ts4l_if_call_seq_u32_off0_831124C0();
ts4_word ts4l_if_call_seq_u32_off0_83112538();
ts4_word ts4l_if_call_seq_u32_off0_83112628();
ts4_word ts4l_if_call_seq_u32_off0_83112B88();
ts4_word ts4l_if_call_seq_u32_off0_83113188();
ts4_word ts4l_if_call_seq_u32_off0_831219D8();
void ts4l_if_call_seq_u32_offc_83127910(ts4_word);

/* Loader_DLL.xex 0x830FCD38: if_call_seq fn_830FCAD0, u64@0x0, u32@0x10, fn_830FC660, u64@0x0, u32@0x10 */
ts4_word fn_830FCD38(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    ts4_word p11;
    ts4_word p12;
    ts4_word p13;
    ts4_word p14;

    ts4_word t9;
    ts4_word t10;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t3;
    ts4_word t4;
    ts4_word t1;

    if ((ts4_word)a2 >= 1) {
        if ((ts4_word)a2 != 1) {
            if ((ts4_word)a2 >= 3) {
                if ((ts4_word)a2 != 3) {
                    *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)0;
                    p11 = (ts4_word)((2147483648) | 16389);
                } else {
                    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
                    frame.loc50[0] = (ts4_word)8;
                    t10 = fn_830FC660((ts4_word)a0, (ts4_word)a1, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)t9);
                    p11 = (ts4_word)t10;
                }
                p12 = (ts4_word)p11;
            } else {
                t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
                frame.loc50[0] = (ts4_word)4;
                t7 = fn_830FC660((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)t6);
                t8 = frame.loc54[0];
                *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)t8;
                p12 = (ts4_word)t7;
            }
            p13 = (ts4_word)p12;
        } else {
            t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
            frame.loc54[0] = (ts4_word)2;
            t4 = fn_830FC660((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)t3);
            *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)(*(unsigned short *)((char *)frame.loc50 + 0));
            p13 = (ts4_word)t4;
        }
        p14 = (ts4_word)p13;
    } else {
        t1 = fn_830FCAD0((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)(*(unsigned char *)((char *)frame.loc50 + 0));
        p14 = (ts4_word)t1;
    }
    return p14;
}

/* Loader_DLL.xex 0x83104A40: if_call_seq lbl_830010DC, ts4l_forward_varargs_833E4550, ts4l_call_seq_fn_83140430_83140C90 */
ts4_word fn_83104A40(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[1]; ts4_word loc5c[1]; } frame;
    ts4_word p3;

    int t1;

    t1 = ts4l_forward_varargs_833E4550((ts4_word)a0, (ts4_word)(ts4_word)lbl_830010DC, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)&frame.loc5c[0]);
    if ((int)t1 < 4) {
        p3 = (ts4_word)((2150629376) | 3);
    } else {
        ts4l_call_seq_fn_83140430_83140C90((ts4_word)a1, (ts4_word)(ts4_word)&frame.loc50[0]);
        p3 = (ts4_word)0;
    }
    return p3;
}

/* Loader_DLL.xex 0x83121D70: loop_call_seq u32@lbl_8352F7A8, fn_830FFAB0, fn_830FF250, u32@0xf0, u32@0xf0, ts4l_if_call_seq_u32_off0_83112538 */
void fn_83121D70(ts4_word a0)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    ts4_word t2;
    ts4_word t4;
    ts4_word t8;
    ts4_word t10;

    t2 = fn_830FFAB0((ts4_word)a0, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
    if ((ts4_word)t2 != 0) {
        fn_830FF250((ts4_word)t2, (ts4_word)(ts4_word)&frame.loc54[0]);
        t4 = frame.loc54[0];
        if ((ts4_word)t4 != 0) {
            *(ts4_word *)((char *)(ts4_word)(t4) + 240) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t4) + 240)) | 32);
            ts4l_if_call_seq_u32_off0_83112538((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
            while ((ts4_word)(frame.loc50[0]) != 0) {
                t8 = frame.loc50[0];
                fn_83121D70((ts4_word)t8);
                t10 = frame.loc50[0];
                ts4l_if_call_seq_u32_off0_83112628((ts4_word)t10, (ts4_word)(ts4_word)&frame.loc50[0]);
            }
        }
    }
    return;
}

/* Loader_DLL.xex 0x83127968: if_call_seq u32@0x38, u32@0x0, ts4l_if_call_seq_u32_off0_83113188, ts4l_if_call_seq_u32_offc_83127910, u32@0x38, u32@0x0 */
void fn_83127968(ts4_word a0)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;

    ts4_word t1;
    ts4_word t4;
    ts4_word t7;
    ts4_word t10;
    ts4_word t12;
    ts4_word t13;
    ts4_word t15;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
    frame.loc50[0] = (ts4_word)0;
    if ((ts4_word)(t1 & 0x1) == 1) {
        ts4l_if_call_seq_u32_off0_83113188((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)(ts4_word)&frame.loc50[0]);
        t4 = frame.loc50[0];
        ts4l_if_call_seq_u32_offc_83127910((ts4_word)t4);
    }
    t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 56);
    if ((ts4_word)(t7 & 0x2) == 2) {
        ts4l_if_call_seq_u32_off0_831124C0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)(ts4_word)&frame.loc54[0]);
        t10 = frame.loc54[0];
        if ((ts4_word)t10 != 0) {
            t12 = fn_830FFAB0((ts4_word)t10, (ts4_word)(*(ts4_word *)lbl_8352F7E4));
            if ((ts4_word)t12 != 0) {
                t13 = frame.loc54[0];
                ts4l_if_call_seq_u32_off0_83113188((ts4_word)t13, (ts4_word)(ts4_word)&frame.loc50[0]);
                t15 = frame.loc50[0];
                ts4l_if_call_seq_u32_offc_83127910((ts4_word)t15);
                ts4l_if_call_seq_u32_lbl_8352F7A8_831131E0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)1);
            }
        }
    }
    return;
}

/* Loader_DLL.xex 0x83128208: if_call_seq u32@0x0, ts4l_if_call_seq_ts4l_msg_ctor_831232B8_831242B8, u32@0x0, ts4l_if_call_seq_u32_lbl_8352F7A8_83116780, u32@0x0, u32@lbl_8352F7A8 */
ts4_word fn_83128208(ts4_word a0, float f1, float f2)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    float t3;
    float t16;
    ts4_word t19;
    ts4_word t21;
    ts4_word t23;
    ts4_word t25;
    ts4_word t6;
    ts4_word t8;
    ts4_word t10;
    ts4_word t12;

    ts4l_if_call_seq_ts4l_msg_ctor_831232B8_831242B8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc54[0]);
    t3 = *(float *)((char *)frame.loc50 + 0);
    if (t3 == f1) {
        t16 = *(float *)((char *)frame.loc54 + 0);
        if (!(t16 == f2)) {
            ts4l_if_call_seq_u32_lbl_8352F7A8_83116780((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), f1, f2);
            t19 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
            t21 = fn_830FFAB0((ts4_word)t19, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
            if ((ts4_word)t21 != 0) {
                fn_830FF250((ts4_word)t21, (ts4_word)(ts4_word)&frame.loc50[0]);
                t23 = frame.loc50[0];
                if ((ts4_word)t23 != 0) {
                    fn_83121340((ts4_word)t23, f1, f2);
                    t25 = frame.loc50[0];
                    fn_83126218((ts4_word)t25, f1, f2);
                }
            }
        }
    } else {
        ts4l_if_call_seq_u32_lbl_8352F7A8_83116780((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), f1, f2);
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        t8 = fn_830FFAB0((ts4_word)t6, (ts4_word)(*(ts4_word *)lbl_8352F7A8));
        if ((ts4_word)t8 != 0) {
            fn_830FF250((ts4_word)t8, (ts4_word)(ts4_word)&frame.loc50[0]);
            t10 = frame.loc50[0];
            if ((ts4_word)t10 != 0) {
                fn_83121340((ts4_word)t10, f1, f2);
                t12 = frame.loc50[0];
                fn_83126218((ts4_word)t12, f1, f2);
            }
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x8312EEF0: if_call_seq u32@0x4, u32@0x0, u32@0x28, u32@0x2c, fn_830FF2F8, fn_83109390 */
ts4_word fn_8312EEF0(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    ts4_word t1;
    ts4_word t17;
    ts4_word t15;
    ts4_word t2;
    ts4_word t4;
    ts4_word t8;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
    if ((ts4_word)t1 != 9) {
        if ((ts4_word)t1 != 2006) {
            if ((ts4_word)t1 != 2056) {
                if ((ts4_word)t1 == 2061) {
                    *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
                    fn_83129D20((ts4_word)a0);
                }
            } else {
                t17 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
                *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
                *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t17) + 0));
                *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t17) + 4));
                *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t17) + 8));
                fn_83129D20((ts4_word)a0);
            }
        } else {
            t15 = *(ts4_word *)((char *)(ts4_word)(a1) + 16);
            *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
            ts4l_if_call_seq_u32_off0_831219D8((ts4_word)a0, (ts4_word)t15);
        }
    } else {
        t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
        *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)0;
        *(ts4_word *)((char *)(ts4_word)(a0) + 44) = (ts4_word)0;
        fn_830FF2F8((ts4_word)t2, (ts4_word)(ts4_word)&frame.loc54[0]);
        t4 = frame.loc54[0];
        if ((ts4_word)t4 != 0) {
            fn_83109390((ts4_word)t4, (ts4_word)a1);
            frame.loc50[0] = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)1;
            fn_831161B0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)(ts4_word)&frame.loc50[0]);
            t8 = frame.loc50[0];
            if ((ts4_word)t8 != 0) {
                ts4l_if_call_seq_u32_off0_83112B88((ts4_word)t8, (ts4_word)(ts4_word)lbl_830026A0, (ts4_word)(a0 + 40));
                t10 = frame.loc50[0];
                ts4l_if_call_seq_u32_off0_83112B88((ts4_word)t10, (ts4_word)(ts4_word)lbl_83002680, (ts4_word)(a0 + 44));
                fn_83129D20((ts4_word)a0);
            }
        }
    }
    return 0;
}

/* Loader_DLL.xex 0x83163070: if_call_seq u32@0x1c, u32@0x1c, fn_831626A0, u32@0x0, u32@0x0, u32@0x0 */
ts4_word fn_83163070(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[1]; ts4_word loc5c[3]; } frame;
    ts4_word p8;
    ts4_word p15;
    ts4_word p16;
    ts4_word p17;
    ts4_word p18;

    int t2;
    int t9;
    int t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;
    int t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;

    if ((ts4_word)a2 != 0 && (ts4_word)a0 != 0) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a2) + 28);
        if ((int)t2 == 0) {
            t9 = fn_83161B98((ts4_word)a2, (ts4_word)a0);
            p16 = (ts4_word)t9;
            if ((int)t9 >= 0) {
                t10 = fn_831626A0((ts4_word)a2, (ts4_word)(a1 & 0xffff), (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)&frame.loc5c[0]);
                p15 = (ts4_word)t10;
                if ((int)t10 == 0) {
                    if ((ts4_word)a3 != 0) {
                        t11 = frame.loc50[0];
                        *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)t11;
                    }
                    if ((ts4_word)a4 != 0) {
                        t12 = frame.loc54[0];
                        *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)t12;
                    }
                    if ((ts4_word)a5 != 0) {
                        t13 = frame.loc58[0];
                        *(ts4_word *)((char *)(ts4_word)(a5) + 0) = (ts4_word)t13;
                    }
                    if ((ts4_word)a6 != 0) {
                        t14 = frame.loc5c[0];
                        *(ts4_word *)((char *)(ts4_word)(a6) + 0) = (ts4_word)t14;
                    }
                    p15 = (ts4_word)0;
                }
                p16 = (ts4_word)p15;
            }
            p17 = (ts4_word)p16;
        } else {
            t3 = fn_831626A0((ts4_word)a2, (ts4_word)(a1 & 0xffff), (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)&frame.loc5c[0]);
            p8 = (ts4_word)t3;
            if ((int)t3 == 0) {
                if ((ts4_word)a3 != 0) {
                    t4 = frame.loc50[0];
                    *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)t4;
                }
                if ((ts4_word)a4 != 0) {
                    t5 = frame.loc54[0];
                    *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)t5;
                }
                if ((ts4_word)a5 != 0) {
                    t6 = frame.loc58[0];
                    *(ts4_word *)((char *)(ts4_word)(a5) + 0) = (ts4_word)t6;
                }
                if ((ts4_word)a6 != 0) {
                    t7 = frame.loc5c[0];
                    *(ts4_word *)((char *)(ts4_word)(a6) + 0) = (ts4_word)t7;
                }
                p8 = (ts4_word)0;
            }
            p17 = (ts4_word)p8;
        }
        p18 = (ts4_word)p17;
    } else {
        p18 = (ts4_word)((2147483648) | 6);
    }
    return p18;
}

/* Loader_DLL.xex 0x833F1C00: if_call_seq fn_833FB0E8, u32@0x0, fn_833FAF88, u64@0x0 */
ts4_word fn_833F1C00(int a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;
    ts4_word p4;

    ts4_word t3;
    ts4_word t1;
    ts4_word t2;

    if ((int)a0 != 0) {
        t3 = fn_833FAF88((ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)a2, (ts4_word)a3);
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)*(ts4_u64 *)((char *)frame.loc58 + 0);
        p4 = (ts4_word)t3;
    } else {
        t1 = fn_833FB0E8((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)a2, (ts4_word)a3);
        t2 = frame.loc50[0];
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)t2;
        p4 = (ts4_word)t1;
    }
    return p4;
}

/* Loader_DLL.xex 0x83400E00: call_seq lbl_83086AC0, fn_83406190 */
ts4_word fn_83400E00(ts4_word a0)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;
    ts4_word t1;
    ts4_word t2;

    t1 = frame.loc50[1];
    t2 = frame.loc58[1];
    frame.loc50[0] = (ts4_word)0;
    frame.loc58[0] = (ts4_word)0;
    frame.loc50[1] = (ts4_word)(t1 & 0xffff);
    frame.loc58[1] = (ts4_word)(t2 & 0xffff);
    fn_83406190((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)lbl_83086AC0, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)0);
    return a0;
}

/* Loader_DLL.xex 0x83400E68: call_seq lbl_83086AC0, fn_83406190 */
ts4_word fn_83400E68(ts4_word a0)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;
    ts4_word t1;
    ts4_word t2;

    t1 = frame.loc50[1];
    t2 = frame.loc58[1];
    frame.loc50[0] = (ts4_word)0;
    frame.loc58[0] = (ts4_word)0;
    frame.loc50[1] = (ts4_word)(t1 & 0xffff);
    frame.loc58[1] = (ts4_word)(t2 & 0xffff);
    fn_83406190((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)lbl_83086AC0, (ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)1);
    return a0;
}
