/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (default.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char fn_82011760[];
extern char fn_82018618[];
extern char lbl_820005EC[];
extern char lbl_82000608[];
extern char lbl_82000F10[];
extern char lbl_820014E1[];
extern char lbl_820301F8[];
extern char lbl_82030630[];
extern char lbl_82030760[];
extern char lbl_82030780[];
extern char lbl_82030794[];
extern char lbl_82030920[];
extern char lbl_82030924[];
extern char lbl_82030DD8[];
ts4_word NtSetEvent();
ts4_word RtlEnterCriticalSection();
ts4_word RtlFreeAnsiString();
ts4_word RtlInitUnicodeString();
ts4_word RtlLeaveCriticalSection();
ts4_word RtlUnicodeStringToAnsiString();
ts4_word fn_820101A8();
ts4_word ts4d_tailcall_fn_820101A8_82010460();
ts4_word ts4d_if_call_seq_u8_off8_820104F0();
ts4_word ts4d_if_call_seq_u8_off8_82010578();
ts4_word fn_82010B18();
ts4_word fn_820115B8();
ts4_word fn_820118B0();
ts4_word fn_82011DE8();
ts4_word fn_82012488();
ts4_word ts4d_call_seq_lbl_82030DD8_820135B0();
ts4_word fn_82017AA8();
ts4_word ts4d_call_seq_RtlInitAnsiString_8201D798();
ts4_word fn_8201D828();
ts4_word fn_8201D840();
ts4_word ts4d_if_call_seq_u32_off0_82024218();
ts4_word fn_82027D10();

/* default.xex 0x820105D0: addr lbl_82000608, u32@0x0, ts4d_if_call_seq_u8_off8_82010578 */
ts4_word ts4d_addr_lbl_82000608_820105D0(ts4_word a0)
{
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_82000608;
    return ts4d_if_call_seq_u8_off8_82010578((ts4_word)a0);
}

/* default.xex 0x820105E0: if_call_seq lbl_82000608, u32@0x0, ts4d_if_call_seq_u8_off8_82010578, ts4d_tailcall_fn_820101A8_82010460 */
ts4_word ts4d_if_call_seq_lbl_82000608_820105E0(ts4_word a0, ts4_word a1)
{

    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_82000608;
    ts4d_if_call_seq_u8_off8_82010578((ts4_word)a0);
    if ((int)(a1 & 0x1) != 0) {
        ts4d_tailcall_fn_820101A8_82010460((ts4_word)a0);
    }
    return a0;
}

/* default.xex 0x82010638: if_call_seq ts4d_if_call_seq_u8_off8_82010578, ts4d_tailcall_fn_820101A8_82010460 */
ts4_word ts4d_if_call_seq_fn_82010578_82010638(ts4_word a0, ts4_word a1)
{

    ts4d_if_call_seq_u8_off8_82010578((ts4_word)a0);
    if ((int)(a1 & 0x1) != 0) {
        ts4d_tailcall_fn_820101A8_82010460((ts4_word)a0);
    }
    return a0;
}

/* default.xex 0x82010688: call_seq lbl_820005EC, u32@0x4, u32@0x0, u8@0x8, ts4d_if_call_seq_u8_off8_820104F0 */
ts4_word ts4d_call_seq_lbl_820005EC_82010688(ts4_word a0, ts4_word a1)
{
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_820005EC;
    *(unsigned char *)((char *)(ts4_word)(a0) + 8) = (unsigned char)0;
    ts4d_if_call_seq_u8_off8_820104F0((ts4_word)a0, (ts4_word)a1);
    return a0;
}

/* default.xex 0x820106D0: call_seq lbl_820005EC, u32@0x4, u32@0x0, u8@0x8, ts4d_if_call_seq_u8_off8_820104F0, lbl_82000608 */
ts4_word ts4d_call_seq_lbl_820005EC_820106D0(ts4_word a0, ts4_word a1)
{
    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_820005EC;
    *(unsigned char *)((char *)(ts4_word)(a0) + 8) = (unsigned char)0;
    ts4d_if_call_seq_u8_off8_820104F0((ts4_word)a0, (ts4_word)a1);
    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_82000608;
    return a0;
}

/* default.xex 0x82010C08: set u32@lbl_82030780 */
void ts4d_set_u32_lbl_82030780_82010C08(ts4_word a0)
{
    *(ts4_word *)lbl_82030780 = (ts4_word)a0;
    return;
}

/* default.xex 0x82011000: if_call_seq lbl_82000F10, u32@0x0, fn_82011DE8, ts4d_tailcall_fn_820101A8_82010460 */
ts4_word ts4d_if_call_seq_lbl_82000F10_82011000(ts4_word a0, ts4_word a1)
{

    *(ts4_word *)((char *)(ts4_word)(a0) + 0) = (ts4_word)(ts4_word)lbl_82000F10;
    fn_82011DE8((ts4_word)a0);
    if ((int)(a1 & 0x1) != 0) {
        ts4d_tailcall_fn_820101A8_82010460((ts4_word)a0);
    }
    return a0;
}

/* default.xex 0x820113C0: set u32@lbl_82030794 */
void ts4d_set_u32_lbl_82030794_820113C0(ts4_word a0)
{
    *(ts4_word *)lbl_82030794 = (ts4_word)a0;
    return;
}

/* default.xex 0x82011408: loop_call_seq lbl_820301F8, u32@0x0, u32@0x4, fn_820101A8, u32@0x0 */
ts4_word ts4d_loop_call_seq_lbl_820301F8_82011408(ts4_word a0)
{
    ts4_word lv1;
    ts4_word lv2;
    ts4_word p6;
    ts4_word p7;
    ts4_word p8;
    ts4_word t3;
    ts4_word t5;

    lv1 = (ts4_word)a0;
    lv2 = (ts4_word)(ts4_word)lbl_820301F8;
    do {
        t3 = *(ts4_word *)((char *)(ts4_word)(lv2) + 0);
        p6 = (ts4_word)t3;
        if ((ts4_word)t3 != 0 && (int)(*(ts4_word *)((char *)(ts4_word)(lv2) + 4)) != 1) {
            t5 = fn_820101A8((ts4_word)t3);
            *(ts4_word *)((char *)(ts4_word)(lv2) + 0) = (ts4_word)0;
            p6 = (ts4_word)t5;
        }
        p7 = (ts4_word)p6;
        p8 = (ts4_word)(lv2 + 8);
        lv1 = p7;
        lv2 = p8;
    } while ((int)p8 < (int)((ts4_word)lbl_820301F8 + 288));
    return lv1;
}

/* default.xex 0x82011478: addr lbl_820301F8, RtlLeaveCriticalSection */
ts4_word ts4d_addr_lbl_820301F8_82011478(ts4_word a0)
{
    return RtlLeaveCriticalSection((ts4_word)(*(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_820301F8)));
}

/* default.xex 0x820116F8: if_call_seq lbl_820301F8, fn_820115B8, fn_82010B18, RtlEnterCriticalSection */
ts4_word ts4d_if_call_seq_lbl_820301F8_820116F8(ts4_word a0)
{
    ts4_word t1;
    int t2;
    ts4_word t7;

    t1 = *(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_820301F8);
    if ((ts4_word)t1 == 0) {
        t2 = fn_820115B8((ts4_word)a0);
        if ((int)t2 == 0) {
            fn_82010B18((ts4_word)17);
        }
    }
    t7 = RtlEnterCriticalSection((ts4_word)(*(ts4_word *)((char *)(ts4_word)((a0 << 3)) + (ts4_word)lbl_820301F8)));
    return t7;
}

/* default.xex 0x820117B8: addr fn_82011760, u32@lbl_82030920 */
void ts4d_addr_fn_82011760_820117B8(void)
{
    *(ts4_word *)lbl_82030920 = (ts4_word)(ts4_word)fn_82011760;
    return;
}

/* default.xex 0x820117D0: set u32@lbl_82030924 */
void ts4d_set_u32_lbl_82030924_820117D0(ts4_word a0)
{
    *(ts4_word *)lbl_82030924 = (ts4_word)a0;
    return;
}

/* default.xex 0x820183E0: if_call_seq lbl_82030DD8, RtlEnterCriticalSection, u32@0x14, u32@0x20, u64@0x64, u32@0x24 */
ts4_word ts4d_if_call_seq_lbl_82030DD8_820183E0(ts4_word a0)
{
    ts4_word t2;
    ts4_word t3;
    ts4_u64 t4;
    ts4_word t6;
    ts4_word t7;
    ts4_word t9;
    ts4_word t12;
    ts4_word t13;
    ts4_u64 t14;
    ts4_word t16;
    ts4_word t22;

    RtlEnterCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 20);
    if ((ts4_word)(t2 & 0xc0000000) == (ts4_word)(3221225472)) {
        fn_82017AA8((ts4_word)a0);
    } else {
        t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
        t4 = *(ts4_u64 *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 100);
        *(ts4_u64 *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 100) = (ts4_u64)((*(ts4_word *)((char *)(ts4_word)(t3) + 36)) + t4);
        t6 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        t7 = *(ts4_word *)((char *)(ts4_word)(a0) + 44);
        *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t6) + 0))) + 12) = (ts4_word)t7;
        t9 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
        fn_82012488((ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82030DD8) + 12)), (ts4_word)t9);
        t12 = *(ts4_word *)((char *)(ts4_word)(a0) + 32);
        t13 = *(ts4_word *)((char *)(ts4_word)(a0) + 12);
        t14 = *(ts4_u64 *)((char *)(ts4_word)(t12) + 16);
        *(ts4_u64 *)((char *)(ts4_word)(a0) + 40) = (ts4_u64)t14;
        t16 = *(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t13) + 0))) + 8);
        if ((ts4_s64)t14 >= (ts4_s64)t16) {
            fn_82017AA8((ts4_word)a0);
        } else {
            *(ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)0;
            *(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)(ts4_word)fn_82018618;
            ts4d_call_seq_lbl_82030DD8_820135B0((ts4_word)a0);
        }
    }
    t22 = RtlLeaveCriticalSection((ts4_word)((ts4_word)lbl_82030DD8 + 16));
    return t22;
}

/* default.xex 0x8201D3F8: if_call_seq RtlInitUnicodeString, RtlUnicodeStringToAnsiString, lbl_820014E1, ts4d_call_seq_RtlInitAnsiString_8201D798, RtlFreeAnsiString */
ts4_word ts4d_if_call_seq_RtlInitUnicodeString_8201D3F8(ts4_word a0)
{
    ts4_word p6;
    ts4_word loc58[2];
    ts4_word loc50[2];
    int t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;

    RtlInitUnicodeString((ts4_word)(ts4_word)&loc58[0], (ts4_word)a0);
    t2 = RtlUnicodeStringToAnsiString((ts4_word)(ts4_word)&loc50[0], (ts4_word)(ts4_word)&loc58[0], (ts4_word)1);
    if ((int)t2 < 0) {
        loc50[1] = (ts4_word)(ts4_word)lbl_820014E1;
    }
    t3 = loc50[1];
    t4 = ts4d_call_seq_RtlInitAnsiString_8201D798((ts4_word)t3);
    p6 = (ts4_word)t4;
    if ((int)t2 >= 0) {
        t5 = RtlFreeAnsiString((ts4_word)(ts4_word)&loc50[0]);
        p6 = (ts4_word)t5;
    }
    return p6;
}

/* default.xex 0x8201D4E8: tailcall fn_8201D828 */
ts4_word ts4d_tailcall_fn_8201D828_8201D4E8(ts4_word a0)
{
    return fn_8201D828((ts4_word)a0);
}

/* default.xex 0x8201D908: tailcall fn_8201D840 */
ts4_word ts4d_tailcall_fn_8201D840_8201D908(ts4_word a0)
{
    return fn_8201D840((ts4_word)a0);
}

/* default.xex 0x82024290: if_call_seq ts4d_if_call_seq_u32_off0_82024218, u16@0xc, u16@0xe */
ts4_word ts4d_if_call_seq_fn_82024218_82024290(void)
{
    ts4_word p5;
    ts4_word loc50[4];
    ts4_word t1;
    ts4_word t2;
    unsigned short t3;

    t1 = ts4d_if_call_seq_u32_off0_82024218((ts4_word)(ts4_word)&loc50[0]);
    p5 = (ts4_word)0;
    if ((int)t1 >= 0) {
        t2 = loc50[0];
        t3 = *(unsigned short *)((char *)(ts4_word)(t2) + 12);
        p5 = (ts4_word)(((ts4_word)t3 << 16) | (*(unsigned short *)((char *)(ts4_word)(t2) + 14)));
    }
    return p5;
}

/* default.xex 0x820259C8: if_call_seq NtSetEvent, fn_8201D840 */
ts4_word ts4d_if_call_seq_NtSetEvent_820259C8(ts4_word a0)
{
    ts4_word p3;
    int t1;

    t1 = NtSetEvent((ts4_word)a0, (ts4_word)0);
    if ((int)t1 >= 0) {
        p3 = (ts4_word)1;
    } else {
        fn_8201D840((ts4_word)t1);
        p3 = (ts4_word)0;
    }
    return p3;
}

/* default.xex 0x82026260: get u16@0x0, u32@0x4, fn_82027D10 */
ts4_word ts4d_get_u16_off0_82026260(ts4_word a0)
{
    unsigned short t1;

    t1 = *(volatile unsigned short *)((char *)(ts4_word)(a0) + 0);
    return fn_82027D10((ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 4)), (ts4_word)t1);
}

/* default.xex 0x82027A58: if_get u32@lbl_82030630, u32@0x18, vcall */
ts4_word ts4d_if_get_u32_lbl_82030630_82027A58(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p5;
    ts4_word loc60[2];
    int t3;
    ts4_word t4;

    t3 = ((ts4_word (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))((*(volatile ts4_word *)((char *)(ts4_word)((*(volatile ts4_word *)lbl_82030630)) + 24))))((ts4_word)a0, (ts4_word)0, (ts4_word)0, (ts4_word)0, (ts4_word)(ts4_word)&loc60[0], (ts4_word)a1, (ts4_word)a2, (ts4_word)0, (ts4_word)0);
    p5 = (ts4_word)t3;
    if ((int)t3 >= 0) {
        t4 = loc60[0];
        p5 = (ts4_word)t4;
    }
    return p5;
}

/* default.xex 0x82027BA0: call_seq u32@0x38, u32@0x0, u32@0x8, u32@0x4, u32@0xc, u32@0x8 */
ts4_word ts4d_call_seq_u32_off38_82027BA0(ts4_word a0, ts4_word a1)
{
    ts4_word t11;

    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 56));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 4) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 8));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 8) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 12));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 12) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 16));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 16) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 20));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 20) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 24));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 24) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 28));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 28) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 40));
    *(volatile ts4_word *)((char *)(ts4_word)(a1) + 32) = (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 44));
    t11 = fn_820118B0((ts4_word)(a1 + 44), (ts4_word)(a0 + 64), (ts4_word)(*(volatile ts4_word *)((char *)(ts4_word)(a0) + 60)));
    *(volatile unsigned char *)((char *)(ts4_word)(((*(volatile ts4_word *)((char *)(ts4_word)(a0) + 60)) + a1)) + 44) = (unsigned char)0;
    *(volatile unsigned char *)((char *)(ts4_word)(a1) + 304) = (unsigned char)0;
    return t11;
}

/* default.xex 0x82029528: addr lbl_82030760, lbl_82000608, u32@lbl_82030760, ts4d_if_call_seq_u8_off8_82010578 */
ts4_word ts4d_addr_lbl_82030760_82029528(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    (void)a0;
    *(ts4_word *)lbl_82030760 = (ts4_word)(ts4_word)lbl_82000608;
    return ts4d_if_call_seq_u8_off8_82010578((ts4_word)(ts4_word)lbl_82030760, (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6);
}
