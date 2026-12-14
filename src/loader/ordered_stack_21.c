/* Stack-sensitive call sequences. Keep adjacent fields in offset order. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_8352C070[];
ts4_word fn_83109390();
ts4_word fn_83109520();
ts4_word fn_832341A0();
ts4_word fn_832341C8();
ts4_word fn_83234230();
ts4_word fn_833AF180();
ts4_word ts4_call_seq_fn_831235E8_83123678();
ts4_word ts4_call_seq_fn_831235E8_831236B8();
ts4_word ts4_if_get_u32_lbl_8352C070_833E4608();
ts4_word ts4_set_u8_off200_83234298();
ts4_word ts4l_if_call_seq_u32_off0_831124C0();
ts4_word ts4l_if_get_u8_off10_83235500();
ts4_word ts4l_map_status_code_83228A88();
void ts4l_msg_ctor_2006_831239E0();
void ts4l_msg_ctor_2056_831240A0();
void ts4l_msg_ctor_83114C18();
void ts4l_msg_ctor_831239A8();
void ts4l_slice_bounds_832A1198();

/* Loader_DLL.xex 0x83115250: call_seq u32@lbl_8352C070, ts4l_msg_ctor_83114C18, fn_83109390, ts4_if_get_u32_lbl_8352C070_833E4608 */
ts4_word fn_83115250(ts4_word a0)
{
    struct { ts4_word loc50[8]; ts4_word loc70[8]; } frame;
    ts4_word t3;
    ts4_word t4;

    frame.loc70[4] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    ts4l_msg_ctor_83114C18((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc70[0]);
    t3 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
    t4 = frame.loc70[4];
    ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t4);
    return t3;
}

/* Loader_DLL.xex 0x83124920: call_seq u32@lbl_8352C070, ts4l_msg_ctor_831239A8, fn_83109390, ts4_if_get_u32_lbl_8352C070_833E4608 */
ts4_word fn_83124920(ts4_word a0)
{
    struct { ts4_word loc50[8]; ts4_word loc70[8]; } frame;
    ts4_word t3;
    ts4_word t4;

    frame.loc70[4] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    ts4l_msg_ctor_831239A8((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc70[0]);
    t3 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
    t4 = frame.loc70[4];
    ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t4);
    return t3;
}

/* Loader_DLL.xex 0x83124980: call_seq u32@lbl_8352C070, ts4l_msg_ctor_2006_831239E0, fn_83109390, ts4_if_get_u32_lbl_8352C070_833E4608 */
ts4_word fn_83124980(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[8]; ts4_word loc70[8]; } frame;
    ts4_word t3;
    ts4_word t4;

    frame.loc70[4] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    ts4l_msg_ctor_2006_831239E0((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)a1);
    t3 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
    t4 = frame.loc70[4];
    ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t4);
    return t3;
}

/* Loader_DLL.xex 0x83124F08: call_seq u32@lbl_8352C070, ts4l_msg_ctor_2056_831240A0, fn_83109390, ts4_if_get_u32_lbl_8352C070_833E4608 */
ts4_word fn_83124F08(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    struct { ts4_word loc50[6]; ts4_word loc68[4]; } frame;
    ts4_word t3;
    ts4_word t4;

    frame.loc68[3] = (ts4_word)(*(ts4_word *)lbl_8352C070);
    ts4l_msg_ctor_2056_831240A0((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)&frame.loc68[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    t3 = fn_83109390((ts4_word)a0, (ts4_word)(ts4_word)&frame.loc50[0]);
    t4 = frame.loc68[3];
    ts4_if_get_u32_lbl_8352C070_833E4608((ts4_word)t4);
    return t3;
}

/* Loader_DLL.xex 0x83126880: if_call_seq ts4_call_seq_fn_831235E8_831236B8, ts4_call_seq_fn_831235E8_83123678, ts4l_if_call_seq_u32_off0_831124C0, fn_83109520 */
ts4_word fn_83126880(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; ts4_word loc60[4]; ts4_word loc70[8]; } frame;
    ts4_word t5;
    ts4_word t6;

    if ((ts4_word)a0 == 2) {
        ts4_call_seq_fn_831235E8_83123678((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)a1, (ts4_word)a2);
    } else {
        ts4_call_seq_fn_831235E8_831236B8((ts4_word)(ts4_word)&frame.loc70[0], (ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)a1, (ts4_word)a2);
    }
    frame.loc50[0] = (ts4_word)0;
    ts4l_if_call_seq_u32_off0_831124C0((ts4_word)a1, (ts4_word)(ts4_word)&frame.loc50[0]);
    t5 = frame.loc50[0];
    t6 = fn_83109520((ts4_word)t5, (ts4_word)(ts4_word)&frame.loc70[0]);
    return t6;
}

/* Loader_DLL.xex 0x8322AFA0: loop_call_seq u32@0x238, fn_832341C8, u32@0x238, ts4_set_u8_off200_83234298, u32@0x4, u32@0x4 */
ts4_word fn_8322AFA0(ts4_word a0)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[1]; ts4_word loc5c[3]; } frame;
    ts4_word lv6;
    ts4_word p40;
    ts4_word p44;
    ts4_word p45;
    ts4_word p47;

    ts4_word t2;
    ts4_word t24;
    ts4_word t25;
    int t26;
    unsigned char t28;
    int t30;
    ts4_word t31;
    ts4_word t32;
    int t34;
    ts4_word t35;
    ts4_word t37;
    ts4_word t38;
    ts4_word t39;
    ts4_word t41;
    ts4_word t43;
    ts4_word t3;
    ts4_word t5;
    ts4_word t46;

    frame.loc58[0] = (ts4_word)0;
    frame.loc54[0] = (ts4_word)0;
    *(unsigned char *)((char *)frame.loc50 + 0) = (unsigned char)0;
    frame.loc5c[0] = (ts4_word)0;
    if ((ts4_word)a0 == 0) {
        p47 = (ts4_word)4;
    } else {
        t2 = fn_832341C8((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 568)), (ts4_word)(ts4_word)&frame.loc58[0], (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc50[0]);
        if ((ts4_word)t2 != (ts4_word)((2152726528) | 22)) {
            p44 = (ts4_word)t2;
            if ((int)t2 >= 0) {
                lv6 = (ts4_word)t2;
                do {
                    if ((int)lv6 < 0) {
                        t24 = ts4l_map_status_code_83228A88((ts4_word)lv6);
                        return t24;
                    }
                    t25 = frame.loc54[0];
                    t26 = *(ts4_word *)((char *)(ts4_word)(t25) + 4);
                    if ((int)t26 == 1 && (int)(*(ts4_word *)((char *)(ts4_word)(t25) + 32)) == 2) {
                        t28 = *(unsigned char *)((char *)(ts4_word)(t25) + 0);
                        t30 = fn_832341A0((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 572)), (ts4_word)t28, (ts4_word)(ts4_word)&frame.loc5c[0]);
                        if ((int)t30 < 0) {
                            t31 = ts4l_map_status_code_83228A88((ts4_word)t30);
                            return t31;
                        }
                        t32 = frame.loc5c[0];
                        t34 = ts4l_if_get_u8_off10_83235500((ts4_word)(*(ts4_word *)((char *)(ts4_word)(t32) + 0)));
                        if ((int)t34 < 0) {
                            t35 = ts4l_map_status_code_83228A88((ts4_word)t34);
                            return t35;
                        }
                    }
                    t37 = *(ts4_word *)((char *)(ts4_word)(a0) + 568);
                    t38 = frame.loc58[0];
                    t39 = fn_83234230((ts4_word)t37, (ts4_word)t38, (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc50[0]);
                    p40 = (ts4_word)t39;
                    lv6 = p40;
                } while ((ts4_word)p40 != (ts4_word)((2152726528) | 22));
                t41 = frame.loc58[0];
                t43 = ts4_set_u8_off200_83234298((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 568)), (ts4_word)t41);
                p44 = (ts4_word)t43;
            }
            p45 = (ts4_word)p44;
        } else {
            t3 = frame.loc58[0];
            t5 = ts4_set_u8_off200_83234298((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 568)), (ts4_word)t3);
            p45 = (ts4_word)t5;
        }
        t46 = ts4l_map_status_code_83228A88((ts4_word)p45);
        p47 = (ts4_word)t46;
    }
    return p47;
}

/* Loader_DLL.xex 0x83352030: call_seq ts4l_slice_bounds_832A1198, u32@0x54c8, fn_833AF180 */
ts4_word fn_83352030(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;

    ts4l_slice_bounds_832A1198((ts4_word)(a0 + 15984), (ts4_word)a2, (ts4_word)(ts4_word)&frame.loc54[0], (ts4_word)(ts4_word)&frame.loc50[0]);
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 21704);
    t3 = frame.loc50[0];
    t4 = frame.loc54[0];
    t5 = fn_833AF180((ts4_word)a0, (ts4_word)((((int)t2 * 2208) + a0) + 15984), (ts4_word)a1, (ts4_word)a2, (ts4_word)t4, (ts4_word)t3);
    return t5;
}
