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

ts4_word ts4d_if_get_u32_lbl_82031240_82029038(void);
extern char fn_820292B8[];
ts4_word ts4d_addr_lbl_82031248_82029518(void);
extern char lbl_82002CA8[];
extern char lbl_82030730[];
extern char lbl_82031240[];
extern char lbl_82031248[];
ts4_word fn_82010008();
ts4_word fn_82010438();
ts4_word ts4d_tailcall_fn_820101A8_82010460();
ts4_word ts4d_if_call_seq_XexUnloadImage_82012398();
ts4_word fn_820123D0();
ts4_word ts4d_if_call_seq_XexLoadImage_82012440();
ts4_word fn_82014EE8();
ts4_word ts4d_get_u32_import_KeTimeStampBundle_820196D8();
ts4_word ts4d_tailcall_fn_8201D878_82019A98();
ts4_word ts4d_if_addr_lbl_82031248_82029418();

/* default.xex 0x8201F438: if_set u32@0x88, u32@0xd0, u32@0xd4, vcall, u32@0xd0 */
ts4_word ts4d_if_set_u32_off88_8201F438(ts4_word a0, int a1)
{
    ts4_word p5;
    ts4_word p6;
    ts4_word t1;
    ts4_word t3;

    *(volatile ts4_word *)((char *)(ts4_word)(a0) + 136) = (ts4_word)a1;
    p6 = (ts4_word)a0;
    if ((int)a1 < 0) {
        t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 208);
        p5 = (ts4_word)a0;
        if ((ts4_word)t1 != 0) {
            t3 = ((ts4_word (*)(ts4_word))(t1))((ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 212)));
            *(volatile ts4_word *)((char *)(ts4_word)(a0) + 208) = (ts4_word)0;
            p5 = (ts4_word)t3;
        }
        p6 = (ts4_word)p5;
    }
    return p6;
}

/* default.xex 0x82028260: if_get u32@0x18, u32@0x18, u8@0x9, fn_820123D0, fn_820123D0, fn_820123D0 */
ts4_word ts4d_if_get_u32_off18_82028260(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;

    t1 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 24);
    *(ts4_word *)((char *)(ts4_word)(a0) + 24) = (ts4_word)0;
    *(unsigned char *)((char *)(ts4_word)(a0) + 9) = (unsigned char)1;
    if ((ts4_word)t1 == 0) {
        ts4d_tailcall_fn_8201D878_82019A98();
        return 0;
    }
    t2 = fn_820123D0((ts4_word)t1, (ts4_word)1);
    t3 = fn_820123D0((ts4_word)t1, (ts4_word)2);
    t4 = fn_820123D0((ts4_word)t1, (ts4_word)3);
    if (((ts4_word)t3 != 0 && (ts4_word)t2 != 0) && (ts4_word)t4 != 0) {
        ((ts4_word (*)(ts4_word))(t2))((ts4_word)a0);
        ((ts4_word (*)(ts4_word))(t3))((ts4_word)a0);
        ((ts4_word (*)(ts4_word))(t4))((ts4_word)0);
        ts4d_if_call_seq_XexUnloadImage_82012398((ts4_word)t1);
        return 1;
    }
    ts4d_if_call_seq_XexUnloadImage_82012398((ts4_word)t1);
    return 0;
}

/* default.xex 0x82028F80: if_call_seq ts4d_get_u32_import_KeTimeStampBundle_820196D8, u32@lbl_82030730 */
ts4_word ts4d_if_call_seq_fn_820196D8_82028F80(void)
{
    ts4_word t1;
    ts4_word t2;

    t1 = ts4d_get_u32_import_KeTimeStampBundle_820196D8();
    t2 = *(volatile ts4_word *)lbl_82030730;
    if ((int)t2 != -1 && (ts4_word)t1 >= (ts4_word)t2) {
        return 100;
    }
    return ((2147483648) | 200);
}

/* default.xex 0x82028FD8: tailcall fn_82014EE8 */
ts4_word ts4d_tailcall_fn_82014EE8_82028FD8(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5, ts4_word a6)
{
    return fn_82014EE8((ts4_word)(((a0 & 0xff) == 0) + 1), (ts4_word)a1, (ts4_word)a2, (ts4_word)a3, (ts4_word)a4, (ts4_word)a5, (ts4_word)a6);
}

/* default.xex 0x82029038: if_get u32@lbl_82031240, fn_820123D0, vcall, u32@lbl_82031240, ts4d_if_call_seq_XexUnloadImage_82012398, u32@lbl_82031240 */
ts4_word ts4d_if_get_u32_lbl_82031240_82029038(void)
{
    ts4_word p7;
    ts4_word t1;
    ts4_word t2;
    ts4_word t6;
    ts4_word t8;

    t1 = *(ts4_word *)lbl_82031240;
    p7 = (ts4_word)t1;
    if ((ts4_word)t1 != 0) {
        t2 = fn_820123D0((ts4_word)t1, (ts4_word)3);
        if ((ts4_word)t2 != 0) {
            ((ts4_word (*)(ts4_word))(t2))((ts4_word)0);
        }
        t6 = ts4d_if_call_seq_XexUnloadImage_82012398((ts4_word)(*(ts4_word *)lbl_82031240));
        *(volatile ts4_word *)lbl_82031240 = (ts4_word)0;
        p7 = (ts4_word)t6;
    }
    t8 = ts4d_tailcall_fn_8201D878_82019A98((ts4_word)p7);
    return t8;
}

/* default.xex 0x82029358: if_addr lbl_82002CA8, ts4d_if_call_seq_XexLoadImage_82012440, u32@lbl_82031240, fn_820123D0, u32@lbl_82031240, fn_820123D0 */
ts4_word ts4d_if_addr_lbl_82002CA8_82029358(ts4_word a0)
{
    ts4_word t1;
    ts4_word t2;
    ts4_word t4;
    unsigned char t9;

    t1 = ts4d_if_call_seq_XexLoadImage_82012440((ts4_word)(ts4_word)lbl_82002CA8);
    *(volatile ts4_word *)lbl_82031240 = (ts4_word)t1;
    if ((ts4_word)t1 != 0) {
        t2 = fn_820123D0((ts4_word)t1, (ts4_word)1);
        t4 = fn_820123D0((ts4_word)(*(ts4_word *)lbl_82031240), (ts4_word)2);
        if ((ts4_word)t4 != 0 && (ts4_word)t2 != 0) {
            ((ts4_word (*)(ts4_word))(t2))((ts4_word)a0);
            ((ts4_word (*)(ts4_word))(t4))((ts4_word)a0);
            t9 = *(unsigned char *)((char *)(ts4_word)(a0) + 0);
            *(volatile ts4_word *)((char *)(ts4_word)(a0) + 10976) = (ts4_word)(ts4_word)ts4d_if_get_u32_lbl_82031240_82029038;
            if ((ts4_word)t9 != 0) {
                *(volatile ts4_word *)((char *)(ts4_word)(a0) + 10980) = (ts4_word)(ts4_word)fn_820292B8;
                return 1;
            }
            return 0;
        }
        ts4d_if_call_seq_XexUnloadImage_82012398((ts4_word)(*(ts4_word *)lbl_82031240));
        *(volatile ts4_word *)lbl_82031240 = (ts4_word)0;
        return 0;
    }
    return 0;
}

/* default.xex 0x820294E0: tailcall ts4d_if_addr_lbl_82031248_82029418 */
ts4_word ts4d_tailcall_fn_82029418_820294E0(ts4_word a0)
{
    return ts4d_if_addr_lbl_82031248_82029418((ts4_word)a0);
}

/* default.xex 0x820294E8: call_seq fn_82010008, ts4d_addr_lbl_82031248_82029518, fn_82010438 */
ts4_word ts4d_call_seq_fn_82010008_820294E8(void)
{
    ts4_word t2;

    fn_82010008();
    t2 = fn_82010438((ts4_word)(ts4_word)ts4d_addr_lbl_82031248_82029518);
    return t2;
}

/* default.xex 0x82029518: addr lbl_82031248, u32@0x1c, ts4d_tailcall_fn_820101A8_82010460 */
ts4_word ts4d_addr_lbl_82031248_82029518(void)
{
    return ts4d_tailcall_fn_820101A8_82010460((ts4_word)(*(ts4_word *)((char *)(ts4_word)((ts4_word)lbl_82031248) + 28)));
}
