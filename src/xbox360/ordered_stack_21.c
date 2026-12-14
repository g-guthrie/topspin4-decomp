/* Stack-sensitive call sequences. Keep adjacent fields in offset order. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;

extern char g_ts4_script_constants[];
extern char lbl_880291A4[];
extern char lbl_8803A308[];
extern char lbl_8803CB5C[];
extern char lbl_880410F0[];
extern char lbl_8804191C[];
extern char lbl_88041DC0[];
extern char lbl_88041DE0[];
extern char lbl_88041E00[];
extern char lbl_88042C14[];
extern char lbl_88042C28[];
extern char lbl_88042C38[];
extern char lbl_88049738[];
extern char lbl_8804974C[];
extern char lbl_88049758[];
extern char lbl_8804976C[];
extern char lbl_88049778[];
extern char lbl_88049784[];
extern char lbl_88049790[];
extern char lbl_880D19F0[];
extern char lbl_880F31D8[];
extern char lbl_88C2287C[];
extern char lbl_88CAD578[];
extern char lbl_88D45B38[];
void KeQuerySystemTime(ts4_word);
void RtlTimeToTimeFields(ts4_word, ts4_word);
ts4_word fn_882268D8();
ts4_word fn_882882A0();
ts4_word fn_8828A3B8();
ts4_word fn_882A9780();
ts4_word fn_882A98D0();
ts4_word fn_884664B0(ts4_word, ts4_word, ts4_word, ts4_word, float);
ts4_word fn_884DA4D8();
ts4_word fn_884DA650();
ts4_word fn_8857B048();
ts4_word fn_886FFB60(ts4_word, float);
ts4_word fn_88829550();
ts4_word fn_8894C3E0(ts4_word, float);
void lib3_adjuststack_8882DBA8();
ts4_word lib3_emptybuffer_8882DE88();
ts4_word lib3_lua_touserdata_88822230();
unsigned int ts4_crc32_cstr_seed_88608590(unsigned int, const unsigned char *);
ts4_word ts4_crt_nh_malloc_88565258();
void ts4_get_u32_lbl_88C2625C_884CEB30();
ts4_word ts4_get_u32_off0_88428980();
ts4_word ts4_get_u32_off0_88428988();
ts4_word ts4_get_u32_off0_884289A8();
ts4_word ts4_get_u32_off0_884289B8();
ts4_word ts4_get_u32_off0_88428A18();
ts4_word ts4_get_u32_off0_88428A28();
void ts4_get_u32_off0_88428B30();
ts4_word ts4_get_u32_off4_88426130();
ts4_word ts4_get_u32_off4_88428AC0();
ts4_word ts4_glue_registry_clear_889461A8();
ts4_word ts4_handle_forward_88150770();
ts4_word ts4_handle_release_881506A0();
ts4_word ts4_if_call_seq_fn_88423788_88432B70();
ts4_word ts4_if_call_seq_ts4_if_call_seq_u32_off4_88428890_884C5468();
ts4_word ts4_if_call_seq_u32_off4_88428890();
void ts4_init_object_885ED918();
ts4_word ts4_node_dispatch_default_88613350();
void ts4_ref_holder_dtor_owner_884DA7B0(ts4_word);
float ts4_rend_xdata_child_float_or_886F7E68();
void ts4_set_u32_off0_88428B20();
void ts4_tsu_cleanup_end();

/* Swing_DLL.xex 0x88431F08: if_call_seq ts4_get_u32_off0_88428B30, ts4_get_u32_off0_88428B30, lbl_88041E00, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off0_88428988, u32@0x0 */
ts4_word fn_88431F08(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[2]; ts4_word loc68[2]; ts4_word loc70[2]; ts4_word loc78[2]; ts4_word loc80[4]; } frame;
    ts4_word p16;
    ts4_word p18;

    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t7;
    unsigned char t8;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t15;

    ts4_get_u32_off0_88428B30((ts4_word)&frame.loc70[0], (ts4_word)a1);
    ts4_get_u32_off0_88428B30((ts4_word)&frame.loc60[0], (ts4_word)a0);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc68[0], (ts4_word)&frame.loc60[0], (ts4_word)lbl_88041E00);
    t4 = ts4_get_u32_off0_88428988((ts4_word)&frame.loc68[0], (ts4_word)0);
    t5 = *(ts4_word *)((char *)(ts4_word)(t4) + 0);
    t6 = *(ts4_word *)lbl_88CAD578;
    p18 = (ts4_word)t4;
    if ((ts4_word)t6 != 0) {
        t7 = ts4_if_call_seq_fn_88423788_88432B70((ts4_word)&frame.loc50[0], (ts4_word)t6, (ts4_word)t5, (ts4_word)lbl_88041DE0);
        t8 = *(unsigned char *)((char *)(ts4_word)(t7) + 0);
        p16 = (ts4_word)t7;
        if ((ts4_word)t8 == 0) {
            ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)&frame.loc70[0], (ts4_word)lbl_880410F0);
            t10 = ts4_get_u32_off0_88428980((ts4_word)&frame.loc58[0]);
            t11 = ts4_get_u32_off4_88428AC0((ts4_word)&frame.loc58[0]);
            t12 = ts4_get_u32_off4_88426130((ts4_word)t11);
            ts4_set_u32_off0_88428B20((ts4_word)&frame.loc78[0], (ts4_word)t10, (ts4_word)t12);
            ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc80[0], (ts4_word)&frame.loc78[0], (ts4_word)lbl_88041DC0);
            t15 = ts4_get_u32_off0_88428A28((ts4_word)&frame.loc80[0], (ts4_word)0);
            *(unsigned char *)((char *)(ts4_word)(t15) + 0) = (unsigned char)255;
            p16 = (ts4_word)t15;
        }
        p18 = (ts4_word)p16;
    }
    return p18;
}

/* Swing_DLL.xex 0x884333F0: if_call_seq lbl_88042C38, ts4_if_call_seq_u32_off4_88428890, lbl_88042C28, ts4_if_call_seq_u32_off4_88428890, ts4_get_u32_off0_88428988, ts4_get_u32_off0_88428988 */
ts4_word fn_884333F0(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[4]; } frame;
    ts4_word p11;

    ts4_word t3;
    ts4_word t4;
    ts4_word t8;
    unsigned char t9;
    ts4_word t10;

    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc50[0], (ts4_word)a0, (ts4_word)lbl_88042C38);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)a1, (ts4_word)lbl_88042C28);
    t3 = ts4_get_u32_off0_88428988((ts4_word)&frame.loc50[0], (ts4_word)0);
    t4 = ts4_get_u32_off0_88428988((ts4_word)&frame.loc58[0], (ts4_word)0);
    *(ts4_word *)((char *)(ts4_word)(t4) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t3) + 0));
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc60[0], (ts4_word)a0, (ts4_word)lbl_88042C14);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)a1, (ts4_word)lbl_8803CB5C);
    t8 = ts4_get_u32_off0_884289A8((ts4_word)&frame.loc60[0], (ts4_word)0);
    t9 = *(unsigned char *)((char *)(ts4_word)(t8) + 0);
    p11 = (ts4_word)t8;
    if ((ts4_word)t9 != 0) {
        t10 = ts4_get_u32_off0_88428A18((ts4_word)&frame.loc58[0], 0);
        *(unsigned char *)((char *)(ts4_word)(t10) + 0) = (unsigned char)1;
        p11 = (ts4_word)t10;
    }
    return p11;
}

/* Swing_DLL.xex 0x884366C0: call_seq lbl_88049790, lbl_88049784, ts4_if_call_seq_ts4_if_call_seq_u32_off4_88428890_884C5468, lbl_8804191C, lbl_88049778, ts4_if_call_seq_ts4_if_call_seq_u32_off4_88428890_884C5468 */
ts4_word fn_884366C0(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; ts4_word loc60[2]; } frame;
    ts4_word t5;
    float t6;
    float t7;
    float t8;
    ts4_word t9;
    ts4_word t12;
    float t14;
    ts4_word t15;

    ts4_if_call_seq_ts4_if_call_seq_u32_off4_88428890_884C5468((ts4_word)a0, (ts4_word)lbl_88049784, (ts4_word)a1, (ts4_word)lbl_88049790);
    ts4_if_call_seq_ts4_if_call_seq_u32_off4_88428890_884C5468((ts4_word)a0, (ts4_word)lbl_88049778, (ts4_word)a1, (ts4_word)lbl_8804191C);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc50[0], (ts4_word)a0, (ts4_word)lbl_8804976C);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)a1, (ts4_word)lbl_88049758);
    t5 = ts4_get_u32_off0_884289B8((ts4_word)&frame.loc50[0], (ts4_word)0);
    t6 = *(float *)((char *)(ts4_word)(t5) + 0);
    t7 = *(float *)lbl_880291A4;
    t8 = (t6 * t7);
    t9 = ts4_get_u32_off0_884289B8((ts4_word)&frame.loc58[0], (ts4_word)0, (ts4_word)t5);
    *(float *)((char *)(ts4_word)(t9) + 0) = t8;
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc60[0], (ts4_word)a0, (ts4_word)lbl_8804974C);
    ts4_if_call_seq_u32_off4_88428890((ts4_word)&frame.loc58[0], (ts4_word)a1, (ts4_word)lbl_88049738);
    t12 = ts4_get_u32_off0_884289B8((ts4_word)&frame.loc60[0], (ts4_word)0);
    t14 = ((*(float *)((char *)(ts4_word)(t12) + 0)) * t7);
    t15 = ts4_get_u32_off0_884289B8((ts4_word)&frame.loc58[0], (ts4_word)0);
    *(float *)((char *)(ts4_word)(t15) + 0) = t14;
    return t15;
}

/* Swing_DLL.xex 0x88442658: if_get u32@0x28, u32@0x0, u32@0x14, vcall, fn_884664B0, u8@0x0 */
ts4_word fn_88442658(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[128]; } frame;
    int t1;
    ts4_word t4;
    ts4_word t6;
    unsigned char t7;
    ts4_word t10;

    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 40);
    if ((int)t1 == 0) {
        return -1;
    }
    t4 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 20))))((ts4_word)a0, (ts4_word)0, (ts4_word)&frame.loc60[0]);
    t6 = fn_884664B0((ts4_word)&frame.loc50[0], (ts4_word)(t4 + 32), (ts4_word)(t4 + 48), (ts4_word)(t4 + 64), (*(float *)lbl_88C2287C));
    t7 = *(unsigned char *)((char *)(ts4_word)(t6) + 0);
    if ((ts4_word)t7 == 0) {
        return 0;
    }
    t10 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 12))))((ts4_word)a0, (ts4_word)0);
    return t10;
}

/* Swing_DLL.xex 0x884D7ED0: call_seq ts4_get_u32_lbl_88C2625C_884CEB30, fn_884DA650, ts4_init_object_885ED918, fn_884DA4D8, lbl_8803A308, ts4_ref_holder_dtor_owner_884DA7B0 */
void fn_884D7ED0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[4]; ts4_word loc60[4]; ts4_word loc70[4]; } frame;

    ts4_get_u32_lbl_88C2625C_884CEB30((ts4_word)&frame.loc50[0]);
    fn_884DA650((ts4_word)&frame.loc60[0], (ts4_word)&frame.loc50[0]);
    ts4_init_object_885ED918((ts4_word)&frame.loc70[0]);
    fn_884DA4D8((ts4_word)&frame.loc60[0], (ts4_word)&frame.loc70[0], (ts4_word)a0, (ts4_word)a1, (ts4_word)a2);
    frame.loc70[0] = (ts4_word)lbl_8803A308;
    ts4_ref_holder_dtor_owner_884DA7B0((ts4_word)&frame.loc60[0]);
}

/* Swing_DLL.xex 0x885820B0: call_seq KeQuerySystemTime, RtlTimeToTimeFields, u16@0x0, u16@0x2, u16@0x4, u16@0x6 */
void fn_885820B0(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[4]; } frame;
    unsigned short t3;
    unsigned short t4;
    unsigned short t5;
    unsigned short t6;
    unsigned short t7;
    unsigned short t8;
    unsigned short t9;
    unsigned short t10;

    KeQuerySystemTime((ts4_word)&frame.loc50[0]);
    RtlTimeToTimeFields((ts4_word)&frame.loc50[0], (ts4_word)&frame.loc60[0]);
    t3 = *(unsigned short *)((char *)frame.loc60 + 0);
    t4 = *(unsigned short *)((char *)frame.loc60 + 2);
    t5 = *(unsigned short *)((char *)frame.loc60 + 14);
    t6 = *(unsigned short *)((char *)frame.loc60 + 4);
    t7 = *(unsigned short *)((char *)frame.loc60 + 6);
    t8 = *(unsigned short *)((char *)frame.loc60 + 8);
    t9 = *(unsigned short *)((char *)frame.loc60 + 10);
    t10 = *(unsigned short *)((char *)frame.loc60 + 12);
    *(unsigned short *)((char *)(ts4_word)(a0) + 0) = (unsigned short)t3;
    *(unsigned short *)((char *)(ts4_word)(a0) + 2) = (unsigned short)t4;
    *(unsigned short *)((char *)(ts4_word)(a0) + 4) = (unsigned short)t5;
    *(unsigned short *)((char *)(ts4_word)(a0) + 6) = (unsigned short)t6;
    *(unsigned short *)((char *)(ts4_word)(a0) + 8) = (unsigned short)t7;
    *(unsigned short *)((char *)(ts4_word)(a0) + 10) = (unsigned short)t8;
    *(unsigned short *)((char *)(ts4_word)(a0) + 12) = (unsigned short)t9;
    *(unsigned short *)((char *)(ts4_word)(a0) + 14) = (unsigned short)t10;
}

/* Swing_DLL.xex 0x886FFD20: if_get ts4_handle_forward_88150770, u32@0x0, u32@0x30, vcall, u32@0x0, u32@0x24 */
ts4_word fn_886FFD20(ts4_args3 sp0)
{
    struct { ts4_word loc50[1]; ts4_word loc54[1]; ts4_word loc58[2]; ts4_word loc60[6]; } frame;
    ts4_word p17;
    ts4_word p20;

    ts4_word t2;
    ts4_word t3;
    ts4_word t6;
    ts4_word t7;
    ts4_word t8;
    ts4_word t13;
    ts4_word t16;
    ts4_word t11;
    ts4_word t19;

    frame.loc54[0] = (ts4_word)((2995453952) | 19127);
    ts4_handle_forward_88150770((ts4_word)&frame.loc60[0], (ts4_word)&sp0, (ts4_word)&frame.loc54[0]);
    t2 = frame.loc60[0];
    t3 = frame.loc60[1];
    t6 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t2) + 0))) + 48))))((ts4_word)t2, (ts4_word)t3, (ts4_word)7);
    t7 = frame.loc60[0];
    t8 = frame.loc60[1];
    if ((ts4_word)(t6 & 0xff) == 0) {
        frame.loc50[0] = (ts4_word)lbl_880F31D8;
        t13 = *(ts4_word *)((char *)(ts4_word)(t7) + 0);
        ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t13) + 56))))((ts4_word)t7, (ts4_word)&frame.loc60[0], (ts4_word)t8, (ts4_word)&frame.loc58[0], (ts4_word)4, (ts4_word)&frame.loc50[0], (ts4_word)t13, (ts4_word)lbl_880F31D8);
        t16 = frame.loc58[0];
        frame.loc50[0] = (ts4_word)lbl_880D19F0;
        p17 = (ts4_word)t16;
    } else {
        t11 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 0))) + 36))))((ts4_word)t7, (ts4_word)&frame.loc60[0], (ts4_word)t8, (ts4_word)4, (ts4_word)(t6 & 0xff));
        p17 = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(t11) + 0));
    }
    p20 = (ts4_word)p17;
    if ((ts4_word)p17 != 0) {
        t19 = fn_886FFB60((ts4_word)p17, (*(float *)((char *)(ts4_word)((ts4_word)g_ts4_script_constants) + 56)));
        p20 = (ts4_word)t19;
    }
    return p20;
}

/* Swing_DLL.xex 0x8871A280: get u32@0x0, u32@0x20, vcall, u32@0x0, u32@0x18, vcall */
ts4_word fn_8871A280(ts4_word a0, ts4_word a1)
{
    struct { ts4_word loc50[4]; ts4_word loc60[4]; ts4_word loc70[14]; } frame;
    ts4_word t3;
    ts4_word t4;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t10;
    ts4_word t11;
    ts4_word t12;
    ts4_word t13;

    t3 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 32))))((ts4_word)a0, (ts4_word)0);
    t4 = *(ts4_word *)((char *)(ts4_word)(a0) + 0);
    frame.loc50[0] = (ts4_word)1;
    ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)(t4) + 24))))((ts4_word)a0, (ts4_word)t3, (ts4_word)&frame.loc70[0], (ts4_word)&frame.loc50[0]);
    t7 = frame.loc70[2];
    t8 = frame.loc70[4];
    t9 = frame.loc70[8];
    t10 = frame.loc70[5];
    t11 = frame.loc70[0];
    frame.loc60[0] = (ts4_word)t7;
    frame.loc60[2] = (ts4_word)t8;
    frame.loc60[3] = (ts4_word)t9;
    frame.loc60[1] = (ts4_word)t10;
    t12 = ts4_crc32_cstr_seed_88608590(0, (const unsigned char *)t11);
    t13 = fn_882268D8((ts4_word)a1, (ts4_word)&frame.loc60[0], (ts4_word)t12);
    return t13;
}

/* Swing_DLL.xex 0x88832FE0: if_get u32@0x0, lib3_lua_touserdata_88822230, u32@0x0, fn_88829550, lib3_emptybuffer_8882DE88, lib3_adjuststack_8882DBA8 */
ts4_word fn_88832FE0(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[128]; ts4_word loc260[2]; } frame;
    ts4_word p11;

    ts4_word t2;
    ts4_word t5;
    int t7;
    ts4_word t10;
    ts4_word t13;

    t2 = lib3_lua_touserdata_88822230((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)1);
    fn_88829550((ts4_word)&frame.loc50[0], (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 0)), (ts4_word)2);
    t5 = frame.loc50[0];
    if ((int)(t5 - (ts4_word)&frame.loc60[0]) != 0 && (int)(frame.loc50[2]) == 0) {
        p11 = (ts4_word)t5;
        if ((ts4_word)t5 >= (ts4_word)&frame.loc260[0]) {
            t7 = lib3_emptybuffer_8882DE88((ts4_word)&frame.loc50[0]);
            if ((int)t7 != 0) {
                lib3_adjuststack_8882DBA8((ts4_word)&frame.loc50[0]);
            }
            t10 = frame.loc50[0];
            p11 = (ts4_word)t10;
        }
        *(unsigned char *)((char *)(ts4_word)(p11) + 0) = (unsigned char)0;
        t13 = frame.loc50[0];
        frame.loc50[0] = (ts4_word)(t13 + 1);
        ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t2) + 0))) + 12))))((ts4_word)t2, (ts4_word)&frame.loc60[0]);
    }
    return 0;
}

/* Swing_DLL.xex 0x8890CEA0: if_call_seq u32@lbl_88D45B38, ts4_node_dispatch_default_88613350, ts4_crt_nh_malloc_88565258, fn_882A9780, fn_8857B048, fn_882A98D0 */
ts4_word fn_8890CEA0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)
{
    struct { ts4_word loc70[1]; ts4_word loc74[1]; ts4_word loc78[1]; ts4_word loc7c[3]; } frame;
    ts4_word p4;

    ts4_word t1;
    ts4_word t3;
    ts4_word t2;
    ts4_word t5;
    ts4_word t6;
    ts4_word t9;
    ts4_word t10;

    t1 = *(ts4_word *)lbl_88D45B38;
    if ((ts4_word)t1 == 0) {
        t3 = ts4_crt_nh_malloc_88565258((ts4_word)52);
        p4 = (ts4_word)t3;
    } else {
        t2 = ts4_node_dispatch_default_88613350((ts4_word)t1, (ts4_word)52);
        p4 = (ts4_word)t2;
    }
    if ((ts4_word)p4 != 0) {
        t5 = fn_882A9780((ts4_word)a0, (ts4_word)a1, (ts4_word)1, (ts4_word)4, (ts4_word)((76546048) | 2), (ts4_word)0, (ts4_word)0, (ts4_word)-1, (ts4_word)0, (ts4_word)p4, (ts4_word)0, (ts4_word)0);
        t6 = fn_8857B048((ts4_word)((t5 + 4095) & 0xfffff000), (ts4_word)-1, (ts4_word)4096, (ts4_word)4);
        if ((ts4_word)t6 == 0) {
            ts4_tsu_cleanup_end((ts4_word)p4);
            return 0;
        }
        fn_882A98D0((ts4_word)p4, (ts4_word)t6);
        *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)a0;
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)p4;
        *(ts4_word *)((char *)(ts4_word)(a3) + 0) = (ts4_word)t6;
        *(ts4_word *)((char *)(ts4_word)(a5) + 0) = (ts4_word)((t5 + 4095) & 0xfffff000);
        fn_8828A3B8((ts4_word)p4, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)&frame.loc7c[0], (ts4_word)&frame.loc70[0], (ts4_word)&frame.loc78[0], (ts4_word)&frame.loc74[0]);
        t9 = frame.loc70[0];
        *(ts4_word *)((char *)(ts4_word)(a4) + 0) = (ts4_word)t9;
        t10 = *(ts4_word *)((char *)(ts4_word)(p4) + 48);
        fn_882882A0((ts4_word)p4, (ts4_word)((*(ts4_word *)((char *)(ts4_word)(p4) + 32)) & 0xfffff000), (ts4_word)(t10 & 0xfffff000));
        return 1;
    }
    return 0;
}

/* Swing_DLL.xex 0x8894C528: if_call_seq ts4_handle_release_881506A0, u32@0x0, ts4_handle_release_881506A0, u32@0x0, ts4_glue_registry_clear_889461A8, ts4_rend_xdata_child_float_or_886F7E68 */
ts4_word fn_8894C528(ts4_word a0, ts4_args3 sp1)
{
    struct { ts4_word loc50[1]; ts4_word loc54[3]; } frame;
    ts4_word t1;
    ts4_word t2;
    float t7;
    float t8;
    ts4_word t3;
    ts4_word t4;

    t1 = ts4_handle_release_881506A0((ts4_word)&frame.loc54[0], (ts4_word)&sp1);
    t2 = *(ts4_word *)((char *)(ts4_word)(t1) + 0);
    if ((ts4_word)t2 == (ts4_word)((1407582208) | 38502)) {
        (void)sp1.w[2];
        t7 = *(float *)g_ts4_script_constants;
        frame.loc50[0] = (ts4_word)((3334275072) | 28716);
        *(float *)((char *)frame.loc54 + 0) = t7;
        t8 = ts4_rend_xdata_child_float_or_886F7E68(sp1, (ts4_word)&frame.loc50[0], (ts4_word)&frame.loc54[0]);
        fn_8894C3E0((ts4_word)a0, t8);
        return 1;
    }
    t3 = ts4_handle_release_881506A0((ts4_word)&frame.loc54[0], (ts4_word)&sp1);
    t4 = *(ts4_word *)((char *)(ts4_word)(t3) + 0);
    if ((ts4_word)t4 == (ts4_word)((2346057728) | 33500)) {
        ts4_glue_registry_clear_889461A8((ts4_word)a0);
        return 1;
    }
    return 0;
}
