/* Swing_DLL.xex. Contiguous fields reflect the stack offsets in the original. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;

extern char g_ts4_event_value[];
extern char g_ts4_script_constants[];
extern char lbl_8803A308[];
extern char lbl_8808C5A0[];
extern char lbl_880C1320[];
extern char lbl_880F1D4C[];
extern char lbl_88D45AD4[];
ts4_word fn_88290568();
void fn_88290718();
ts4_word fn_88322410();
ts4_word fn_88329680();
ts4_word fn_884CF9E8();
ts4_word fn_884CFAA0();
ts4_word fn_884CFBB8();
ts4_word fn_884D0158();
ts4_word fn_884D1388();
void fn_884D1418();
ts4_word fn_88736FB8();
ts4_word fn_887DBFD0();
ts4_word ts4_assign_formatted_text();
ts4_word ts4_crc32_cstr_seed_88608590();
void ts4_destroy_owned_object();
ts4_word ts4_forward_varargs_8856A2E0(ts4_word, ts4_word, ...);
ts4_word ts4_get_u32_off0_8816CD98();
ts4_word ts4_handle_forward_88150770();
ts4_word ts4_handle_fwd_slot6c_8860A988();
ts4_word ts4_if_get_u32_off0_88731478();
ts4_word ts4_init_range_and_run_service_88164ED0();
ts4_word ts4_string_assign_string_88150600();

/* Swing_DLL.xex 0x8830DC08: if_call_seq u32@0x0, u32@0x1c, u32@0x1c, fn_88329680, u32@0x20, u32@0x24 */
ts4_word fn_8830DC08(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[23]; ts4_word locac[14]; } frame;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t18;
    ts4_word t19;
    ts4_word t20;
    int t21;

    if ((ts4_word)a2 == 0) {
        return 37;
    }
    *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    if ((ts4_word)a1 == 0) {
        return 37;
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
    if ((ts4_word)(t2 & 0x4) != 0) {
        return 51;
    }
    frame.locac[2] = (ts4_word)0;
    frame.locac[0] = (ts4_word)&frame.locac[0];
    frame.locac[1] = (ts4_word)&frame.locac[0];
    fn_88329680((ts4_word)&frame.loc50[0], (ts4_word)a1);
    frame.locac[13] = (ts4_word)0;
    frame.locac[5] = (ts4_word)0;
    frame.locac[6] = (ts4_word)0;
    frame.locac[3] = (ts4_word)5;
    frame.locac[7] = (ts4_word)0;
    frame.locac[8] = (ts4_word)0;
    frame.locac[9] = (ts4_word)0;
    frame.locac[4] = (ts4_word)0;
    t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 32);
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 36);
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 40);
    t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 44);
    t8 = *(ts4_word *)((char *)(ts4_word)(a1) + 48);
    frame.loc50[8] = (ts4_word)t4;
    frame.loc50[9] = (ts4_word)t5;
    frame.loc50[10] = (ts4_word)t6;
    frame.loc50[11] = (ts4_word)t7;
    frame.loc50[12] = (ts4_word)t8;
    t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 21364);
    t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 52);
    t11 = *(ts4_word *)((char *)(ts4_word)(a1) + 56);
    t12 = *(ts4_word *)((char *)(ts4_word)(a1) + 60);
    t13 = *(ts4_word *)((char *)(ts4_word)(a1) + 64);
    t14 = *(ts4_word *)((char *)(ts4_word)(a1) + 68);
    t15 = *(ts4_word *)((char *)(ts4_word)(a1) + 72);
    t16 = *(ts4_word *)((char *)(ts4_word)(a1) + 76);
    t17 = *(ts4_word *)((char *)(ts4_word)(a1) + 80);
    t18 = *(ts4_word *)((char *)(ts4_word)(a1) + 84);
    t19 = *(ts4_word *)((char *)(ts4_word)(a1) + 88);
    t20 = *(ts4_word *)((char *)(ts4_word)(a0) + 4368);
    frame.loc50[13] = (ts4_word)t10;
    frame.loc50[14] = (ts4_word)t11;
    frame.loc50[15] = (ts4_word)t12;
    frame.loc50[16] = (ts4_word)t13;
    frame.loc50[17] = (ts4_word)t14;
    frame.loc50[18] = (ts4_word)t15;
    frame.loc50[19] = (ts4_word)t16;
    frame.loc50[20] = (ts4_word)t17;
    frame.loc50[21] = (ts4_word)t18;
    frame.loc50[22] = (ts4_word)t19;
    frame.locac[11] = (ts4_word)t20;
    t21 = fn_88322410((ts4_word)t9, (ts4_word)&frame.loc50[0], (ts4_word)a2);
    if ((int)t21 == 0) {
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a2) + 0))) + 20) = (ts4_word)a0;
    }
    return t21;
}

/* Swing_DLL.xex 0x8830DD50: if_call_seq u32@0x0, u32@0x1c, u32@0x1c, fn_88329680, u32@0x5374, u32@0x20 */
ts4_word fn_8830DD50(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    struct { ts4_word loc50[23]; ts4_word locac[14]; } frame;
    ts4_word t2;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t14;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t18;
    ts4_word t19;
    ts4_word t20;
    ts4_word t21;
    ts4_word t22;
    ts4_word t23;
    ts4_word t24;
    ts4_word t25;
    ts4_word t26;
    ts4_word t27;
    int t28;
    ts4_word t29;
    ts4_word t30;

    if ((ts4_word)a2 == 0) {
        return 37;
    }
    if ((ts4_word)(a3 & 0xff) != 0) {
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)0;
    }
    if ((ts4_word)a1 == 0) {
        return 37;
    }
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 28);
    if ((ts4_word)(t2 & 0x4) != 0) {
        return 51;
    }
    frame.locac[2] = (ts4_word)0;
    frame.locac[0] = (ts4_word)&frame.locac[0];
    frame.locac[1] = (ts4_word)&frame.locac[0];
    fn_88329680((ts4_word)&frame.loc50[0], (ts4_word)a1);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 21364);
    frame.locac[7] = (ts4_word)0;
    t5 = *(ts4_word *)((char *)(ts4_word)(a1) + 32);
    t6 = *(ts4_word *)((char *)(ts4_word)(a1) + 36);
    t7 = *(ts4_word *)((char *)(ts4_word)(a1) + 40);
    t8 = *(ts4_word *)((char *)(ts4_word)(a1) + 44);
    t9 = *(ts4_word *)((char *)(ts4_word)(a1) + 48);
    t10 = *(ts4_word *)((char *)(ts4_word)(a1) + 52);
    frame.loc50[8] = (ts4_word)t5;
    frame.loc50[9] = (ts4_word)t6;
    frame.loc50[10] = (ts4_word)t7;
    frame.loc50[11] = (ts4_word)t8;
    frame.loc50[12] = (ts4_word)t9;
    frame.loc50[13] = (ts4_word)t10;
    t11 = *(ts4_word *)((char *)(ts4_word)(a1) + 56);
    t12 = *(ts4_word *)((char *)(ts4_word)(a1) + 60);
    t13 = *(ts4_word *)((char *)(ts4_word)(a1) + 64);
    t14 = *(ts4_word *)((char *)(ts4_word)(a1) + 68);
    t15 = *(ts4_word *)((char *)(ts4_word)(a1) + 72);
    t16 = *(ts4_word *)((char *)(ts4_word)(a1) + 76);
    t17 = *(ts4_word *)((char *)(ts4_word)(a1) + 80);
    t18 = *(ts4_word *)((char *)(ts4_word)(a1) + 84);
    t19 = *(ts4_word *)((char *)(ts4_word)(a1) + 88);
    t20 = *(ts4_word *)((char *)(ts4_word)(a1) + 144);
    t21 = *(ts4_word *)((char *)(ts4_word)(a1) + 112);
    t22 = *(ts4_word *)((char *)(ts4_word)(a1) + 116);
    t23 = *(ts4_word *)((char *)(ts4_word)(a1) + 104);
    t24 = *(ts4_word *)((char *)(ts4_word)(a1) + 124);
    t25 = *(ts4_word *)((char *)(ts4_word)(a1) + 128);
    t26 = *(ts4_word *)((char *)(ts4_word)(a1) + 108);
    t27 = *(ts4_word *)((char *)(ts4_word)(a1) + 136);
    frame.loc50[14] = (ts4_word)t11;
    frame.loc50[15] = (ts4_word)t12;
    frame.loc50[16] = (ts4_word)t13;
    frame.loc50[17] = (ts4_word)t14;
    frame.loc50[18] = (ts4_word)t15;
    frame.loc50[19] = (ts4_word)t16;
    frame.loc50[20] = (ts4_word)t17;
    frame.loc50[21] = (ts4_word)t18;
    frame.loc50[22] = (ts4_word)t19;
    frame.locac[13] = (ts4_word)t20;
    frame.locac[5] = (ts4_word)t21;
    frame.locac[6] = (ts4_word)t22;
    frame.locac[3] = (ts4_word)t23;
    frame.locac[8] = (ts4_word)t24;
    frame.locac[9] = (ts4_word)t25;
    frame.locac[4] = (ts4_word)t26;
    frame.locac[11] = (ts4_word)t27;
    t28 = fn_88322410((ts4_word)t4, (ts4_word)&frame.loc50[0], (ts4_word)a2);
    if ((int)t28 == 0) {
        t29 = *(ts4_word *)((char *)(ts4_word)(a2) + 0);
        t30 = a0;
        *(ts4_word *)((char *)(ts4_word)(t29) + 20) = (ts4_word)t30;
    }
    return t28;
}

/* Swing_DLL.xex 0x884D1058: addr fn_884D1388, lbl_8808C5A0, u32@0x0, u32@0x20, vcall, fn_884CF9E8 */
ts4_word fn_884D1058(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[4]; ts4_word loc60[8]; ts4_word loc80[12]; } frame;
    ts4_word t121;
    ts4_word t4;
    ts4_word t6;
    ts4_word t9;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;
    ts4_word t17;
    ts4_word t19;
    ts4_word t21;

    fn_884D1388((ts4_word)&frame.loc60[0], (ts4_word)a2);
    *(volatile unsigned short *)((char *)frame.loc50 + 6) = (unsigned short)1;
    frame.loc50[2] = (ts4_word)a1;
    frame.loc50[0] = (ts4_word)lbl_8808C5A0;
    t4 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a1) + 0))) + 32))))((ts4_word)a1);
    frame.loc50[3] = (ts4_word)t4;
    frame.loc60[7] = (ts4_word)&frame.loc50[0];
    fn_884CF9E8((ts4_word)a0, (ts4_word)&frame.loc60[0]);
    t6 = frame.loc60[2];
    fn_884CFAA0((ts4_word)&frame.loc80[0], (ts4_word)(frame.loc60[7]), (ts4_word)a2, (ts4_word)t6);
    t9 = frame.loc50[0];
    t11 = ((ts4_word (*)(ts4_word))((*(ts4_word *)(32 + (char *)(ts4_word)(t9)))))((ts4_word)&frame.loc50[0]);
    t12 = frame.loc50[0];
    t13 = frame.loc60[2];
    t121 = (*(ts4_word *)((char *)(ts4_word)(t12) + 28));
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))(t121))((ts4_word)&frame.loc50[0], (ts4_word)(((t13 << 1) + t13) << 4), (ts4_word)1);
    fn_884D0158((ts4_word)a0, (ts4_word)&frame.loc60[0]);
    t17 = frame.loc50[0];
    t19 = ((ts4_word (*)(ts4_word))((*(ts4_word *)((char *)(ts4_word)(t17) + 32))))((ts4_word)&frame.loc50[0]);
    fn_884CFBB8((ts4_word)a0, (ts4_word)&frame.loc60[0], (ts4_word)t11);
    t21 = frame.loc50[0];
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t21) + 28))))((ts4_word)&frame.loc50[0], (ts4_word)t19, (ts4_word)0);
    frame.loc50[0] = (ts4_word)lbl_8803A308;
    fn_884D1418((ts4_word)&frame.loc60[0]);
    return 0;
}

/* Swing_DLL.xex 0x886F6FA8: if_call_seq u32@lbl_88D45AD4, g_ts4_script_constants, fn_88290568, u32@0x54, u32@0x20, fn_88290568 */
void fn_886F6FA8(int a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[26]; } frame;
    ts4_word p10;

    ts4_word t1;
    ts4_word t2;
    ts4_word t9;
    float t3;
    float t4;
    float t5;
    ts4_word t6;

    t1 = *(ts4_word *)lbl_88D45AD4;
    t2 = *(ts4_word *)((char *)(ts4_word)(t1) + ((65536) | 22304));
    if ((int)a0 != -1) {
        t9 = fn_88290568((ts4_word)t2, (ts4_word)201, (ts4_word)(((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t1) + 84))) + 32)) + (a0 << 7)) + 32), (ts4_word)6, (ts4_word)12288);
        frame.loc50[0] = (ts4_word)1;
        p10 = (ts4_word)t9;
    } else {
        t3 = *(float *)g_ts4_script_constants;
        t4 = *(float *)g_ts4_event_value;
        t5 = *(float *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 56);
        *(float *)((char *)frame.loc60 + 0) = t3;
        *(float *)((char *)frame.loc60 + 4) = t4;
        *(float *)((char *)frame.loc60 + 8) = t4;
        *(float *)((char *)frame.loc60 + 12) = t4;
        *(float *)((char *)frame.loc60 + 16) = t4;
        *(float *)((char *)frame.loc60 + 20) = t3;
        *(float *)((char *)frame.loc60 + 24) = t4;
        *(float *)((char *)frame.loc60 + 28) = t4;
        *(float *)((char *)frame.loc60 + 32) = t4;
        *(float *)((char *)frame.loc60 + 36) = t4;
        *(float *)((char *)frame.loc60 + 40) = t3;
        *(float *)((char *)frame.loc60 + 44) = t4;
        *(float *)((char *)frame.loc60 + 48) = t5;
        *(float *)((char *)frame.loc60 + 52) = t4;
        *(float *)((char *)frame.loc60 + 56) = t4;
        *(float *)((char *)frame.loc60 + 60) = t4;
        *(float *)((char *)frame.loc60 + 64) = t4;
        *(float *)((char *)frame.loc60 + 68) = t5;
        *(float *)((char *)frame.loc60 + 72) = t4;
        *(float *)((char *)frame.loc60 + 76) = t4;
        *(float *)((char *)frame.loc60 + 80) = t4;
        *(float *)((char *)frame.loc60 + 84) = t4;
        *(float *)((char *)frame.loc60 + 88) = t5;
        *(float *)((char *)frame.loc60 + 92) = t4;
        t6 = fn_88290568((ts4_word)t2, (ts4_word)201, (ts4_word)&frame.loc60[0], (ts4_word)6, (ts4_word)12288);
        frame.loc50[0] = (ts4_word)0;
        p10 = (ts4_word)t6;
    }
    fn_88290718((ts4_word)p10, (ts4_word)0, (ts4_word)&frame.loc50[0], (ts4_word)1);
}

/* Swing_DLL.xex 0x88708658: if_addr ts4_crc32_cstr_seed_88608590, ts4_handle_forward_88150770, lbl_880F1D4C, ts4_forward_varargs_8856A2E0, u32@0x0, u32@0x44 */
ts4_word fn_88708658(ts4_args3 sp0, ts4_word a2, ts4_word a3)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[2]; ts4_word loc60[4]; ts4_word loc70[6]; } frame;
    unsigned char b80;
    ts4_word p6;
    ts4_word p21;

    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t8;
    ts4_word t9;
    int t12;
    ts4_word t13;
    ts4_word t15;
    ts4_word t16;
    ts4_word t17;
    ts4_word t18;
    ts4_word t20;

    t1 = ts4_crc32_cstr_seed_88608590((ts4_word)0, (ts4_word)a3);
    frame.loc54[0] = (ts4_word)t1;
    t2 = ts4_handle_forward_88150770((ts4_word)&frame.loc60[0], (ts4_word)&sp0, (ts4_word)&frame.loc54[0]);
    t3 = frame.loc60[0];
    b80 = !((ts4_word)t3 != 0) || ((ts4_word)(frame.loc60[1]) == (ts4_word)((983040) | 65535));
    p6 = (ts4_word)b80;
    p21 = (ts4_word)t2;
    if ((ts4_word)(p6 & 0xff) == 0) {
        ts4_forward_varargs_8856A2E0((ts4_word)a2, (ts4_word)lbl_880F1D4C, (ts4_word)&frame.loc58[0]);
        t8 = frame.loc60[0];
        t9 = frame.loc60[1];
        t12 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t8) + 0))) + 68))))((ts4_word)t8, (ts4_word)&frame.loc60[0], (ts4_word)t9);
        if ((int)t12 == 4) {
            t13 = ts4_crc32_cstr_seed_88608590((ts4_word)0, (ts4_word)a3);
            frame.loc50[0] = (ts4_word)t13;
            ts4_handle_fwd_slot6c_8860A988((ts4_word)&sp0, (ts4_word)&frame.loc50[0]);
            t15 = ts4_init_range_and_run_service_88164ED0((ts4_word)&frame.loc70[0], (ts4_word)&sp0, (ts4_word)&frame.loc50[0]);
            t16 = *(volatile ts4_word *)((char *)(ts4_word)(t15) + 0);
            t17 = *(volatile ts4_word *)((char *)(ts4_word)(t15) + 4);
            t18 = *(volatile ts4_word *)((char *)(ts4_word)(t15) + 8);
            frame.loc60[0] = (ts4_word)t16;
            frame.loc60[1] = (ts4_word)t17;
            frame.loc60[2] = (ts4_word)t18;
        }
        t20 = ts4_get_u32_off0_8816CD98((ts4_word)&frame.loc60[0], (ts4_word)&frame.loc58[0]);
        p21 = (ts4_word)t20;
    }
    return p21;
}

/* Swing_DLL.xex 0x8873D0A0: call_seq u8@0x38, lbl_880C1320, ts4_assign_formatted_text, ts4_if_get_u32_off0_88731478, ts4_string_assign_string_88150600, ts4_destroy_owned_object */
ts4_word fn_8873D0A0(ts4_word a0, ts4_args3 sp1)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[2]; ts4_word loc60[4]; ts4_word loc70[4]; ts4_word loc80[4]; ts4_word loc90[6]; } frame;
    ts4_word t3;
    ts4_word t5;
    ts4_word t7;
    ts4_word t10;
    ts4_word t12;
    ts4_word t14;
    ts4_word t17;
    ts4_word t19;
    ts4_word t21;
    ts4_word t23;

    *(unsigned char *)((char *)(ts4_word)(a0) + 56) = (unsigned char)0;
    ts4_assign_formatted_text((ts4_word)&frame.loc60[0], (ts4_word)lbl_880C1320);
    (void)sp1.w[2];
    frame.loc50[0] = (ts4_word)((1530920960) | 11519);
    t3 = ts4_if_get_u32_off0_88731478((ts4_word)&frame.loc70[0], sp1, (ts4_word)&frame.loc50[0], (ts4_word)&frame.loc60[0]);
    ts4_string_assign_string_88150600((ts4_word)(a0 + 60), (ts4_word)t3);
    t5 = frame.loc70[0];
    ts4_destroy_owned_object((ts4_word)t5);
    t7 = frame.loc60[0];
    ts4_destroy_owned_object((ts4_word)t7);
    ts4_assign_formatted_text((ts4_word)&frame.loc60[0], (ts4_word)lbl_880C1320);
    frame.loc54[0] = (ts4_word)((3101556736) | 23015);
    t10 = ts4_if_get_u32_off0_88731478((ts4_word)&frame.loc80[0], sp1, (ts4_word)&frame.loc54[0], (ts4_word)&frame.loc60[0]);
    ts4_string_assign_string_88150600((ts4_word)(a0 + 84), (ts4_word)t10);
    t12 = frame.loc80[0];
    ts4_destroy_owned_object((ts4_word)t12);
    t14 = frame.loc60[0];
    ts4_destroy_owned_object((ts4_word)t14);
    ts4_assign_formatted_text((ts4_word)&frame.loc60[0], (ts4_word)lbl_880C1320);
    frame.loc58[0] = (ts4_word)((2097872896) | 41409);
    t17 = ts4_if_get_u32_off0_88731478((ts4_word)&frame.loc90[0], sp1, (ts4_word)&frame.loc58[0], (ts4_word)&frame.loc60[0]);
    ts4_string_assign_string_88150600((ts4_word)(a0 + 108), (ts4_word)t17);
    t19 = frame.loc90[0];
    ts4_destroy_owned_object((ts4_word)t19);
    t21 = frame.loc60[0];
    ts4_destroy_owned_object((ts4_word)t21);
    t23 = fn_88736FB8((ts4_word)a0, sp1);
    return t23;
}

/* Swing_DLL.xex 0x887DC1F0: call_seq u32@0x140, u64@0x138, u8@0x31e, u8@0x31d, fn_887DBFD0, u32@0x14c */
ts4_word fn_887DC1F0(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[4]; ts4_word loc70[4]; ts4_word loc80[4]; ts4_word loc90[4]; ts4_word loca0[4]; } frame;
    ts4_word t18;

    *(unsigned char *)((char *)(ts4_word)(a0) + 798) = (unsigned char)0;
    *(unsigned char *)((char *)(ts4_word)(a0) + 797) = (unsigned char)0;
    fn_887DBFD0((ts4_word)&frame.loc50[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 312), (ts4_word)0, (ts4_word)1);
    fn_887DBFD0((ts4_word)&frame.loc60[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 324), (ts4_word)0, (ts4_word)1);
    fn_887DBFD0((ts4_word)&frame.loc70[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 348), (ts4_word)0, (ts4_word)1);
    fn_887DBFD0((ts4_word)&frame.loc80[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 360), (ts4_word)0, (ts4_word)1);
    fn_887DBFD0((ts4_word)&frame.loc90[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 336), (ts4_word)0, (ts4_word)1);
    t18 = fn_887DBFD0((ts4_word)&frame.loca0[0], *(ts4_args3 *)((char *)(ts4_word)(a0) + 372), (ts4_word)0, (ts4_word)1);
    return t18;
}
