/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char fn_8891AF68[];
extern char fn_889219C8[];
extern char fn_88921AA8[];
extern char g_ts4_session_context[];
extern char lbl_8803A734[];
extern char lbl_8803AE14[];
extern char ts4_addr_lbl_88D3CD50_88921948[];
extern char ts4_call_88916F48_889170A8[];
extern char ts4_call_88921680_889219B8[];
extern char ts4_call_889216E0_88921A98[];
extern char ts4_if_get_u32_g_ts4_session_context_8891FE18[];
extern char ts4_session_field_getter_vcall8_8891B038[];
extern char ts4_session_field_getter_vcall8_8891FE98[];
extern char ts4_session_field_getter_vcall8_8891FEF8[];
extern char ts4_tailcall_fn_88921740_88921B80[];
ts4_word fn_88410AA0();
void ts4_vec_resize_val_88159370();

/* Swing_DLL.xex 0x88411B70: call_seq lbl_8803A734, u16@0x6, u32@0x0, u32@0x8, lbl_8803AE14, u32@0x8 */
ts4_word fn_88411B70(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8803A734;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 8));
    *(volatile float *)((char *)(ts4_word)(a0) + 12) = (*(float *)((char *)(ts4_word)(a1) + 12));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 16));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 20) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 20));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 24));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 28));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a1) + 32));
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_8803AE14;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 64) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 72) = (ts4_word)(2147483648);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 76) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 80) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 84) = (ts4_word)(2147483648);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 88) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 92) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 96) = (ts4_word)(2147483648);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 100) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 104) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 108) = (ts4_word)(2147483648);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 112) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 116) = (ts4_word)0;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 120) = (ts4_word)(2147483648);
    fn_88410AA0((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3);
    return a0;
}

/* Swing_DLL.xex 0x88921B98: loop_call_seq u32@g_ts4_session_context, u32@0x40, u32@0x8, u32@0x4, ts4_session_field_getter_vcall8_8891B038, ts4_call_88916F48_889170A8 */
void fn_88921B98(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    ts4_word lv33;
    ts4_word p34;
    ts4_word lv38;
    ts4_word p39;
    ts4_word loc50[4];
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;
    ts4_word t16;
    ts4_word t17;
    ts4_word t18;
    ts4_word t23;
    ts4_word t24;
    ts4_word t25;
    ts4_word t31;
    ts4_word t36;

    (void)a1;
    (void)a2;
    (void)a3;
    t1 = *(volatile ts4_word *)g_ts4_session_context;
    t2 = *(volatile ts4_word *)((char *)(ts4_word)(t1) + 64);
    t3 = *(volatile ts4_word *)((char *)(ts4_word)(t2) + 8);
    if ((ts4_word)t3 > 26) {
        t4 = *(volatile ts4_word *)((char *)(ts4_word)(t2) + 4);
        *(volatile ts4_word *)((char *)(ts4_word)(t4) + 416) = (ts4_word)(ts4_word)ts4_session_field_getter_vcall8_8891B038;
        *(volatile ts4_word *)((char *)(ts4_word)(t4) + 420) = (ts4_word)(ts4_word)ts4_call_88916F48_889170A8;
        *(volatile ts4_word *)((char *)(ts4_word)(t4) + 424) = (ts4_word)(ts4_word)fn_8891AF68;
        *(volatile ts4_word *)((char *)(ts4_word)(t4) + 428) = (ts4_word)a0;
    }
    t9 = *(volatile ts4_word *)((char *)(ts4_word)(t1) + 64);
    t10 = *(volatile ts4_word *)((char *)(ts4_word)(t9) + 8);
    if ((ts4_word)t10 > 28) {
        t11 = *(volatile ts4_word *)((char *)(ts4_word)(t9) + 4);
        *(volatile ts4_word *)((char *)(ts4_word)(t11) + 448) = (ts4_word)(ts4_word)ts4_session_field_getter_vcall8_8891FEF8;
        *(volatile ts4_word *)((char *)(ts4_word)(t11) + 452) = (ts4_word)(ts4_word)ts4_tailcall_fn_88921740_88921B80;
        *(volatile ts4_word *)((char *)(ts4_word)(t11) + 456) = (ts4_word)(ts4_word)fn_88921AA8;
        *(volatile ts4_word *)((char *)(ts4_word)(t11) + 460) = (ts4_word)a0;
    }
    t16 = *(volatile ts4_word *)((char *)(ts4_word)(t1) + 64);
    t17 = *(volatile ts4_word *)((char *)(ts4_word)(t16) + 8);
    if ((ts4_word)t17 > 29) {
        t18 = *(volatile ts4_word *)((char *)(ts4_word)(t16) + 4);
        *(volatile ts4_word *)((char *)(ts4_word)(t18) + 464) = (ts4_word)(ts4_word)ts4_session_field_getter_vcall8_8891FE98;
        *(volatile ts4_word *)((char *)(ts4_word)(t18) + 468) = (ts4_word)(ts4_word)ts4_call_889216E0_88921A98;
        *(volatile ts4_word *)((char *)(ts4_word)(t18) + 472) = (ts4_word)(ts4_word)fn_889219C8;
        *(volatile ts4_word *)((char *)(ts4_word)(t18) + 476) = (ts4_word)a0;
    }
    t23 = *(volatile ts4_word *)((char *)(ts4_word)(t1) + 64);
    t24 = *(volatile ts4_word *)((char *)(ts4_word)(t23) + 8);
    if ((ts4_word)t24 > 30) {
        t25 = *(volatile ts4_word *)((char *)(ts4_word)(t23) + 4);
        *(volatile ts4_word *)((char *)(ts4_word)(t25) + 480) = (ts4_word)(ts4_word)ts4_if_get_u32_g_ts4_session_context_8891FE18;
        *(volatile ts4_word *)((char *)(ts4_word)(t25) + 484) = (ts4_word)(ts4_word)ts4_call_88921680_889219B8;
        *(volatile ts4_word *)((char *)(ts4_word)(t25) + 488) = (ts4_word)(ts4_word)ts4_addr_lbl_88D3CD50_88921948;
        *(volatile ts4_word *)((char *)(ts4_word)(t25) + 492) = (ts4_word)a0;
    }
    loc50[0] = (ts4_word)0;
    ts4_vec_resize_val_88159370((ts4_word)(a0 + 8), (ts4_word)4, (ts4_word)(ts4_word)&loc50[0]);
    loc50[0] = (ts4_word)0;
    ts4_vec_resize_val_88159370((ts4_word)(a0 + 20), (ts4_word)4, (ts4_word)(ts4_word)&loc50[0]);
    t31 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 12);
    lv33 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 8));
    while ((ts4_word)lv33 != (ts4_word)t31) {
        *(volatile ts4_word *)((char *)(ts4_word)(lv33) + 0) = (ts4_word)0;
        p34 = (ts4_word)(lv33 + 4);
        lv33 = p34;
    }
    t36 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
    lv38 = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)((a0 + 20)) + 0));
    while ((ts4_word)lv38 != (ts4_word)t36) {
        *(volatile ts4_word *)((char *)(ts4_word)(lv38) + 0) = (ts4_word)0;
        p39 = (ts4_word)(lv38 + 4);
        lv38 = p39;
    }
}

/* Swing_DLL.xex 0x88944B40: if_get u32@0x4, u32@0x4, u32@0x0 */
ts4_word fn_88944B40(ts4_word a0, int a1, ts4_word a2, float f12, float f13)
{
    ts4_word p10;
    ts4_word t1;
    ts4_word t3;
    float t4;
    float t5;
    float t6;
    float t11;
    float t12;

    (void)f12;
    (void)f13;
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 4);
    if (((ts4_word)t1 != 0 && (int)a1 >= 0) && (int)a1 < (int)(*(ts4_word *)((char *)(ts4_word)(t1) + 4))) {
        t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 0);
        t4 = *(volatile float *)((char *)(ts4_word)((((a1 + (a1 << 1)) << 2) + t3)) + 0);
        t5 = *(volatile float *)((char *)(ts4_word)((((a1 + (a1 << 1)) << 2) + t3)) + 4);
        t6 = *(volatile float *)((char *)(ts4_word)((((a1 + (a1 << 1)) << 2) + t3)) + 8);
        *(volatile float *)((char *)(ts4_word)(a2) + 0) = t4;
        *(volatile float *)((char *)(ts4_word)(a2) + 4) = t5;
        *(volatile float *)((char *)(ts4_word)(a2) + 8) = t6;
        p10 = (ts4_word)1;
    } else {
        p10 = (ts4_word)0;
    }
    if ((ts4_word)(p10 & 0xff) != 0) {
        t11 = *(volatile float *)((char *)(ts4_word)(a2) + 8);
        t12 = *(volatile float *)((char *)(ts4_word)(a2) + 4);
        *(volatile float *)((char *)(ts4_word)(a2) + 4) = t11;
        *(volatile float *)((char *)(ts4_word)(a2) + 8) = t12;
        return 1;
    }
    return 0;
}
