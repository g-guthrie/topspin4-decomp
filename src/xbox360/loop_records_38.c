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
void __emit(unsigned int opcode);
#ifdef _MSC_VER
#pragma intrinsic(__emit)
#endif

extern char lbl_88D45A60[];
ts4_word fn_88296528();
ts4_word fn_8857ACB8();
ts4_word fn_88627EC0();
ts4_word fn_888E4560();
void ts4_destroy_owned_object();
ts4_word ts4_find_service();
ts4_word ts4_glue_handle_resolve_88923530();
ts4_word ts4_handle_forward_88150770();
ts4_word ts4_if_get_u32_off0_8841AD18();
ts4_word ts4_if_set_u32_off0_8862C0E8();
ts4_word ts4_pool_str8_ctor_8816D1A8();
void ts4_reltbl_resolve_services_888C5250();
void ts4_reltbl_store_computed_byte_888F5650();
ts4_word ts4_text_assign_xref_88176E18();

/* Swing_DLL.xex 0x8830B458: if_call_seq u32@0x18, u32@0x0, u32@0x20, u32@0x40, fn_8857ACB8, u32@0x0 */
ts4_word fn_8830B458(ts4_word a0, ts4_word a1)
{
    int t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;

    if ((ts4_word)a1 != 0) {
        t1 = *(ts4_word *)((char *)(ts4_word)(a1) + 24);
        if ((int)t1 <= 8 && (int)t1 >= 0) {
            t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 0);
            t3 = *(ts4_word *)((char *)(ts4_word)(a1) + 32);
            t4 = *(ts4_word *)((char *)(ts4_word)(a1) + 64);
            fn_8857ACB8((ts4_word)a1, (ts4_word)(a0 + 21640), (ts4_word)t2);
            *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)t2;
            *(ts4_word *)((char *)(ts4_word)(a1) + 32) = (ts4_word)t3;
            *(ts4_word *)((char *)(ts4_word)(a1) + 64) = (ts4_word)t4;
            return 0;
        }
        return 37;
    }
    return 37;
}

/* Swing_DLL.xex 0x884DCFA8: loop_call_seq ts4_if_get_u32_off0_8841AD18, u8@0x0, ts4_if_get_u32_off0_8841AD18, u8@0x0 */
ts4_word fn_884DCFA8(ts4_word stream, ts4_word token)
{
    unsigned char space;
    ts4_word lv1;
    ts4_word p4;
    ts4_word p5;
    ts4_word lv7;
    ts4_word cursor;
    ts4_word p11;
    ts4_word p12;
    ts4_word p14;
    int ch;
    unsigned char t6;
    ts4_word lastRead;
    unsigned char nextByte;

    lv1 = (ts4_word)stream;
    do {
        ch = ts4_if_get_u32_off0_8841AD18((ts4_word)stream);
        space = (unsigned char)(!(((int)ch != 32 && (int)ch != 9) && (int)ch != 10) || ((int)ch == 13));
        p4 = (ts4_word)space;
        p5 = (ts4_word)ch;
        lv1 = p5;
    } while ((int)((signed char)p4) != 0);
    t6 = *(unsigned char *)((char *)(ts4_word)((token + 1)) + 0);
    p14 = (ts4_word)lv1;
    if ((ts4_word)t6 != 0) {
        lv7 = (ts4_word)lv1;
        cursor = (ts4_word)(token + 1);
        do {
            lastRead = ts4_if_get_u32_off0_8841AD18((ts4_word)stream);
            nextByte = *(unsigned char *)((char *)(ts4_word)((cursor + 1)) + 0);
            p11 = (ts4_word)lastRead;
            p12 = (ts4_word)(cursor + 1);
            lv7 = p11;
            cursor = p12;
        } while ((ts4_word)nextByte != 0);
        p14 = (ts4_word)lv7;
    }
    return p14;
}

/* Swing_DLL.xex 0x887AE3D0: if_call_seq u32@0x1bc, fn_88296528, u8@0x1f8, u32@lbl_88D45A60, u8@0x1f9, u32@0x1bc */
ts4_word fn_887AE3D0(ts4_word a0)
{
    ts4_word t2;
    unsigned char t3;
    ts4_word t6;

    t2 = fn_88296528((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 444)));
    t3 = *(unsigned char *)((char *)(ts4_word)(a0) + 504);
    if ((ts4_word)t3 == 0 && (ts4_word)(*(unsigned char *)((char *)(ts4_word)((*(ts4_word *)lbl_88D45A60)) + 505)) != 0) {
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 444);
        __emit(0x7C0006AC);  /* PowerPC eieio barrier. */
        *(ts4_word *)((char *)(ts4_word)(t6) + 10888) = (ts4_word)0;
    }
    return t2;
}

/* Swing_DLL.xex 0x88881D70: call_seq ts4_pool_str8_ctor_8816D1A8, ts4_handle_forward_88150770, ts4_text_assign_xref_88176E18, ts4_if_set_u32_off0_8862C0E8, u32@0x20, u32@0x24 */
void fn_88881D70(ts4_word a0, ts4_args3 sp1)
{
    ts4_word loc68[3];
    ts4_word loc50[2];
    ts4_word loc78[3];
    ts4_word loc58[3];
    ts4_word t5;
    ts4_word t7;
    ts4_word t8;
    ts4_word t9;
    ts4_word t12;
    ts4_word t13;

    ts4_pool_str8_ctor_8816D1A8((ts4_word)(ts4_word)&loc68[0]);
    loc50[0] = (ts4_word)((390397952) | 28651);
    ts4_handle_forward_88150770((ts4_word)(ts4_word)&loc78[0], (ts4_word)(ts4_word)&sp1, (ts4_word)(ts4_word)&loc50[0]);
    (void)loc78[2];
    ts4_text_assign_xref_88176E18((ts4_word)(ts4_word)&loc68[0], *(ts4_args3 *)&loc78[0]);
    t5 = loc68[0];
    ts4_if_set_u32_off0_8862C0E8((ts4_word)(ts4_word)&loc58[0], (ts4_word)t5);
    t7 = loc58[0];
    t8 = loc58[1];
    t9 = loc58[2];
    (void)sp1.w[2];
    *(ts4_word *)((char *)(ts4_word)(a0) + 32) = (ts4_word)t7;
    *(ts4_word *)((char *)(ts4_word)(a0) + 36) = (ts4_word)t8;
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)t9;
    fn_88627EC0((ts4_word)a0, sp1, (ts4_word)t9, (ts4_word)t8, (ts4_word)t7);
    t12 = ts4_find_service((ts4_word)((3523674112) | 52023));
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)t12;
    t13 = loc68[0];
    ts4_destroy_owned_object((ts4_word)t13);
}

/* Swing_DLL.xex 0x888FA0F8: get fn_88627EC0, ts4_handle_forward_88150770, u32@0x0, u32@0x50, vcall, ts4_if_set_u32_off0_8862C0E8 */
void fn_888FA0F8(ts4_word a0, ts4_args3 sp1)
{
    ts4_word loc50[2];
    ts4_word loc58[3];
    ts4_word loc68[3];
    ts4_word t4;
    ts4_word t5;
    ts4_word t8;
    ts4_word t10;
    ts4_word t11;

    (void)sp1.w[2];
    fn_88627EC0((ts4_word)a0, sp1);
    loc50[0] = (ts4_word)((1117454336) | 21513);
    ts4_handle_forward_88150770((ts4_word)(ts4_word)&loc58[0], (ts4_word)(ts4_word)&sp1, (ts4_word)(ts4_word)&loc50[0]);
    t4 = loc58[0];
    t5 = loc58[1];
    t8 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t4) + 0))) + 80))))((ts4_word)t4, (ts4_word)(ts4_word)&loc58[0], (ts4_word)t5, (ts4_word)1);
    ts4_if_set_u32_off0_8862C0E8((ts4_word)(ts4_word)&loc68[0], (ts4_word)t8);
    t10 = loc68[2];
    t11 = ts4_glue_handle_resolve_88923530((ts4_word)t10, *(ts4_args3 *)&loc68[0], (ts4_word)((2461138944) | 43652));
    *(ts4_word *)((char *)(ts4_word)(a0) + 28) = (ts4_word)t11;
    fn_888E4560((ts4_word)a0);
    ts4_reltbl_resolve_services_888C5250((ts4_word)a0);
    ts4_reltbl_store_computed_byte_888F5650((ts4_word)a0);
}
