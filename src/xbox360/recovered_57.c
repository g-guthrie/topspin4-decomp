/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_88D459DC[];
ts4_word fn_88867C60();
ts4_word fn_8886DAB0();
ts4_word ts4_if_get_u32_lbl_88C32048_8857A1E0();
ts4_word ts4_init_mode_record_887EA830();

/* Swing_DLL.xex 0x887A48C8: if_call_seq u32@0x18, u32@lbl_88D459DC, ts4_init_mode_record_887EA830, u32@0x10, u32@0x20, fn_88867C60 */
ts4_word fn_887A48C8(ts4_word a0)
{
    ts4_word p11;
    ts4_word p12;
    ts4_word p16;
    ts4_word loc50[6];
    ts4_word t1;
    int t3;
    ts4_word t5;
    ts4_word t7;
    ts4_word t8;
    ts4_word t10;
    ts4_word t14;

    *(ts4_word *)(24 + (char *)(ts4_word)(a0)) = (ts4_word)((3751936000) | 45041);
    t1 = *(ts4_word *)lbl_88D459DC;
    ts4_init_mode_record_887EA830((ts4_word)(ts4_word)&loc50[0], (ts4_word)1);
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
    t5 = fn_88867C60((ts4_word)t1, (ts4_word)(ts4_word)&loc50[0], (ts4_word)t3, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32)));
    if ((ts4_word)(t5 & 0xff) == 1) {
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 16);
        t8 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 36);
        t10 = fn_8886DAB0((ts4_word)t1, (ts4_word)t7, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 32)), (ts4_word)t8, (ts4_word)0, (ts4_word)(t5 & 0xff));
        p11 = (ts4_word)((0 != ((t10 & 0xff) + -1)) ? 4 : 0);
        p12 = (ts4_word)t10;
    } else {
        p11 = (ts4_word)(loc50[1]);
        p12 = (ts4_word)t5;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 40) = (ts4_word)p11;
    p16 = (ts4_word)p12;
    if ((ts4_word)(*(unsigned char *)((char *)loc50 + 1)) == 1) {
        t14 = loc50[2];
        p16 = (ts4_word)(ts4_if_get_u32_lbl_88C32048_8857A1E0((ts4_word)t14));
    }
    return p16;
}
