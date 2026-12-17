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

extern char lbl_88087EDC[];
extern char lbl_880E12D0[];
#ifndef _MSC_VER
#define memcpy ts4_host_memcpy
#endif
void *memcpy(void *, const void *, unsigned int);
ts4_word ts4_byte_string_assign_881A52D8();
ts4_word ts4_byte_string_assign_cstr_88181EF8();
ts4_word ts4_glue_handle_resolve_alt_88923458();
ts4_word ts4_if_call_seq_u32_lbl_88D45B38_88215860();
ts4_word ts4_if_set_u32_off0_8862C0E8();
ts4_word ts4_memset();
ts4_word ts4_sbuf_shrink_88185660();

/* Swing_DLL.xex 0x884A3F58: addr lbl_88087EDC, u16@0x6, u32@0x0, u32@0xc, u32@0x10, u32@0x14 */
void fn_884A3F58(int a0)
{
    *(volatile unsigned short *)(6 + (char *)(ts4_word)(a0)) = (unsigned short)1;
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_88087EDC;
    *(volatile ts4_word *)(12 + (char *)(ts4_word)(a0)) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)0;
    *(ts4_word *)(20 + (char *)(ts4_word)(a0)) = (ts4_word)(2147483648);
    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
    return;
}

/* Swing_DLL.xex 0x887900B0: loop_addr lbl_880E12D0, ts4_if_set_u32_off0_8862C0E8, ts4_glue_handle_resolve_alt_88923458, u32@0xc, u32@0x0, u32@0x4c */
void fn_887900B0(ts4_word a0)
{
    struct { ts4_word loc50[4]; ts4_word loc60[2]; ts4_word loc68[2]; ts4_word loc70[128]; ts4_word loc270[128]; ts4_word loc470[130]; } frame;
    ts4_word t522;
    ts4_word t422;
    ts4_word h1;
    ts4_word p10;
    ts4_word p11;
    int p35;
    ts4_word lv17;
    ts4_word lv12;
    ts4_word p19;

    ts4_word t8;
    ts4_word t7;
    ts4_word t4;
    ts4_word t18;
    ts4_word t21;
    ts4_word t22;

    ts4_if_set_u32_off0_8862C0E8((ts4_word)(ts4_word)&frame.loc50[0], (ts4_word)(ts4_word)lbl_880E12D0);
    t4 = *(ts4_word *)((char *)(ts4_word)((ts4_glue_handle_resolve_alt_88923458((ts4_word)(frame.loc50[2]), *(ts4_args3 *)&frame.loc50[0], (ts4_word)64))) + 12);
    t7 = ((ts4_word (*)(ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(t4) + 0))) + 76))))((ts4_word)t4, (ts4_word)0);
    p10 = (ts4_word)0;
    t8 = *(ts4_word *)((char *)(ts4_word)(t7) + 0);
    if ((int)t8 != -1) {
        p10 = (ts4_word)((((int)(*(ts4_word *)(4 + (char *)(ts4_word)(t7))) * 660) + t8) + t7);
    }
    p11 = (ts4_word)0;
    if ((int)t8 != -1) {
        p11 = (ts4_word)(t8 + t7);
    }
    if ((ts4_word)p10 != (ts4_word)p11) {
        lv12 = (ts4_word)p11;
        do {
            if ((*(unsigned char *)((char *)(ts4_word)(lv12) + 644))) {
                if ((ts4_word)p10 != (ts4_word)lv12 && (ts4_word)(*(ts4_word *)((char *)(ts4_word)(lv12) + 632)) != (ts4_word)((1225064448) | 60795)) {
                    ts4_memset((ts4_word)(ts4_word)&frame.loc270[0], (ts4_word)0, (ts4_word)512);
                    lv17 = (ts4_word)lv12;
                    do {
                        t18 = *(unsigned char *)((char *)(ts4_word)(lv17) + 0);
                        *(unsigned char *)(lv17 + (char *)(ts4_word)(((ts4_word)&frame.loc270[0] - lv12))) = (unsigned char)t18;
                        p19 = (ts4_word)(lv17 + 1);
                        lv17 = p19;
                    } while ((ts4_word)t18 != 0);
                    t422 = (*(ts4_word *)(16 + (char *)(ts4_word)(a0)));
                    t21 = ts4_if_call_seq_u32_lbl_88D45B38_88215860((ts4_word)t422);
                    t22 = *(ts4_word *)(640 + (char *)(ts4_word)(lv12));
                    memcpy(frame.loc68, frame.loc470, 512);
                    frame.loc60[0] = (ts4_word)(ts4_word)&frame.loc68[0];
                    *(unsigned char *)((char *)frame.loc68 + 0) = (unsigned char)0;
                    frame.loc60[1] = (ts4_word)(ts4_word)&frame.loc68[0];
                    frame.loc70[126] = (ts4_word)(ts4_word)&frame.loc70[0];
                    ts4_sbuf_shrink_88185660((ts4_word)(ts4_word)&frame.loc60[0]);
                    ts4_byte_string_assign_cstr_88181EF8((ts4_word)(ts4_word)&frame.loc60[0], (ts4_word)(ts4_word)&frame.loc270[0]);
                    ts4_byte_string_assign_881A52D8((ts4_word)(t21 + 32), (ts4_word)(ts4_word)&frame.loc60[0]);
                    h1 = *(ts4_word *)(0 + (char *)(ts4_word)(t21));
                    *(ts4_word *)((char *)(ts4_word)(t21) + 556) = (ts4_word)t22;
                    ((ts4_word (*)(ts4_word))(((((*(ts4_word *)((char *)(ts4_word)(h1) + 12)))))))((ts4_word)t21);
                    t522 = (*(ts4_word *)(0 + (char *)(ts4_word)(t21)));
                    ((ts4_word (*)(ts4_word, ts4_word))(((*(ts4_word *)((char *)(ts4_word)(t522) + 0)))))((ts4_word)t21, (ts4_word)1);
                    *(volatile ts4_word *)((char *)(ts4_word)(lv12) + 632) = (ts4_word)((3751936000) | 45041);
                    *(volatile unsigned char *)(646 + (char *)(ts4_word)(lv12)) = (unsigned char)0;
                }
                return;
            }
            p35 = (ts4_word)(lv12 + 660);
            lv12 = p35;
        } while ((ts4_word)p10 != (ts4_word)p35);
        return;
    }
    return;
}

/* Swing_DLL.xex 0x88923AB8: if_get u32@0x0, u32@0x8, u32@0xb8, u32@0x0, vcall, u32@0x8 */
void fn_88923AB8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    int t7;
    ts4_word h1;
    ts4_word t2;
    ts4_word t5;

    (void)h1;
    t2 = *(ts4_word *)(8 + (char *)(ts4_word)(a1));
    h1 = (ts4_word)((char *)(ts4_word)(a3) + 0);
    t5 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word))((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 0))) + 184))))((ts4_word)a0, (ts4_word)((*(volatile ts4_word *)((char *)(ts4_word)(a2) + 0))), (ts4_word)a1);
    if (t5) {
        *(ts4_word *)h1 = (ts4_word)t5;
        t7 = *(ts4_word *)((char *)(ts4_word)(t5) + 12);
        *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(t7) + 12)) + (*(ts4_word *)((char *)(ts4_word)(a1) + 4)));
        *(ts4_word *)((char *)(ts4_word)(a3) + 8) = (ts4_word)t2;
        return;
    }
    *(ts4_word *)(8 + (char *)(ts4_word)(a3)) = (ts4_word)0;
    *(volatile ts4_word *)h1 = (ts4_word)((*(ts4_word *)(12 + (char *)(ts4_word)(a0))) + 40);
    *(ts4_word *)((char *)(ts4_word)(a3) + 4) = (ts4_word)((983040) | 65535);
    return;
}
